#pragma once

#include "system/Services.hpp"

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace arcarini {

std::vector<std::string> splitNmcliFields(std::string_view line);
std::vector<std::pair<std::string, std::string>> parseBluetoothctlDevices(std::string_view text);
void parseBluetoothctlInfo(std::string_view text, BtDevice& device);
std::vector<WifiNetwork> parseNmcliWifi(std::string_view text);
bool parseNmcliWifiConnected(std::string_view text);
std::optional<int> parseWpctlVolume(std::string_view text);
std::optional<int> parseAmixerVolume(std::string_view text);

}  // namespace arcarini
