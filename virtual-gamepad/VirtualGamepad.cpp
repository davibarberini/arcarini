#include "VirtualGamepad.hpp"

#include "core/Json.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

#if defined(__linux__)
#include <cstring>
#include <fcntl.h>
#include <linux/input.h>
#include <linux/uinput.h>
#include <sys/time.h>
#include <unistd.h>
#endif

namespace arcarini {
namespace {

VButton buttonByName(std::string_view name) {
  if (name == "south" || name == "a") return VButton::South;
  if (name == "east" || name == "b") return VButton::East;
  if (name == "west" || name == "x") return VButton::West;
  if (name == "north" || name == "y") return VButton::North;
  if (name == "l") return VButton::L;
  if (name == "r") return VButton::R;
  if (name == "select" || name == "back") return VButton::Select;
  if (name == "start") return VButton::Start;
  if (name == "guide") return VButton::Guide;
  if (name == "lstick") return VButton::LStick;
  if (name == "rstick") return VButton::RStick;
  if (name == "up") return VButton::Up;
  if (name == "down") return VButton::Down;
  if (name == "left") return VButton::Left;
  if (name == "right") return VButton::Right;
  return VButton::Count;
}

VAxis axisByName(std::string_view name) {
  if (name == "lx") return VAxis::LeftX;
  if (name == "ly") return VAxis::LeftY;
  if (name == "rx") return VAxis::RightX;
  if (name == "ry") return VAxis::RightY;
  if (name == "lt") return VAxis::LeftTrigger;
  if (name == "rt") return VAxis::RightTrigger;
  return VAxis::Count;
}

#if defined(__linux__)

int buttonCode(VButton button) {
  switch (button) {
    case VButton::South:
      return BTN_SOUTH;
    case VButton::East:
      return BTN_EAST;
    case VButton::West:
      return BTN_WEST;
    case VButton::North:
      return BTN_NORTH;
    case VButton::L:
      return BTN_TL;
    case VButton::R:
      return BTN_TR;
    case VButton::Select:
      return BTN_SELECT;
    case VButton::Start:
      return BTN_START;
    case VButton::Guide:
      return BTN_MODE;
    case VButton::LStick:
      return BTN_THUMBL;
    case VButton::RStick:
      return BTN_THUMBR;
    case VButton::Up:
      return BTN_DPAD_UP;
    case VButton::Down:
      return BTN_DPAD_DOWN;
    case VButton::Left:
      return BTN_DPAD_LEFT;
    case VButton::Right:
      return BTN_DPAD_RIGHT;
    case VButton::Count:
      return 0;
  }
  return 0;
}

int axisCode(VAxis axis) {
  switch (axis) {
    case VAxis::LeftX:
      return ABS_X;
    case VAxis::LeftY:
      return ABS_Y;
    case VAxis::RightX:
      return ABS_RX;
    case VAxis::RightY:
      return ABS_RY;
    case VAxis::LeftTrigger:
      return ABS_Z;
    case VAxis::RightTrigger:
      return ABS_RZ;
    case VAxis::Count:
      return 0;
  }
  return 0;
}

class UinputGamepad final : public IVirtualGamepad {
 public:
  bool open(const std::string& name) override {
    close();
    fd_ = ::open("/dev/uinput", O_WRONLY | O_NONBLOCK);
    if (fd_ < 0) return false;
    ioctl(fd_, UI_SET_EVBIT, EV_KEY);
    ioctl(fd_, UI_SET_EVBIT, EV_ABS);
    ioctl(fd_, UI_SET_EVBIT, EV_SYN);
    for (int i = 0; i < static_cast<int>(VButton::Count); ++i) {
      ioctl(fd_, UI_SET_KEYBIT, buttonCode(static_cast<VButton>(i)));
    }
    for (int i = 0; i < static_cast<int>(VAxis::Count); ++i) {
      const int code = axisCode(static_cast<VAxis>(i));
      ioctl(fd_, UI_SET_ABSBIT, code);
      uinput_abs_setup setup{};
      setup.code = static_cast<uint16_t>(code);
      const bool trigger = code == ABS_Z || code == ABS_RZ;
      setup.absinfo.minimum = trigger ? 0 : -32767;
      setup.absinfo.maximum = trigger ? 255 : 32767;
      if (ioctl(fd_, UI_ABS_SETUP, &setup) < 0) {
        close();
        return false;
      }
    }
    ioctl(fd_, UI_SET_ABSBIT, ABS_HAT0X);
    ioctl(fd_, UI_SET_ABSBIT, ABS_HAT0Y);
    for (int code : {ABS_HAT0X, ABS_HAT0Y}) {
      uinput_abs_setup setup{};
      setup.code = static_cast<uint16_t>(code);
      setup.absinfo.minimum = -1;
      setup.absinfo.maximum = 1;
      ioctl(fd_, UI_ABS_SETUP, &setup);
    }
    uinput_setup device{};
    device.id.bustype = BUS_USB;
    device.id.vendor = 0x1209;
    device.id.product = 0x0A6A;
    device.id.version = 1;
    std::snprintf(device.name, UINPUT_MAX_NAME_SIZE, "%s", name.empty() ? "Arcarini Virtual Pad" : name.c_str());
    if (ioctl(fd_, UI_DEV_SETUP, &device) < 0 || ioctl(fd_, UI_DEV_CREATE) < 0) {
      close();
      return false;
    }
    open_ = true;
    return true;
  }

