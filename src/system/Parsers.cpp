#include "system/Parsers.hpp"

#include <cctype>
#include <cstdlib>

namespace arcarini {
namespace {

std::string trim(std::string_view text) {
  std::size_t begin = 0;
  while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin]))) ++begin;
  std::size_t end = text.size();
  while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) --end;
  return std::string(text.substr(begin, end - begin));
}

bool containsYes(std::string_view line, std::string_view key) {
  const auto pos = line.find(key);
  if (pos == std::string_view::npos) return false;
  const auto rest = line.substr(pos + key.size());
  return rest.find("yes") != std::string_view::npos;
}

}  // namespace

std::vector<std::string> splitNmcliFields(std::string_view line) {
  std::vector<std::string> fields;
  std::string current;
  for (std::size_t i = 0; i < line.size(); ++i) {
    if (line[i] == '\\' && i + 1 < line.size()) {
      current.push_back(line[++i]);
      continue;
    }
    if (line[i] == ':') {
      fields.push_back(current);
      current.clear();
      continue;
    }
    if (line[i] != '\r') current.push_back(line[i]);
  }
  fields.push_back(current);
  return fields;
}

std::vector<std::pair<std::string, std::string>> parseBluetoothctlDevices(std::string_view text) {
  std::vector<std::pair<std::string, std::string>> devices;
  std::size_t start = 0;
  while (start < text.size()) {
    std::size_t end = text.find('\n', start);
    if (end == std::string_view::npos) end = text.size();
    const auto line = text.substr(start, end - start);
    start = end + 1;
    constexpr std::string_view kPrefix = "Device ";
    const auto pos = line.find(kPrefix);
    if (pos == std::string_view::npos) continue;
    const auto rest = trim(line.substr(pos + kPrefix.size()));
    const auto space = rest.find(' ');
    if (space == std::string::npos || space < 17) continue;
    const auto address = rest.substr(0, space);
    if (address.size() != 17) continue;
    devices.emplace_back(address, trim(rest.substr(space + 1)));
  }
  return devices;
}

void parseBluetoothctlInfo(std::string_view text, BtDevice& device) {
  std::size_t start = 0;
  while (start < text.size()) {
    std::size_t end = text.find('\n', start);
    if (end == std::string_view::npos) end = text.size();
    const auto line = text.substr(start, end - start);
    start = end + 1;
    if (line.find("Name:") != std::string_view::npos) {
      const auto pos = line.find(':');
      if (pos != std::string_view::npos) {
        const auto name = trim(line.substr(pos + 1));
        if (!name.empty()) device.name = name;
      }
    }
    if (containsYes(line, "Paired:")) device.paired = true;
    if (containsYes(line, "Trusted:")) device.trusted = true;
    if (containsYes(line, "Connected:")) device.connected = true;
  }
}

std::vector<WifiNetwork> parseNmcliWifi(std::string_view text) {
  std::vector<WifiNetwork> networks;
  std::size_t start = 0;
  while (start < text.size()) {
    std::size_t end = text.find('\n', start);
    if (end == std::string_view::npos) end = text.size();
    const auto line = text.substr(start, end - start);
    start = end + 1;
    if (line.empty()) continue;
    const auto fields = splitNmcliFields(line);
    if (fields.size() < 3) continue;
    WifiNetwork network;
    network.inUse = !fields[0].empty() && fields[0].find('*') != std::string::npos;
    network.ssid = fields[1];
    if (network.ssid.empty() || network.ssid == "--") continue;
    network.signal = std::atoi(fields[2].c_str());
    if (network.signal < 0) network.signal = 0;
    if (network.signal > 100) network.signal = 100;
    if (fields.size() >= 4) network.security = fields[3];
    if (network.security == "--") network.security.clear();
    bool replaced = false;
    for (auto& existing : networks) {
      if (existing.ssid == network.ssid) {
        if (network.inUse || network.signal > existing.signal) existing = network;
        replaced = true;
        break;
      }
    }
    if (!replaced) networks.push_back(std::move(network));
  }
  return networks;
}

bool parseNmcliWifiConnected(std::string_view text) {
  std::size_t start = 0;
  while (start < text.size()) {
    std::size_t end = text.find('\n', start);
    if (end == std::string_view::npos) end = text.size();
    const auto line = text.substr(start, end - start);
    start = end + 1;
    const auto fields = splitNmcliFields(line);
    if (fields.size() < 2) continue;
    if (fields[0] == "wifi" && fields[1].find("connected") != std::string::npos &&
        fields[1].find("disconnected") == std::string::npos) {
      return true;
    }
  }
  return false;
}

std::optional<int> parseWpctlVolume(std::string_view text) {
  const auto pos = text.find("Volume:");
  if (pos == std::string_view::npos) return std::nullopt;
  const auto rest = text.substr(pos + 7);
  const auto raw = trim(rest);
  char* end = nullptr;
  const double value = std::strtod(raw.c_str(), &end);
  if (end == raw.c_str()) return std::nullopt;
  int percent = static_cast<int>(value * 100.0 + 0.5);
  if (percent < 0) percent = 0;
  if (percent > 100) percent = 100;
  return percent;
}

std::optional<int> parseAmixerVolume(std::string_view text) {
  const auto open = text.find('[');
  while (open != std::string_view::npos) {
    const auto close = text.find(']', open + 1);
    if (close == std::string_view::npos) return std::nullopt;
    const auto token = text.substr(open + 1, close - open - 1);
    if (!token.empty() && token.back() == '%') {
      const int percent = std::atoi(std::string(token).c_str());
      if (percent < 0 || percent > 150) return std::nullopt;
      return percent > 100 ? 100 : percent;
    }
    const auto next = text.find('[', close + 1);
    if (next == std::string_view::npos) return std::nullopt;
    // continue from the next bracket; the loop variable is const so handle below
    return parseAmixerVolume(text.substr(next));
  }
  return std::nullopt;
}

}  // namespace arcarini
