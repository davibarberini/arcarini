#pragma once

#include <memory>
#include <string>
#include <vector>

namespace arcarini {

struct BtDevice {
  std::string address;
  std::string name;
  bool paired = false;
  bool trusted = false;
  bool connected = false;
};

struct WifiNetwork {
  std::string ssid;
  int signal = 0;
  std::string security;
  bool inUse = false;
};

struct ServiceStatus {
  bool ok = false;
  std::string detail;
};

class IBluetoothService {
 public:
  virtual ~IBluetoothService() = default;
  virtual bool available() const = 0;
  virtual std::vector<BtDevice> scan() = 0;
  virtual std::vector<BtDevice> paired() = 0;
  virtual ServiceStatus pair(const std::string& address) = 0;
  virtual ServiceStatus trust(const std::string& address) = 0;
  virtual ServiceStatus connect(const std::string& address) = 0;
  virtual ServiceStatus disconnect(const std::string& address) = 0;
  virtual bool anyConnected() = 0;
};

class IWifiService {
 public:
  virtual ~IWifiService() = default;
  virtual bool available() const = 0;
  virtual bool connected() = 0;
  virtual std::vector<WifiNetwork> scan() = 0;
  virtual ServiceStatus connect(const std::string& ssid, const std::string& password) = 0;
  virtual ServiceStatus disconnect() = 0;
};

class IAudioService {
 public:
  virtual ~IAudioService() = default;
  virtual int volume() = 0;
  virtual ServiceStatus setVolume(int volume) = 0;
};

class IPowerService {
 public:
  virtual ~IPowerService() = default;
  virtual ServiceStatus reboot() = 0;
  virtual ServiceStatus powerOff() = 0;
};

struct SystemServices {
  std::unique_ptr<IBluetoothService> bluetooth;
  std::unique_ptr<IWifiService> wifi;
  std::unique_ptr<IAudioService> audio;
  std::unique_ptr<IPowerService> power;
};

SystemServices createSystemServices(bool mock);

}  // namespace arcarini
