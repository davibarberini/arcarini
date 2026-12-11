#pragma once

#include <atomic>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <thread>

namespace arcarini {

std::optional<std::filesystem::path> resolveStaticPath(const std::filesystem::path& root, std::string_view urlPath);
std::string mimeForPath(const std::filesystem::path& path);

class HttpServer {
 public:
  HttpServer() = default;
  ~HttpServer();
  HttpServer(const HttpServer&) = delete;
  HttpServer& operator=(const HttpServer&) = delete;

  bool start(const std::string& host, int port, const std::filesystem::path& root);
  void stop();
  int port() const { return port_; }
  bool running() const { return running_; }

 private:
  void loop();
  void handleClient(int client) const;

  std::thread thread_;
  std::atomic<bool> stop_{false};
  int listenFd_ = -1;
  int port_ = 0;
  std::filesystem::path root_;
  bool running_ = false;
};

}  // namespace arcarini
