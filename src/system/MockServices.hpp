#pragma once

#include "system/Services.hpp"

namespace arcarini {

enum class PowerRequest { None, Reboot, PowerOff };

class MockBluetoothService final : public IBluetoothService {
 public:
  MockBluetoothService();
  bool available() const override;
  std::vector<BtDevice> scan() override;
  std::vector<BtDevice> paired() override;
  ServiceStatus pair(const std::string& address) override;
  ServiceStatus trust(const std::string& address) override;
  ServiceStatus connect(const std::string& address) override;
  ServiceStatus disconnect(const std::string& address) override;
  bool anyConnected() override;

  std::vector<BtDevice> devices;
  bool powered = true;
};

class MockWifiService final : public IWifiService {
 public:
  MockWifiService();
  bool available() const override;
  bool connected() override;
  std::vector<WifiNetwork> scan() override;
  ServiceStatus connect(const std::string& ssid, const std::string& password) override;
  ServiceStatus disconnect() override;

  std::vector<WifiNetwork> networks;
  bool radio = true;
};

class MockAudioService final : public IAudioService {
 public:
  int volume() override;
  ServiceStatus setVolume(int volume) override;
  int level = 70;
};

class MockPowerService final : public IPowerService {
 public:
  ServiceStatus reboot() override;
  ServiceStatus powerOff() override;
  PowerRequest lastRequest() const { return last_; }

 private:
  PowerRequest last_ = PowerRequest::None;
};

}  // namespace arcarini
