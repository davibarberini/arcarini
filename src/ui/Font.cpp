#include "ui/Font.hpp"

#include "core/Utf8.hpp"
#include "ui/FontData.hpp"

namespace arcarini::font {

const std::uint8_t* glyph(char32_t codepoint) {
  const char32_t folded = foldCase(codepoint);
  for (const FontGlyph& entry : kFontGlyphs) {
    if (entry.codepoint == folded) return entry.rows;
  }
  return nullptr;
}

int measure(std::string_view text, int scale) {
  if (scale < 1) scale = 1;
  int count = 0;
  std::size_t index = 0;
  char32_t cp = 0;
  while (nextCodepoint(text, index, cp)) ++count;
  return count * 8 * scale;
}

bool covers(std::string_view text) {
  std::size_t index = 0;
  char32_t cp = 0;
  while (nextCodepoint(text, index, cp)) {
    if (!glyph(cp)) return false;
  }
  return true;
}

}  // namespace arcarini::font
