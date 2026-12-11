#include "system/MockServices.hpp"

#include <algorithm>

namespace arcarini {
namespace {

BtDevice* findDevice(std::vector<BtDevice>& devices, const std::string& address) {
  for (auto& device : devices) {
    if (device.address == address) return &device;
  }
  return nullptr;
}

}  // namespace

MockBluetoothService::MockBluetoothService() {
  devices.push_back({"E4:17:D8:11:22:33", "8BitDo Pro 2", true, true, true});
  devices.push_back({"A4:C1:38:44:55:66", "DualShock 4", false, false, false});
  devices.push_back({"7C:B2:7D:77:88:99", "Xbox Wireless", true, true, false});
}

bool MockBluetoothService::available() const { return powered; }

std::vector<BtDevice> MockBluetoothService::scan() { return devices; }

std::vector<BtDevice> MockBluetoothService::paired() {
  std::vector<BtDevice> out;
  for (const auto& device : devices) {
    if (device.paired) out.push_back(device);
  }
  return out;
}

ServiceStatus MockBluetoothService::pair(const std::string& address) {
  auto* device = findDevice(devices, address);
  if (!powered || !device) return {false, "ausente"};
  device->paired = true;
  return {true, ""};
}

ServiceStatus MockBluetoothService::trust(const std::string& address) {
  auto* device = findDevice(devices, address);
  if (!powered || !device || !device->paired) return {false, "ausente"};
  device->trusted = true;
  return {true, ""};
}

ServiceStatus MockBluetoothService::connect(const std::string& address) {
  auto* device = findDevice(devices, address);
  if (!powered || !device || !device->paired) return {false, "sem pareamento"};
  device->connected = true;
  return {true, ""};
}

ServiceStatus MockBluetoothService::disconnect(const std::string& address) {
  auto* device = findDevice(devices, address);
  if (!device) return {false, "ausente"};
  device->connected = false;
  return {true, ""};
}

bool MockBluetoothService::anyConnected() {
  return std::any_of(devices.begin(), devices.end(), [](const BtDevice& device) { return device.connected; });
}

MockWifiService::MockWifiService() {
  networks.push_back({"Arcarini", 92, "WPA2", true});
  networks.push_back({"Casa", 70, "WPA2", false});
  networks.push_back({"Vizinho", 40, "", false});
  networks.push_back({"Lab", 18, "WPA2", false});
}

bool MockWifiService::available() const { return radio; }

bool MockWifiService::connected() {
  return std::any_of(networks.begin(), networks.end(), [](const WifiNetwork& network) { return network.inUse; });
}

std::vector<WifiNetwork> MockWifiService::scan() { return networks; }

ServiceStatus MockWifiService::connect(const std::string& ssid, const std::string& password) {
  if (!radio) return {false, "radio off"};
  WifiNetwork* target = nullptr;
  for (auto& network : networks) {
    if (network.ssid == ssid) target = &network;
  }
  if (!target) return {false, "rede ausente"};
  if (!target->security.empty() && password.empty()) return {false, "senha"};
  for (auto& network : networks) network.inUse = false;
  target->inUse = true;
  return {true, ""};
}

ServiceStatus MockWifiService::disconnect() {
  for (auto& network : networks) network.inUse = false;
  return {true, ""};
}

int MockAudioService::volume() { return level; }

ServiceStatus MockAudioService::setVolume(int volume) {
  if (volume < 0) volume = 0;
  if (volume > 100) volume = 100;
  level = volume;
  return {true, ""};
}

ServiceStatus MockPowerService::reboot() {
  last_ = PowerRequest::Reboot;
  return {true, ""};
}

ServiceStatus MockPowerService::powerOff() {
  last_ = PowerRequest::PowerOff;
  return {true, ""};
}

}  // namespace arcarini
