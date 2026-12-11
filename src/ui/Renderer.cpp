#include "ui/Renderer.hpp"

#include "core/Utf8.hpp"
#include "ui/Font.hpp"

#include <SDL_image.h>

#include <algorithm>
#include <cmath>

namespace arcarini {
namespace {

constexpr SDL_Color kBg{20, 18, 16, 255};
constexpr SDL_Color kElev{28, 25, 22, 255};
constexpr SDL_Color kLine{58, 52, 44, 255};
constexpr SDL_Color kText{244, 240, 230, 255};
constexpr SDL_Color kDim{120, 112, 100, 255};
constexpr SDL_Color kAmber{232, 163, 23, 255};

unsigned hashText(const std::string& text) {
  unsigned value = 2166136261u;
  for (unsigned char ch : text) value = (value ^ ch) * 16777619u;
  return value;
}

std::string cacheKey(const std::string& text, int scale, SDL_Color color) {
  return text + "|" + std::to_string(scale) + "|" + std::to_string(color.r) + std::to_string(color.g) +
         std::to_string(color.b);
}

}  // namespace

bool Renderer::open(SDL_Window* window, SDL_Renderer* renderer, const std::string& fontPath) {
  close();
  window_ = window;
  renderer_ = renderer;
  fontPath_ = fontPath;
  target_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, layout::kWidth,
                              layout::kHeight);
  if (!target_) return false;
  SDL_SetTextureBlendMode(target_, SDL_BLENDMODE_BLEND);
  if (TTF_WasInit() == 0) TTF_Init();
  const char* candidates[] = {fontPath.c_str(),
                              "/System/Library/Fonts/Supplemental/Courier New.ttf",
                              "/System/Library/Fonts/Menlo.ttc",
                              "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
                              "/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf",
                              nullptr};
  for (int i = 0; candidates[i] != nullptr; ++i) {
    if (!candidates[i] || candidates[i][0] == '\0') continue;
    ttf_ = TTF_OpenFont(candidates[i], 32);
    if (ttf_) {
      fontPath_ = candidates[i];
      break;
    }
  }
  return true;
}

void Renderer::close() {
  for (auto& entry : covers_) SDL_DestroyTexture(entry.second);
  covers_.clear();
  for (auto& entry : ttfCache_) SDL_DestroyTexture(entry.second);
  ttfCache_.clear();
  if (ttf_) TTF_CloseFont(ttf_);
  ttf_ = nullptr;
  if (target_) SDL_DestroyTexture(target_);
  target_ = nullptr;
  renderer_ = nullptr;
  window_ = nullptr;
}

TTF_Font* Renderer::fontFor(int size) {
  (void)size;
  return ttf_;
}

SDL_Texture* Renderer::cover(const std::filesystem::path& path) {
  if (path.empty()) return nullptr;
  const std::string key = path.string();
  for (const auto& entry : covers_) {
    if (entry.first == key) return entry.second;
  }
  SDL_Texture* texture = IMG_LoadTexture(renderer_, key.c_str());
  if (!texture) return nullptr;
#if SDL_VERSION_ATLEAST(2, 0, 12)
  SDL_SetTextureScaleMode(texture, SDL_ScaleModeNearest);
#endif
  covers_.emplace_back(key, texture);
  return texture;
}

int Renderer::textWidth(const std::string& text, int scale) {
  if (font::covers(text)) return font::measure(text, scale);
  TTF_Font* font = fontFor(scale * 8);
  int width = 0;
  int height = 0;
  if (font && TTF_SizeUTF8(font, text.c_str(), &width, &height) == 0) {
    return std::max(1, width * scale / 4);
  }
  return font::measure(text, scale);
}

int Renderer::drawText(int x, int y, const std::string& text, int scale, SDL_Color color) {
  if (scale < 1) scale = 1;
  if (!font::covers(text)) {
    TTF_Font* font = fontFor(scale * 8);
    if (font) {
      const std::string key = cacheKey(text, scale, color);
      SDL_Texture* texture = nullptr;
      int width = 0;
      int height = 0;
      for (const auto& entry : ttfCache_) {
        if (entry.first == key) {
          texture = entry.second;
          SDL_QueryTexture(texture, nullptr, nullptr, &width, &height);
          break;
        }
      }
      if (!texture) {
        if (SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text.c_str(), color)) {
          texture = SDL_CreateTextureFromSurface(renderer_, surface);
          width = surface->w;
          height = surface->h;
          SDL_FreeSurface(surface);
          if (texture) {
            if (ttfCache_.size() > 48) {
              SDL_DestroyTexture(ttfCache_.front().second);
              ttfCache_.erase(ttfCache_.begin());
            }
            ttfCache_.emplace_back(key, texture);
          }
        }
      }
      if (texture) {
        const int destW = std::max(1, width * scale / 4);
        const int destH = std::max(1, height * scale / 4);
        const SDL_Rect dest{x, y, destW, destH};
        SDL_RenderCopy(renderer_, texture, nullptr, &dest);
        return x + destW;
      }
    }
  }
  SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
  std::size_t index = 0;
  char32_t cp = 0;
  while (nextCodepoint(text, index, cp)) {
    const std::uint8_t* rows = font::glyph(cp);
    if (rows) {
      for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
          if ((rows[row] & (1u << (7 - col))) == 0) continue;
          const SDL_Rect pixel{x + col * scale, y + row * scale, scale, scale};
          SDL_RenderFillRect(renderer_, &pixel);
        }
      }
    }
    x += 8 * scale;
  }
  return x;
}