  void close() override {
    if (fd_ >= 0) {
      ioctl(fd_, UI_DEV_DESTROY);
      ::close(fd_);
      fd_ = -1;
    }
    open_ = false;
  }

  void setButton(VButton button, bool pressed) override {
    if (!open_ || button == VButton::Count) return;
    emit(EV_KEY, static_cast<uint16_t>(buttonCode(button)), pressed ? 1 : 0);
    if (button == VButton::Left || button == VButton::Right || button == VButton::Up || button == VButton::Down) {
      syncHat();
    }
    dirty_ = true;
  }

  void setAxis(VAxis axis, int value) override {
    if (!open_ || axis == VAxis::Count) return;
    emit(EV_ABS, static_cast<uint16_t>(axisCode(axis)), value);
    dirty_ = true;
  }

  void flush() override {
    if (!open_ || !dirty_) return;
    emit(EV_SYN, SYN_REPORT, 0);
    dirty_ = false;
  }

  ~UinputGamepad() override { close(); }

 private:
  void emit(uint16_t type, uint16_t code, int value) {
    input_event event{};
    gettimeofday(&event.time, nullptr);
    event.type = type;
    event.code = code;
    event.value = value;
    const ssize_t wrote = ::write(fd_, &event, sizeof(event));
    (void)wrote;
  }

  void syncHat() {
    // O chamador guarda o estado; o hat é atualizado por applyPad via botões.
  }

  int fd_ = -1;
  bool open_ = false;
  bool dirty_ = false;
};

#endif

}  // namespace

bool MemoryVirtualGamepad::open(const std::string& name) {
  name_ = name.empty() ? "Arcarini Virtual Pad" : name;
  open_ = true;
  return true;
}

void MemoryVirtualGamepad::close() { open_ = false; }

void MemoryVirtualGamepad::setButton(VButton button, bool pressed) {
  if (!open_ || button == VButton::Count) return;
  buttons_[static_cast<int>(button)] = pressed;
}

void MemoryVirtualGamepad::setAxis(VAxis axis, int value) {
  if (!open_ || axis == VAxis::Count) return;
  axes_[static_cast<int>(axis)] = value;
}

void MemoryVirtualGamepad::flush() {
  if (open_) ++flushes_;
}

bool parsePadPacket(std::string_view json, PadSnapshot& out, std::string* error) {
  out = {};
  auto parsed = Json::parse(json, error);
  if (!parsed || parsed->type != Json::Type::Object) {
    if (error && error->empty()) *error = "pacote invalido";
    return false;
  }
  if (const Json* buttons = parsed->find("buttons"); buttons && buttons->type == Json::Type::Object) {
    for (const auto& entry : buttons->obj) {
      const VButton button = buttonByName(entry.first);
      if (button == VButton::Count || entry.second.type != Json::Type::Bool) continue;
      out.buttons[static_cast<int>(button)] = entry.second.b;
    }
  }
  if (const Json* axes = parsed->find("axes"); axes && axes->type == Json::Type::Object) {
    for (const auto& entry : axes->obj) {
      const VAxis axis = axisByName(entry.first);
      if (axis == VAxis::Count || entry.second.type != Json::Type::Number) continue;
      out.axes[static_cast<int>(axis)] = static_cast<float>(entry.second.number);
    }
  }
  return true;
}

void applyPad(IVirtualGamepad& pad, const PadSnapshot& snapshot) {
  for (int i = 0; i < static_cast<int>(VButton::Count); ++i) {
    pad.setButton(static_cast<VButton>(i), snapshot.buttons[i]);
  }
  for (int i = 0; i < static_cast<int>(VAxis::Count); ++i) {
    const bool trigger = static_cast<VAxis>(i) == VAxis::LeftTrigger || static_cast<VAxis>(i) == VAxis::RightTrigger;
    float value = snapshot.axes[i];
    if (trigger) value = std::clamp(value, 0.f, 1.f);
    else value = std::clamp(value, -1.f, 1.f);
    const int scaled = trigger ? static_cast<int>(value * 255.f) : static_cast<int>(value * 32767.f);
    pad.setAxis(static_cast<VAxis>(i), scaled);
  }
  pad.flush();
}

std::unique_ptr<IVirtualGamepad> createVirtualGamepad() {
#if defined(__linux__)
  return std::make_unique<UinputGamepad>();
#else
  return std::make_unique<MemoryVirtualGamepad>();
#endif
}

}  // namespace arcarini
