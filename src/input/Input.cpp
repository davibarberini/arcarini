#include "input/Input.hpp"

#include <SDL.h>

#include <algorithm>

namespace arcarini {

bool Input::Hold::pressed(bool isDown, std::int64_t now, bool repeat) {
  if (!isDown) {
    down = false;
    return false;
  }
  if (!down) {
    down = true;
    next = now + 280;
    return true;
  }
  if (repeat && now >= next) {
    next = now + 90;
    return true;
  }
  return false;
}

bool Input::Edge::pressed(bool isDown) {
  const bool fire = isDown && !down;
  down = isDown;
  return fire;
}

Input::~Input() {
  for (SDL_GameController* pad : pads_) {
    if (pad) SDL_GameControllerClose(pad);
  }
  pads_.clear();
}

void Input::loadMappings(const std::filesystem::path& path) {
  std::error_code error;
  if (!path.empty() && std::filesystem::is_regular_file(path, error)) {
    SDL_GameControllerAddMappingsFromFile(path.string().c_str());
  }
}

void Input::openControllers() {
  for (int i = 0; i < SDL_NumJoysticks(); ++i) {
    if (!SDL_IsGameController(i)) continue;
    if (SDL_GameController* existing = SDL_GameControllerFromInstanceID(SDL_JoystickGetDeviceInstanceID(i))) {
      if (SDL_GameControllerGetAttached(existing)) continue;
    }
    if (SDL_GameController* pad = SDL_GameControllerOpen(i)) pads_.push_back(pad);
  }
}

void Input::closeInstance(int instanceId) {
  for (SDL_GameController*& pad : pads_) {
    if (!pad) continue;
    SDL_Joystick* joystick = SDL_GameControllerGetJoystick(pad);
    if (joystick && SDL_JoystickInstanceID(joystick) == instanceId) {
      SDL_GameControllerClose(pad);
      pad = nullptr;
    }
  }
  pads_.erase(std::remove(pads_.begin(), pads_.end(), nullptr), pads_.end());
}

bool Input::key(int scancode) const {
  if (scancode < 0 || scancode >= 512) return false;
  return keys_[scancode];
}

bool Input::button(int buttonId) const {
  for (SDL_GameController* pad : pads_) {
    if (pad && SDL_GameControllerGetButton(pad, static_cast<SDL_GameControllerButton>(buttonId))) return true;
  }
  return false;
}

int Input::controllerCount() const {
  int count = 0;
  for (SDL_GameController* pad : pads_) {
    if (pad && SDL_GameControllerGetAttached(pad)) ++count;
  }
  return count;
}

InputFrame Input::pump(std::int64_t nowMs, bool menu) {
  InputFrame frame;
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_QUIT) frame.quit = true;
    else if (event.type == SDL_KEYDOWN) {
      const int code = event.key.keysym.scancode;
      if (code >= 0 && code < 512) keys_[code] = true;
    } else if (event.type == SDL_KEYUP) {
      const int code = event.key.keysym.scancode;
      if (code >= 0 && code < 512) keys_[code] = false;
    } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
      frame.mouseDown = true;
      frame.mouseX = event.button.x;
      frame.mouseY = event.button.y;
    } else if (event.type == SDL_CONTROLLERDEVICEADDED) {
      if (SDL_IsGameController(event.cdevice.which)) {
        if (SDL_GameController* pad = SDL_GameControllerOpen(event.cdevice.which)) pads_.push_back(pad);
      }
    } else if (event.type == SDL_CONTROLLERDEVICEREMOVED) {
      closeInstance(static_cast<int>(event.cdevice.which));
    }
  }

  bool stickLeft = false, stickRight = false, stickUp = false, stickDown = false;
  for (SDL_GameController* pad : pads_) {
    if (!pad) continue;
    const Sint16 x = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTX);
    const Sint16 y = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTY);
    if (x < -16000) stickLeft = true;
    if (x > 16000) stickRight = true;
    if (y < -16000) stickUp = true;
    if (y > 16000) stickDown = true;
  }

  frame.select = key(SDL_SCANCODE_LSHIFT) || key(SDL_SCANCODE_TAB) || button(SDL_CONTROLLER_BUTTON_BACK);
  frame.start = key(SDL_SCANCODE_RETURN) || key(SDL_SCANCODE_KP_ENTER) || button(SDL_CONTROLLER_BUTTON_START);
  frame.guide = key(SDL_SCANCODE_F12) || button(SDL_CONTROLLER_BUTTON_GUIDE);
  const bool escapeDown = key(SDL_SCANCODE_ESCAPE);

  if (!menu) {
    if (escape_.pressed(escapeDown)) frame.escape = true;
    selectDown_ = frame.select;
    startDown_ = frame.start;
    guideDown_ = frame.guide;
    return frame;
  }

  const bool left = key(SDL_SCANCODE_LEFT) || key(SDL_SCANCODE_A) || button(SDL_CONTROLLER_BUTTON_DPAD_LEFT) || stickLeft;
  const bool right =
      key(SDL_SCANCODE_RIGHT) || key(SDL_SCANCODE_D) || button(SDL_CONTROLLER_BUTTON_DPAD_RIGHT) || stickRight;
  const bool up = key(SDL_SCANCODE_UP) || key(SDL_SCANCODE_W) || button(SDL_CONTROLLER_BUTTON_DPAD_UP) || stickUp;
  const bool down = key(SDL_SCANCODE_DOWN) || key(SDL_SCANCODE_S) || button(SDL_CONTROLLER_BUTTON_DPAD_DOWN) || stickDown;
  const bool confirm = key(SDL_SCANCODE_RETURN) || key(SDL_SCANCODE_KP_ENTER) || key(SDL_SCANCODE_Z) ||
                       key(SDL_SCANCODE_SPACE) || button(SDL_CONTROLLER_BUTTON_A);
  const bool back = escapeDown || key(SDL_SCANCODE_X) || key(SDL_SCANCODE_BACKSPACE) || button(SDL_CONTROLLER_BUTTON_B);
  const bool start = key(SDL_SCANCODE_O) || key(SDL_SCANCODE_TAB) || button(SDL_CONTROLLER_BUTTON_START);
  const bool scan = key(SDL_SCANCODE_R) || button(SDL_CONTROLLER_BUTTON_Y);
  const bool trust = key(SDL_SCANCODE_T) || button(SDL_CONTROLLER_BUTTON_X);
  const bool tabPrev = key(SDL_SCANCODE_Q) || button(SDL_CONTROLLER_BUTTON_LEFTSHOULDER);
  const bool tabNext = key(SDL_SCANCODE_E) || button(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER);

  auto push = [&](Action action, bool fire) {
    if (fire) frame.actions.push_back(action);
  };
  push(Action::Left, left_.pressed(left, nowMs, true));
  push(Action::Right, right_.pressed(right, nowMs, true));
  push(Action::Up, up_.pressed(up, nowMs, true));
  push(Action::Down, down_.pressed(down, nowMs, true));
  push(Action::Confirm, confirm_.pressed(confirm));
  push(Action::Back, back_.pressed(back));
  push(Action::Start, start_.pressed(start));
  push(Action::Scan, scan_.pressed(scan));
  push(Action::Trust, trust_.pressed(trust));
  push(Action::TabPrev, tabPrev_.pressed(tabPrev));
  push(Action::TabNext, tabNext_.pressed(tabNext));
  return frame;
}

}  // namespace arcarini