void Renderer::drawTextCentered(int cx, int y, const std::string& text, int scale, SDL_Color color) {
  drawText(cx - textWidth(text, scale) / 2, y, text, scale, color);
}

void Renderer::fill(int x, int y, int w, int h, SDL_Color color) {
  SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
  const SDL_Rect rect{x, y, w, h};
  SDL_RenderFillRect(renderer_, &rect);
}

void Renderer::fill(layout::Rect rect, SDL_Color color) { fill(rect.x, rect.y, rect.w, rect.h, color); }

void Renderer::stroke(layout::Rect rect, int thickness, SDL_Color color) {
  fill(rect.x, rect.y, rect.w, thickness, color);
  fill(rect.x, rect.y + rect.h - thickness, rect.w, thickness, color);
  fill(rect.x, rect.y, thickness, rect.h, color);
  fill(rect.x + rect.w - thickness, rect.y, thickness, rect.h, color);
}

void Renderer::drawHints(const std::vector<std::string>& hints) {
  if (hints.empty()) return;
  const int count = static_cast<int>(hints.size());
  for (int i = 0; i < count; ++i) {
    const int cx = layout::kWidth * (i + 1) / (count + 1);
    drawTextCentered(cx, 672, hints[static_cast<std::size_t>(i)], 2, kDim);
  }
}

void Renderer::drawTop(const Hud& hud) {
  drawText(36, 20, "ARCARINI", 2, kAmber);
  drawTextCentered(layout::kWidth / 2, 20, hud.clock, 2, kText);
  const SDL_Color icon = kText;
  fill(1048, 22, 22, 14, icon);
  fill(1054, 18, 10, 4, icon);
  fill(1052, 28, 4, 4, hud.pads > 0 ? kAmber : kDim);
  fill(1062, 28, 4, 4, hud.pads > 0 ? kAmber : kDim);
  drawText(1076, 20, std::to_string(hud.pads), 2, hud.pads > 0 ? kText : kDim);

  const SDL_Color wifi = hud.wifi ? kAmber : kDim;
  fill(1148, 18, 4, 4, wifi);
  fill(1142, 24, 16, 3, wifi);
  fill(1136, 30, 28, 3, wifi);

  const SDL_Color bt = hud.bluetooth ? kAmber : kDim;
  fill(1204, 16, 4, 22, bt);
  fill(1196, 22, 10, 4, bt);
  fill(1208, 28, 8, 4, bt);

  const layout::Rect mark = layout::gear();
  stroke(mark, 2, hud.settings ? kAmber : kDim);
  fill(mark.x + 11, mark.y + 11, 6, 6, hud.settings ? kAmber : kDim);
  fill(36, 56, layout::kWidth - 72, 1, kLine);
}

void Renderer::drawMark(layout::Rect area, const std::string& id) {
  const unsigned hash = hashText(id);
  const int kind = static_cast<int>(hash % 3);
  const int cx = area.x + area.w / 2;
  const int cy = area.y + area.h / 2;
  if (kind == 0) {
    for (int i = 0; i < 46; ++i) {
      const int w = i < 23 ? i * 2 : (45 - i) * 2;
      fill(cx - w / 2, cy - 23 + i, std::max(2, w), 2, kAmber);
    }
  } else if (kind == 1) {
    for (int i = 0; i < 5; ++i) {
      const int h = 20 + static_cast<int>((hash >> (i * 3)) & 31);
      fill(cx - 46 + i * 20, cy + 24 - h, 10, h, kAmber);
    }
  } else {
    stroke({cx - 36, cy - 36, 72, 72}, 4, kAmber);
    fill(cx - 8, cy - 8, 16, 16, kAmber);
  }
}

