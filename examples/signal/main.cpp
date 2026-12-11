#include "core/Utf8.hpp"
#include "ui/Font.hpp"

#include <SDL.h>

#include <chrono>
#include <cstdlib>
#include <cstring>
#include <string>
#include <thread>

namespace {

bool running = true;

void drawText(SDL_Renderer* renderer, int x, int y, const std::string& text, int scale) {
  SDL_SetRenderDrawColor(renderer, 232, 163, 23, 255);
  std::size_t index = 0;
  char32_t cp = 0;
  while (arcarini::nextCodepoint(text, index, cp)) {
    const auto* rows = arcarini::font::glyph(cp);
    if (rows) {
      for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
          if ((rows[row] & (1u << (7 - col))) == 0) continue;
          const SDL_Rect pixel{x + col * scale, y + row * scale, scale, scale};
          SDL_RenderFillRect(renderer, &pixel);
        }
      }
    }
    x += 8 * scale;
  }
}

}  // namespace

int main(int argc, char** argv) {
  SDL_SetMainReady();
  bool fullscreen = false;
  if (const char* env = std::getenv("ARCARINI_CHILD_FULLSCREEN")) fullscreen = std::strcmp(env, "1") == 0;
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--fullscreen") == 0) fullscreen = true;
  }
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) return 1;
  Uint32 flags = SDL_WINDOW_RESIZABLE;
  if (fullscreen) flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
  SDL_Window* window = SDL_CreateWindow("Signal", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, flags);
  SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (!renderer) renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
  SDL_GameController* pad = nullptr;
  for (int i = 0; i < SDL_NumJoysticks(); ++i) {
    if (SDL_IsGameController(i)) {
      pad = SDL_GameControllerOpen(i);
      break;
    }
  }
  const auto started = std::chrono::steady_clock::now();
  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) running = false;
      if (event.type == SDL_KEYDOWN && (event.key.keysym.sym == SDLK_ESCAPE || event.key.keysym.sym == SDLK_x)) {
        running = false;
      }
      if (event.type == SDL_CONTROLLERBUTTONDOWN &&
          (event.cbutton.button == SDL_CONTROLLER_BUTTON_B || event.cbutton.button == SDL_CONTROLLER_BUTTON_BACK)) {
        running = false;
      }
    }
    if (pad && (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_B) ||
                SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_BACK))) {
      running = false;
    }
    const auto elapsed = std::chrono::steady_clock::now() - started;
    if (elapsed > std::chrono::seconds(20)) running = false;
    const int pulse = static_cast<int>(std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count() / 40 % 180);
    SDL_SetRenderDrawColor(renderer, 20, 18, 16, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 232, 163, 23, 255);
    const SDL_Rect bar{360, 250, pulse + 40, 8};
    SDL_RenderFillRect(renderer, &bar);
    drawText(renderer, 520, 300, "SIGNAL", 4);
    drawText(renderer, 500, 640, "B SAIR", 2);
    SDL_RenderPresent(renderer);
  }
  if (pad) SDL_GameControllerClose(pad);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
