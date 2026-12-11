#include "launcher/EvdevMonitor.hpp"

#include "launcher/QuitChord.hpp"

#include <chrono>
#include <string>
#include <vector>

#if defined(__linux__)
#include <cerrno>
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <linux/input.h>
#include <poll.h>
#include <sys/ioctl.h>
#include <unistd.h>
#endif

namespace arcarini {
#if defined(__linux__)
namespace {

std::int64_t nowMs() {
  using namespace std::chrono;
  return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

}  // namespace
#endif

struct EvdevMonitor::Impl {
  explicit Impl(int holdMs) : holdMs(holdMs) {}
  int holdMs = 1500;
  std::int64_t lastRefresh = 0;
#if defined(__linux__)
  struct Device {
    int fd = -1;
    QuitChord chord;
    bool select = false;
    bool start = false;
    bool guide = false;
    explicit Device(int hold) : chord(hold) {}
  };
  std::vector<Device> devices;

  void closeAll() {
    for (auto& device : devices) {
      if (device.fd >= 0) close(device.fd);
    }
    devices.clear();
  }

  void refresh(std::int64_t now) {
    if (now - lastRefresh < 2000 && !devices.empty()) return;
    lastRefresh = now;
    closeAll();
    DIR* dir = opendir("/dev/input");
    if (!dir) return;
    while (const dirent* entry = readdir(dir)) {
      if (std::strncmp(entry->d_name, "event", 5) != 0) continue;
      const std::string path = std::string("/dev/input/") + entry->d_name;
      const int fd = open(path.c_str(), O_RDONLY | O_NONBLOCK);
      if (fd < 0) continue;
      unsigned long bits[(EV_MAX + 8 * sizeof(unsigned long) - 1) / (8 * sizeof(unsigned long))]{};
      if (ioctl(fd, EVIOCGBIT(0, sizeof(bits)), bits) < 0) {
        close(fd);
        continue;
      }
      const bool hasKey = (bits[EV_KEY / (8 * sizeof(unsigned long))] >> (EV_KEY % (8 * sizeof(unsigned long)))) & 1UL;
      if (!hasKey) {
        close(fd);
        continue;
      }
      devices.push_back(Device(holdMs));
      devices.back().fd = fd;
    }
    closedir(dir);
  }
#else
  void closeAll() {}
  void refresh(std::int64_t) {}
#endif
};

EvdevMonitor::EvdevMonitor(int holdMs) : impl_(std::make_unique<Impl>(holdMs)) {}

EvdevMonitor::~EvdevMonitor() {
#if defined(__linux__)
  if (impl_) impl_->closeAll();
#endif
}

bool EvdevMonitor::poll() {
#if !defined(__linux__)
  return false;
#else
  const std::int64_t now = nowMs();
  impl_->refresh(now);
  if (impl_->devices.empty()) return false;
  std::vector<pollfd> fds(impl_->devices.size());
  for (std::size_t i = 0; i < impl_->devices.size(); ++i) {
    fds[i].fd = impl_->devices[i].fd;
    fds[i].events = POLLIN;
  }
  const int ready = ::poll(fds.data(), static_cast<nfds_t>(fds.size()), 0);
  if (ready > 0) {
    for (std::size_t i = 0; i < fds.size(); ++i) {
      if ((fds[i].revents & POLLIN) == 0) continue;
      auto& device = impl_->devices[i];
      input_event event{};
      while (read(device.fd, &event, sizeof(event)) == static_cast<ssize_t>(sizeof(event))) {
        if (event.type != EV_KEY) continue;
        const bool down = event.value != 0;
        if (event.code == BTN_SELECT) device.select = down;
        else if (event.code == BTN_START) device.start = down;
        else if (event.code == BTN_MODE) device.guide = down;
        device.chord.setSelect(device.select);
        device.chord.setStart(device.start);
        device.chord.setGuide(device.guide);
      }
    }
  }
  for (auto& device : impl_->devices) {
    if (device.chord.update(now)) return true;
  }
  return false;
#endif
}

}  // namespace arcarini
