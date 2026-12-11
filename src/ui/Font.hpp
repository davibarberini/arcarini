#pragma once

#include <cstdint>
#include <string_view>

namespace arcarini::font {

const std::uint8_t* glyph(char32_t codepoint);
int measure(std::string_view text, int scale);
bool covers(std::string_view text);

}  // namespace arcarini::font