void Renderer::drawHome(const UiState& ui, const std::vector<GameManifest>& games, const Hud& hud) {
  drawTop(hud);
  if (games.empty()) {
    drawTextCentered(layout::kWidth / 2, 320, "VAZIO", 3, kDim);
    drawHints(hud.hints);
    return;
  }
  const int selected = ui.gameIndex();
  for (int i = 0; i < static_cast<int>(games.size()); ++i) {
    const layout::Rect rect = layout::card(i, selected);
    if (rect.x > layout::kWidth || rect.x + rect.w < 0) continue;
    const bool on = i == selected;
    fill(rect, kElev);
    stroke(rect, on ? 2 : 1, on ? kAmber : kLine);
    const layout::Rect art{rect.x + 14, rect.y + 14, rect.w - 28, 214};
    fill(art, kBg);
    if (SDL_Texture* texture = cover(games[static_cast<std::size_t>(i)].coverPath())) {
      const SDL_Rect dest{art.x, art.y, art.w, art.h};
      SDL_RenderCopy(renderer_, texture, nullptr, &dest);
    } else {
      drawMark(art, games[static_cast<std::size_t>(i)].id);
    }
    if (!on) fill(rect.x, rect.y, rect.w, rect.h, SDL_Color{20, 18, 16, 150});
    const std::string title = toUpperAscii(games[static_cast<std::size_t>(i)].title);
    drawTextCentered(rect.x + rect.w / 2, rect.y + 248, title, 2, on ? kAmber : kText);
    drawTextCentered(rect.x + rect.w / 2, rect.y + 300, runtimeTag(games[static_cast<std::size_t>(i)].runtime), 2,
                     on ? kAmber : kDim);
  }
  drawHints(hud.hints);
}

void Renderer::drawSettings(const UiState& ui, const Hud& hud) {
  drawTop(hud);
  const layout::Rect panel = layout::panel();
  fill(panel, kElev);
  stroke(panel, 1, kAmber);
  fill(panel.x + layout::kRailW, panel.y, 1, panel.h, kLine);
  for (int i = 0; i < 4; ++i) {
    const auto tab = static_cast<SettingsTab>(i);
    const layout::Rect rect = layout::tabButton(i);
    const bool on = ui.tab() == tab;
    if (on) fill(rect, kBg);
    if (on) fill(rect.x, rect.y, 2, rect.h, kAmber);
    drawText(rect.x + 16, rect.y + 12, settingsTabLabel(tab), 2, on ? kAmber : kDim);
  }
  const int contentX = panel.x + layout::kRailW + 28;
  if (hud.busy) fill(contentX, panel.y + 36, 8, 8, kAmber);
  if (ui.tab() == SettingsTab::Volume) {
    drawText(contentX, panel.y + 88, std::to_string(ui.volume()), 6, kAmber);
    const layout::Rect bar = layout::volumeBar();
    fill(bar, kLine);
    fill(bar.x, bar.y, std::max(2, bar.w * ui.volume() / 100), bar.h, kAmber);
    drawText(contentX, panel.y + 260, ui.menuSounds() ? "SOM ON" : "SOM OFF", 2, kText);
  } else {
    for (int i = 0; i < static_cast<int>(hud.rows.size()); ++i) {
      const layout::Rect rect = layout::listRow(i);
      if (rect.y + rect.h > panel.y + panel.h - 16) break;
      const bool on = i == ui.listIndex();
      if (on) fill(rect, kBg);
      const SDL_Color color = on ? kAmber : kText;
      drawText(rect.x + 12, rect.y + 10, toUpperAscii(hud.rows[static_cast<std::size_t>(i)].label), 2, color);
      const std::string& tag = hud.rows[static_cast<std::size_t>(i)].tag;
      if (!tag.empty()) {
        const int width = textWidth(tag, 2);
        drawText(rect.x + rect.w - width - 12, rect.y + 10, tag, 2, on ? kAmber : kDim);
      }
    }
  }
  drawHints(hud.hints);
}

void Renderer::drawPassword(const UiState& ui, const Hud& hud) {
  drawTop(hud);
  const layout::Rect panel = layout::panel();
  fill(panel, kElev);
  stroke(panel, 1, kAmber);
  drawText(panel.x + 36, panel.y + 36, toUpperAscii(ui.pendingSsid()), 2, kAmber);
  const std::string masked(ui.password().size(), '*');
  drawText(panel.x + 36, panel.y + 84, masked.empty() ? "_" : masked, 2, kText);
  for (int row = 0; row < 5; ++row) {
    const int cols = row == 4 ? 2 : 10;
    for (int col = 0; col < cols; ++col) {
      const layout::Rect rect = layout::keyCap(row, col);
      const bool on = ui.keyRow() == row && ui.keyCol() == col;
      if (on) fill(rect, kBg);
      stroke(rect, 1, on ? kAmber : kLine);
      const KeyCap key = UiState::keyAt(row, col);
      std::string label = " ";
      if (key.kind == KeyKind::Backspace) label = "DEL";
      else if (key.kind == KeyKind::Ok) label = "OK";
      else label = std::string(1, key.ch);
      drawTextCentered(rect.x + rect.w / 2, rect.y + 12, label, 2, on ? kAmber : kText);
    }
  }
  drawHints(hud.hints);
}

