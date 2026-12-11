#include "launcher/QuitChord.hpp"

namespace arcarini {

QuitChord::QuitChord(int holdMs) : holdMs_(holdMs < 1 ? 1 : holdMs) {}

void QuitChord::setSelect(bool down) { select_ = down; }
void QuitChord::setStart(bool down) { start_ = down; }
void QuitChord::setGuide(bool down) { guide_ = down; }

void QuitChord::reset() {
  select_ = false;
  start_ = false;
  guide_ = false;
  comboHeld_ = false;
  guideHeld_ = false;
  fired_ = false;
}

bool QuitChord::update(std::int64_t nowMs) {
  const bool combo = select_ && start_;
  if (!combo) {
    comboHeld_ = false;
  } else if (!comboHeld_) {
    comboHeld_ = true;
    comboSince_ = nowMs;
  }
  if (!guide_) {
    guideHeld_ = false;
  } else if (!guideHeld_) {
    guideHeld_ = true;
    guideSince_ = nowMs;
  }
  if (!combo && !guide_) fired_ = false;
  if (fired_) return false;
  if (comboHeld_ && nowMs - comboSince_ >= holdMs_) {
    fired_ = true;
    return true;
  }
  if (guideHeld_ && nowMs - guideSince_ >= holdMs_) {
    fired_ = true;
    return true;
  }
  return false;
}

}  // namespace arcarini
