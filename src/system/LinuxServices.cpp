#include "system/Services.hpp"

#include "core/Config.hpp"
#include "core/Utf8.hpp"
#include "system/MockServices.hpp"
#include "system/Parsers.hpp"

#include <algorithm>
#include <cstdio>
#include <string>

#if defined(__linux__)
#include <sys/wait.h>
#endif

namespace arcarini {
namespace {

int runCommand(const std::string& command, std::string& output) {
  output.clear();
#if !defined(__linux__)
  (void)command;
  return -1;
#else
  FILE* pipe = popen((command + " 2>&1").c_str(), "r");
  if (!pipe) return -1;
  char buffer[512];
  while (std::fgets(buffer, sizeof(buffer), pipe)) output += buffer;
  const int status = pclose(pipe);
  if (WIFEXITED(status)) return WEXITSTATUS(status);
  return status == 0 ? 0 : -1;
#endif
}

bool outputFailed(const std::string& output) {
  return output.find("Failed") != std::string::npos || output.find("failed") != std::string::npos ||
         output.find("not available") != std::string::npos || output.find("No such") != std::string::npos ||
         output.find("Error") != std::string::npos;
}

ServiceStatus fromOutput(int code, const std::string& output, std::string_view successHint) {
  if (!outputFailed(output) && (code == 0 || output.find(successHint) != std::string::npos)) return {true, ""};
  std::string detail = output;
  if (detail.size() > 180) detail.resize(180);
  return {false, detail};
}

class LinuxBluetoothService final : public IBluetoothService {
 public:
  bool available() const override { return commandOnPath("bluetoothctl"); }

  std::vector<BtDevice> scan() override {
    std::string output;
    runCommand("bluetoothctl power on", output);
    runCommand("bluetoothctl --timeout 6 scan on", output);
    auto found = parseBluetoothctlDevices(output);
    runCommand("bluetoothctl devices", output);
    auto listed = parseBluetoothctlDevices(output);
    found.insert(found.end(), listed.begin(), listed.end());
    runCommand("bluetoothctl paired-devices", output);
    auto bonded = parseBluetoothctlDevices(output);
    found.insert(found.end(), bonded.begin(), bonded.end());

    std::vector<BtDevice> devices;
    for (const auto& entry : found) {
      if (!isBluetoothAddress(entry.first)) continue;
      const bool known = std::any_of(devices.begin(), devices.end(), [&](const BtDevice& device) {
        return device.address == entry.first;
      });
      if (known) continue;
      BtDevice device;
      device.address = entry.first;
      device.name = entry.second.empty() ? entry.first : entry.second;
      runCommand("bluetoothctl info " + shellQuote(device.address), output);
      parseBluetoothctlInfo(output, device);
      devices.push_back(std::move(device));
      if (devices.size() >= 24) break;
    }
    return devices;
  }

  std::vector<BtDevice> paired() override {
    std::string output;
    runCommand("bluetoothctl paired-devices", output);
    std::vector<BtDevice> devices;
    for (const auto& entry : parseBluetoothctlDevices(output)) {
      if (!isBluetoothAddress(entry.first)) continue;
      BtDevice device;
      device.address = entry.first;
      device.name = entry.second.empty() ? entry.first : entry.second;
      device.paired = true;
      std::string info;
      runCommand("bluetoothctl info " + shellQuote(device.address), info);
      parseBluetoothctlInfo(info, device);
      device.paired = true;
      devices.push_back(std::move(device));
    }
    return devices;
  }

  ServiceStatus pair(const std::string& address) override { return runDevice("pair", address, "successful"); }
  ServiceStatus trust(const std::string& address) override { return runDevice("trust", address, "succeeded"); }
  ServiceStatus connect(const std::string& address) override { return runDevice("connect", address, "successful"); }
  ServiceStatus disconnect(const std::string& address) override {
    return runDevice("disconnect", address, "Successful");
  }

  bool anyConnected() override {
    std::string output;
    runCommand("bluetoothctl devices Connected", output);
    return !parseBluetoothctlDevices(output).empty();
  }