void Renderer::drawHolding(const Hud& hud) {
  drawTextCentered(layout::kWidth / 2, 280, toUpperAscii(hud.holdingTitle), 4, kAmber);
  drawTextCentered(layout::kWidth / 2, 360, hud.holdingTag, 2, kDim);
  drawHints(hud.hints);
}

void Renderer::draw(const UiState& ui, const std::vector<GameManifest>& games, const Hud& hud) {
  if (!renderer_ || !target_) return;
  SDL_SetRenderTarget(renderer_, target_);
  SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
  fill(0, 0, layout::kWidth, layout::kHeight, kBg);
  if (hud.holding) drawHolding(hud);
  else if (ui.screen() == Screen::Home) drawHome(ui, games, hud);
  else if (ui.screen() == Screen::Password) drawPassword(ui, hud);
  else drawSettings(ui, hud);
  if (!hud.toast.empty()) drawTextCentered(layout::kWidth / 2, 628, hud.toast, 2, kAmber);
}

void Renderer::present() {
  if (!renderer_ || !target_) return;
  int width = layout::kWidth;
  int height = layout::kHeight;
  SDL_GetRendererOutputSize(renderer_, &width, &height);
  const float scale = std::min(width / static_cast<float>(layout::kWidth), height / static_cast<float>(layout::kHeight));
  const int destW = std::max(1, static_cast<int>(std::lround(layout::kWidth * scale)));
  const int destH = std::max(1, static_cast<int>(std::lround(layout::kHeight * scale)));
  const SDL_Rect dest{(width - destW) / 2, (height - destH) / 2, destW, destH};
  SDL_SetRenderTarget(renderer_, nullptr);
  SDL_SetRenderDrawColor(renderer_, kBg.r, kBg.g, kBg.b, 255);
  SDL_RenderClear(renderer_);
  SDL_RenderCopy(renderer_, target_, nullptr, &dest);
  SDL_RenderPresent(renderer_);
}

bool Renderer::logicalPoint(int windowX, int windowY, int& x, int& y) const {
  if (!renderer_) return false;
  int windowW = 0;
  int windowH = 0;
  int outputW = 0;
  int outputH = 0;
  if (!window_) return false;
  SDL_GetWindowSize(window_, &windowW, &windowH);
  SDL_GetRendererOutputSize(renderer_, &outputW, &outputH);
  if (windowW <= 0 || windowH <= 0 || outputW <= 0 || outputH <= 0) return false;
  const float px = windowX * (outputW / static_cast<float>(windowW));
  const float py = windowY * (outputH / static_cast<float>(windowH));
  const float scale =
      std::min(outputW / static_cast<float>(layout::kWidth), outputH / static_cast<float>(layout::kHeight));
  const float destW = layout::kWidth * scale;
  const float destH = layout::kHeight * scale;
  const float originX = (outputW - destW) / 2.f;
  const float originY = (outputH - destH) / 2.f;
  x = static_cast<int>((px - originX) / scale);
  y = static_cast<int>((py - originY) / scale);
  return x >= 0 && y >= 0 && x < layout::kWidth && y < layout::kHeight;
}

bool Renderer::saveBmp(const std::filesystem::path& path) {
  if (!renderer_ || !target_) return false;
  SDL_Surface* surface =
      SDL_CreateRGBSurfaceWithFormat(0, layout::kWidth, layout::kHeight, 32, SDL_PIXELFORMAT_RGBA32);
  if (!surface) return false;
  SDL_SetRenderTarget(renderer_, target_);
  if (SDL_RenderReadPixels(renderer_, nullptr, SDL_PIXELFORMAT_RGBA32, surface->pixels, surface->pitch) != 0) {
    SDL_FreeSurface(surface);
    return false;
  }
  SDL_Surface* converted = SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_RGB24, 0);
  SDL_FreeSurface(surface);
  if (!converted) return false;
  const int rc = SDL_SaveBMP(converted, path.string().c_str());
  SDL_FreeSurface(converted);
  return rc == 0;
}

}  // namespace arcarini
