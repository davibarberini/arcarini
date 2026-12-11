#include "launcher/HttpServer.hpp"

#include "core/Utf8.hpp"

#include <cerrno>
#include <cstring>
#include <fstream>
#include <sstream>
#include <vector>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

namespace arcarini {
namespace {

bool sendAll(int fd, const char* data, std::size_t size) {
  std::size_t sent = 0;
  while (sent < size) {
    const ssize_t n = ::send(fd, data + sent, size - sent, 0);
    if (n < 0) {
      if (errno == EINTR) continue;
      return false;
    }
    if (n == 0) return false;
    sent += static_cast<std::size_t>(n);
  }
  return true;
}

void sendStatus(int fd, int status, const char* reason, std::string_view body, const char* type) {
  std::ostringstream header;
  header << "HTTP/1.0 " << status << ' ' << reason << "\r\n";
  header << "Content-Type: " << type << "\r\n";
  header << "Content-Length: " << body.size() << "\r\n";
  header << "Connection: close\r\n\r\n";
  const auto head = header.str();
  sendAll(fd, head.data(), head.size());
  if (!body.empty()) sendAll(fd, body.data(), body.size());
}

}  // namespace

std::string mimeForPath(const std::filesystem::path& path) {
  const auto ext = path.extension().string();
  if (ext == ".html" || ext == ".htm") return "text/html; charset=utf-8";
  if (ext == ".css") return "text/css; charset=utf-8";
  if (ext == ".js" || ext == ".mjs") return "application/javascript; charset=utf-8";
  if (ext == ".json") return "application/json";
  if (ext == ".png") return "image/png";
  if (ext == ".jpg" || ext == ".jpeg") return "image/jpeg";
  if (ext == ".gif") return "image/gif";
  if (ext == ".svg") return "image/svg+xml";
  if (ext == ".wasm") return "application/wasm";
  if (ext == ".ogg") return "audio/ogg";
  if (ext == ".wav") return "audio/wav";
  if (ext == ".mp3") return "audio/mpeg";
  if (ext == ".woff2") return "font/woff2";
  if (ext == ".txt") return "text/plain; charset=utf-8";
  return "application/octet-stream";
}

std::optional<std::filesystem::path> resolveStaticPath(const std::filesystem::path& root, std::string_view urlPath) {
  const auto query = urlPath.find_first_of("?#");
  if (query != std::string_view::npos) urlPath = urlPath.substr(0, query);
  auto decoded = percentDecode(urlPath);
  if (!decoded || decoded->empty() || decoded->front() != '/') return std::nullopt;
  if (decoded->find('\\') != std::string::npos) return std::nullopt;
  std::filesystem::path relative(decoded->substr(1));
  for (const auto& part : relative) {
    if (part == "..") return std::nullopt;
  }
  const auto rootNorm = root.lexically_normal();
  auto full = (root / relative).lexically_normal();
  const auto rootStr = rootNorm.string();
  const auto fullStr = full.string();
  if (fullStr != rootStr) {
    const bool prefixed = fullStr.size() > rootStr.size() && fullStr.compare(0, rootStr.size(), rootStr) == 0 &&
                          (rootStr.back() == '/' || fullStr[rootStr.size()] == '/');
    if (!prefixed) return std::nullopt;
  }
  std::error_code error;
  if (std::filesystem::is_directory(full, error)) full /= "index.html";
  if (!std::filesystem::is_regular_file(full, error)) return std::nullopt;
  return full;
}

HttpServer::~HttpServer() { stop(); }

bool HttpServer::start(const std::string& host, int port, const std::filesystem::path& root) {
  stop();
  root_ = root;
  listenFd_ = ::socket(AF_INET, SOCK_STREAM, 0);
  if (listenFd_ < 0) return false;
  int reuse = 1;
  setsockopt(listenFd_, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_port = htons(static_cast<uint16_t>(port));
  if (inet_pton(AF_INET, host.c_str(), &address.sin_addr) != 1) {
    stop();
    return false;
  }
  if (bind(listenFd_, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0) {
    stop();
    return false;
  }
  if (listen(listenFd_, 8) != 0) {
    stop();
    return false;
  }
  socklen_t length = sizeof(address);
  if (getsockname(listenFd_, reinterpret_cast<sockaddr*>(&address), &length) == 0) {
    port_ = ntohs(address.sin_port);
  } else {
    port_ = port;
  }
  stop_ = false;
  running_ = true;
  thread_ = std::thread([this] { loop(); });
  return true;
}

void HttpServer::stop() {
  stop_ = true;
  if (listenFd_ >= 0) {
    shutdown(listenFd_, SHUT_RDWR);
    close(listenFd_);
    listenFd_ = -1;
  }
  if (thread_.joinable()) thread_.join();
  running_ = false;
}

void HttpServer::loop() {
  while (!stop_) {
    sockaddr_in clientAddress{};
    socklen_t length = sizeof(clientAddress);
    const int client = accept(listenFd_, reinterpret_cast<sockaddr*>(&clientAddress), &length);
    if (client < 0) {
      if (stop_) break;
      continue;
    }
    handleClient(client);
    close(client);
  }
}

void HttpServer::handleClient(int client) const {
  std::string request;
  request.reserve(1024);
  char buffer[1024];
  while (request.find("\r\n\r\n") == std::string::npos && request.size() < 8192) {
    const ssize_t n = recv(client, buffer, sizeof(buffer), 0);
    if (n < 0) {
      if (errno == EINTR) continue;
      return;
    }
    if (n == 0) break;
    request.append(buffer, buffer + n);
  }
  const auto lineEnd = request.find("\r\n");
  if (lineEnd == std::string::npos) {
    sendStatus(client, 400, "Bad Request", "400", "text/plain");
    return;
  }
  const auto line = request.substr(0, lineEnd);
  if (line.compare(0, 4, "GET ") != 0) {
    sendStatus(client, 405, "Method Not Allowed", "405", "text/plain");
    return;
  }
  const auto pathBegin = 4;
  const auto pathEnd = line.find(' ', pathBegin);
  if (pathEnd == std::string::npos) {
    sendStatus(client, 400, "Bad Request", "400", "text/plain");
    return;
  }
  const auto target = line.substr(pathBegin, pathEnd - pathBegin);
  const auto file = resolveStaticPath(root_, target);
  if (!file) {
    sendStatus(client, 404, "Not Found", "404", "text/plain");
    return;
  }
  std::error_code fsError;
  const auto size = std::filesystem::file_size(*file, fsError);
  if (fsError) {
    sendStatus(client, 404, "Not Found", "404", "text/plain");
    return;
  }
  std::ifstream in(*file, std::ios::binary);
  if (!in) {
    sendStatus(client, 404, "Not Found", "404", "text/plain");
    return;
  }
  std::ostringstream header;
  header << "HTTP/1.0 200 OK\r\n";
  header << "Content-Type: " << mimeForPath(*file) << "\r\n";
  header << "Content-Length: " << size << "\r\n";
  header << "Connection: close\r\n";
  header << "Cache-Control: no-cache\r\n\r\n";
  const auto head = header.str();
  if (!sendAll(client, head.data(), head.size())) return;
  char chunk[16384];
  while (in) {
    in.read(chunk, sizeof(chunk));
    const auto got = in.gcount();
    if (got > 0 && !sendAll(client, chunk, static_cast<std::size_t>(got))) return;
  }
}

}  // namespace arcarini