 private:
  ServiceStatus runDevice(const char* verb, const std::string& address, const char* hint) {
    if (!isBluetoothAddress(address)) return {false, "endereco"};
    std::string output;
    runCommand("bluetoothctl power on", output);
    const int code =
        runCommand(std::string("bluetoothctl --agent NoInputNoOutput --timeout 20 ") + verb + " " + shellQuote(address),
                   output);
    return fromOutput(code, output, hint);
  }
};

class LinuxWifiService final : public IWifiService {
 public:
  bool available() const override { return commandOnPath("nmcli"); }

  bool connected() override {
    std::string output;
    runCommand("nmcli -t -f TYPE,STATE device", output);
    return parseNmcliWifiConnected(output);
  }

  std::vector<WifiNetwork> scan() override {
    std::string output;
    runCommand("nmcli dev wifi rescan", output);
    runCommand("nmcli -t -f IN-USE,SSID,SIGNAL,SECURITY dev wifi list", output);
    return parseNmcliWifi(output);
  }

  ServiceStatus connect(const std::string& ssid, const std::string& password) override {
    if (ssid.empty() || ssid.find('\n') != std::string::npos) return {false, "ssid"};
    std::string command = "nmcli dev wifi connect " + shellQuote(ssid);
    if (!password.empty()) command += " password " + shellQuote(password);
    std::string output;
    const int code = runCommand(command, output);
    return fromOutput(code, output, "successfully");
  }

  ServiceStatus disconnect() override {
    std::string output;
    runCommand("nmcli -t -f NAME,TYPE con show --active", output);
    std::size_t start = 0;
    while (start < output.size()) {
      std::size_t end = output.find('\n', start);
      if (end == std::string::npos) end = output.size();
      const auto fields = splitNmcliFields(std::string_view(output).substr(start, end - start));
      start = end + 1;
      if (fields.size() < 2) continue;
      if (fields[1].find("wireless") == std::string::npos && fields[1].find("wifi") == std::string::npos) continue;
      std::string down;
      runCommand("nmcli con down id " + shellQuote(fields[0]), down);
    }
    return {true, ""};
  }
};

class LinuxAudioService final : public IAudioService {
 public:
  int volume() override {
    std::string output;
    if (commandOnPath("wpctl")) {
      runCommand("wpctl get-volume @DEFAULT_AUDIO_SINK@", output);
      if (auto value = parseWpctlVolume(output)) return *value;
    }
    if (commandOnPath("amixer")) {
      runCommand("amixer sget Master", output);
      if (auto value = parseAmixerVolume(output)) return *value;
    }
    return cached_;
  }

  ServiceStatus setVolume(int volume) override {
    if (volume < 0) volume = 0;
    if (volume > 100) volume = 100;
    cached_ = volume;
    std::string output;
    if (commandOnPath("wpctl")) {
      const std::string command =
          "wpctl set-volume @DEFAULT_AUDIO_SINK@ " + std::to_string(volume) + "%";
      const int code = runCommand(command, output);
      if (code == 0) return {true, ""};
    }
    if (commandOnPath("amixer")) {
      const int code = runCommand("amixer sset Master " + std::to_string(volume) + "%", output);
      if (code == 0) return {true, ""};
    }
    return {false, output};
  }

 private:
  int cached_ = 70;
};

class LinuxPowerService final : public IPowerService {
 public:
  ServiceStatus reboot() override { return run("reboot"); }
  ServiceStatus powerOff() override { return run("poweroff"); }

 private:
  static ServiceStatus run(const char* verb) {
    std::string output;
    const int code = runCommand(std::string("systemctl ") + verb, output);
    if (code == 0) return {true, ""};
    return {false, output};
  }
};

}  // namespace

SystemServices createSystemServices(bool mock) {
  SystemServices services;
  if (mock) {
    services.bluetooth = std::make_unique<MockBluetoothService>();
    services.wifi = std::make_unique<MockWifiService>();
    services.audio = std::make_unique<MockAudioService>();
    services.power = std::make_unique<MockPowerService>();
    return services;
  }
  services.bluetooth = std::make_unique<LinuxBluetoothService>();
  services.wifi = std::make_unique<LinuxWifiService>();
  services.audio = std::make_unique<LinuxAudioService>();
  services.power = std::make_unique<LinuxPowerService>();
  return services;
}

}  // namespace arcarini
