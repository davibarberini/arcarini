#pragma once

#include "library/Manifest.hpp"
#include "ui/Layout.hpp"
#include "ui/UiState.hpp"

#include <SDL.h>
#include <SDL_ttf.h>

#include <filesystem>
#include <string>
#include <vector>

namespace arcarini {

struct RowView {
  std::string label;
  std::string tag;
};

struct Hud {
  int pads = 0;
  bool wifi = false;
  bool bluetooth = false;
  bool settings = false;
  bool busy = false;
  std::string clock;
  std::string toast;
  std::vector<std::string> hints;
  std::vector<RowView> rows;
  bool holding = false;
  std::string holdingTitle;
  std::string holdingTag;
};

class Renderer {
 public:
  bool open(SDL_Window* window, SDL_Renderer* renderer, const std::string& fontPath);
  void close();
  void draw(const UiState& ui, const std::vector<GameManifest>& games, const Hud& hud);
  void present();
  bool logicalPoint(int windowX, int windowY, int& x, int& y) const;
  bool saveBmp(const std::filesystem::path& path);

 private:
  SDL_Texture* cover(const std::filesystem::path& path);
  int textWidth(const std::string& text, int scale);
  int drawText(int x, int y, const std::string& text, int scale, SDL_Color color);
  void drawTextCentered(int cx, int y, const std::string& text, int scale, SDL_Color color);
  void fill(int x, int y, int w, int h, SDL_Color color);
  void fill(layout::Rect rect, SDL_Color color);
  void stroke(layout::Rect rect, int thickness, SDL_Color color);
  void drawHints(const std::vector<std::string>& hints);
  void drawTop(const Hud& hud);
  void drawMark(layout::Rect area, const std::string& id);
  void drawHome(const UiState& ui, const std::vector<GameManifest>& games, const Hud& hud);
  void drawSettings(const UiState& ui, const Hud& hud);
  void drawPassword(const UiState& ui, const Hud& hud);
  void drawHolding(const Hud& hud);
  TTF_Font* fontFor(int size);

  SDL_Window* window_ = nullptr;
  SDL_Renderer* renderer_ = nullptr;
  SDL_Texture* target_ = nullptr;
  TTF_Font* ttf_ = nullptr;
  std::string fontPath_;
  std::vector<std::pair<std::string, SDL_Texture*>> covers_;
  std::vector<std::pair<std::string, SDL_Texture*>> ttfCache_;
};

}  // namespace arcarini
