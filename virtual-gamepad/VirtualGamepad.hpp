#pragma once

// Controle virtual do Arcarini.
//
// A UI do console não injeta input nos jogos. Quem faz isso é o kernel: um
// daemon futuro traduz pacotes BLE (HID ou GATT) e WebSocket no mesmo
// IVirtualGamepad. No Linux a implementação uinput publica
// /dev/input/event*, então SDL, navegadores (Gamepad API) e binários nativos
// enxergam um controle comum.
//
// Pacote WebSocket (uma mensagem JSON por frame):
// {
//   "type": "pad",
//   "buttons": {"south": true, "east": false, "start": false, "select": false},
//   "axes": {"lx": 0.0, "ly": 0.0, "rx": 0.0, "ry": 0.0, "lt": 0.0, "rt": 0.0}
// }
// Eixos de stick vão de -1 a 1. Gatilhos vão de 0 a 1.
// Botões: south, east, west, north, l, r, select, start, guide,
//         lstick, rstick, up, down, left, right.

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

namespace arcarini {

enum class VButton {
  South,
  East,
  West,
  North,
  L,
  R,
  Select,
  Start,
  Guide,
  LStick,
  RStick,
  Up,
  Down,
  Left,
  Right,
  Count
};

enum class VAxis {
  LeftX,
  LeftY,
  RightX,
  RightY,
  LeftTrigger,
  RightTrigger,
  Count
};

class IVirtualGamepad {
 public:
  virtual ~IVirtualGamepad() = default;
  virtual bool open(const std::string& name) = 0;
  virtual void close() = 0;
  virtual void setButton(VButton button, bool pressed) = 0;
  virtual void setAxis(VAxis axis, int value) = 0;
  virtual void flush() = 0;
};

struct PadSnapshot {
  bool buttons[static_cast<int>(VButton::Count)]{};
  float axes[static_cast<int>(VAxis::Count)]{};
};

bool parsePadPacket(std::string_view json, PadSnapshot& out, std::string* error);
void applyPad(IVirtualGamepad& pad, const PadSnapshot& snapshot);
std::unique_ptr<IVirtualGamepad> createVirtualGamepad();

class MemoryVirtualGamepad final : public IVirtualGamepad {
 public:
  bool open(const std::string& name) override;
  void close() override;
  void setButton(VButton button, bool pressed) override;
  void setAxis(VAxis axis, int value) override;
  void flush() override;

  bool isOpen() const { return open_; }
  const std::string& name() const { return name_; }
  bool button(VButton button) const { return buttons_[static_cast<int>(button)]; }
  int axis(VAxis axis) const { return axes_[static_cast<int>(axis)]; }
  int flushes() const { return flushes_; }

 private:
  bool open_ = false;
  std::string name_;
  bool buttons_[static_cast<int>(VButton::Count)]{};
  int axes_[static_cast<int>(VAxis::Count)]{};
  int flushes_ = 0;
};

}  // namespace arcarini
