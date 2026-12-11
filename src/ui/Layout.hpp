#pragma once

namespace arcarini::layout {

constexpr int kWidth = 1280;
constexpr int kHeight = 720;
constexpr int kCardW = 268;
constexpr int kCardH = 392;
constexpr int kCardGap = 36;
constexpr int kPanelX = 150;
constexpr int kPanelY = 84;
constexpr int kPanelW = 980;
constexpr int kPanelH = 548;
constexpr int kRailW = 220;

struct Rect {
  int x = 0;
  int y = 0;
  int w = 0;
  int h = 0;
  bool contains(int px, int py) const { return px >= x && py >= y && px < x + w && py < y + h; }
};

inline int cardX(int index, int selected) {
  return kWidth / 2 - kCardW / 2 + (index - selected) * (kCardW + kCardGap);
}

inline Rect card(int index, int selected) {
  return {cardX(index, selected), index == selected ? 104 : 124, kCardW, kCardH};
}

inline Rect panel() { return {kPanelX, kPanelY, kPanelW, kPanelH}; }

inline Rect tabButton(int index) { return {kPanelX + 18, kPanelY + 28 + index * 56, kRailW - 36, 44}; }

inline Rect listRow(int index) {
  return {kPanelX + kRailW + 28, kPanelY + 76 + index * 46, kPanelW - kRailW - 56, 38};
}

inline Rect gear() { return {1224, 14, 28, 28}; }

inline Rect keyCap(int row, int col) {
  if (row >= 4) return {kPanelX + kRailW + 28 + col * 188, kPanelY + 360, 168, 42};
  return {kPanelX + kRailW + 28 + col * 52, kPanelY + 156 + row * 48, 46, 40};
}

inline Rect volumeBar() { return {kPanelX + kRailW + 28, kPanelY + 220, 460, 10}; }

}  // namespace arcarini::layout
