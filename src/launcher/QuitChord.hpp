#pragma once

#include <cstdint>

namespace arcarini {

class QuitChord {
 public:
  explicit QuitChord(int holdMs);

  void setSelect(bool down);
  void setStart(bool down);
  void setGuide(bool down);
  bool update(std::int64_t nowMs);
  void reset();

 private:
  int holdMs_;
  bool select_ = false;
  bool start_ = false;
  bool guide_ = false;
  bool comboHeld_ = false;
  bool guideHeld_ = false;
  bool fired_ = false;
  std::int64_t comboSince_ = 0;
  std::int64_t guideSince_ = 0;
};

}  // namespace arcarini
