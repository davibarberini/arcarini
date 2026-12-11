#pragma once

#include "ui/UiState.hpp"

#include <cstdint>
#include <filesystem>
#include <vector>

struct _SDL_GameController;
typedef struct _SDL_GameController SDL_GameController;

namespace arcarini {

struct InputFrame {
  std::vector<Action> actions;
  bool quit = false;
  bool escape = false;
  bool select = false;
  bool start = false;
  bool guide = false;
  bool mouseDown = false;
  int mouseX = 0;
  int mouseY = 0;
};

class Input {
 public:
  ~Input();
  void loadMappings(const std::filesystem::path& path);
  void openControllers();
  InputFrame pump(std::int64_t nowMs, bool menu);
  int controllerCount() const;

 private:
  struct Hold {
    bool down = false;
    std::int64_t next = 0;
    bool pressed(bool isDown, std::int64_t now, bool repeat);
  };
  struct Edge {
    bool down = false;
    bool pressed(bool isDown);
  };

  bool key(int scancode) const;
  bool button(int buttonId) const;
  void closeInstance(int instanceId);

  bool keys_[512]{};
  Hold left_, right_, up_, down_;
  Edge confirm_, back_, start_, scan_, trust_, tabPrev_, tabNext_, escape_;
  bool selectDown_ = false;
  bool startDown_ = false;
  bool guideDown_ = false;
  std::vector<SDL_GameController*> pads_;
};

}  // namespace arcarini
