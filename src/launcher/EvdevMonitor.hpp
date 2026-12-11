#pragma once

#include <memory>

namespace arcarini {

class EvdevMonitor {
 public:
  explicit EvdevMonitor(int holdMs);
  ~EvdevMonitor();
  EvdevMonitor(const EvdevMonitor&) = delete;
  EvdevMonitor& operator=(const EvdevMonitor&) = delete;

  bool poll();

 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

}  // namespace arcarini
