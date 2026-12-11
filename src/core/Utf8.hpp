#pragma once

#include <cctype>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace arcarini {

inline bool nextCodepoint(std::string_view text, std::size_t& index, char32_t& cp) {
  if (index >= text.size()) return false;
  const auto b0 = static_cast<unsigned char>(text[index]);
  if (b0 < 0x80) {
    cp = b0;
    ++index;
    return true;
  }
  if ((b0 & 0xE0) == 0xC0 && index + 1 < text.size()) {
    const auto b1 = static_cast<unsigned char>(text[index + 1]);
    cp = (static_cast<char32_t>(b0 & 0x1F) << 6) | (b1 & 0x3F);
    index += 2;
    return true;
  }
  if ((b0 & 0xF0) == 0xE0 && index + 2 < text.size()) {
    const auto b1 = static_cast<unsigned char>(text[index + 1]);
    const auto b2 = static_cast<unsigned char>(text[index + 2]);
    cp = (static_cast<char32_t>(b0 & 0x0F) << 12) | (static_cast<char32_t>(b1 & 0x3F) << 6) | (b2 & 0x3F);
    index += 3;
    return true;
  }
  if ((b0 & 0xF8) == 0xF0 && index + 3 < text.size()) {
    const auto b1 = static_cast<unsigned char>(text[index + 1]);
    const auto b2 = static_cast<unsigned char>(text[index + 2]);
    const auto b3 = static_cast<unsigned char>(text[index + 3]);
    cp = (static_cast<char32_t>(b0 & 0x07) << 18) | (static_cast<char32_t>(b1 & 0x3F) << 12) |
         (static_cast<char32_t>(b2 & 0x3F) << 6) | (b3 & 0x3F);
    index += 4;
    return true;
  }
  cp = b0;
  ++index;
  return true;
}

inline void appendUtf8(std::string& out, char32_t cp) {
  if (cp < 0x80) {
    out.push_back(static_cast<char>(cp));
  } else if (cp < 0x800) {
    out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
    out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
  } else if (cp < 0x10000) {
    out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
    out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
    out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
  } else {
    out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
    out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
    out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
    out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
  }
}

inline char32_t foldCase(char32_t cp) {
  if (cp >= U'a' && cp <= U'z') return cp - 32;
  switch (cp) {
    case U'á':
      return U'Á';
    case U'à':
      return U'À';
    case U'â':
      return U'Â';
    case U'ã':
      return U'Ã';
    case U'ç':
      return U'Ç';
    case U'é':
      return U'É';
    case U'ê':
      return U'Ê';
    case U'í':
      return U'Í';
    case U'ó':
      return U'Ó';
    case U'ô':
      return U'Ô';
    case U'õ':
      return U'Õ';
    case U'ú':
      return U'Ú';
    case U'ü':
      return U'Ü';
    default:
      return cp;
  }
}

inline std::string toUpperAscii(std::string_view text) {
  std::string out;
  std::size_t index = 0;
  char32_t cp = 0;
  while (nextCodepoint(text, index, cp)) appendUtf8(out, foldCase(cp));
  return out;
}

inline std::string shellQuote(std::string_view text) {
  std::string out;
  out.push_back('\'');
  for (char ch : text) {
    if (ch == '\'') out += "'\\''";
    else out.push_back(ch);
  }
  out.push_back('\'');
  return out;
}

inline bool isEnvName(std::string_view text) {
  if (text.empty()) return false;
  const auto first = static_cast<unsigned char>(text.front());
  if (!(std::isalpha(first) || text.front() == '_')) return false;
  for (char ch : text) {
    const auto c = static_cast<unsigned char>(ch);
    if (!(std::isalnum(c) || ch == '_')) return false;
  }
  return true;
}

inline bool isBluetoothAddress(std::string_view text) {
  if (text.size() != 17) return false;
  for (std::size_t i = 0; i < text.size(); ++i) {
    const char ch = text[i];
    if (i % 3 == 2) {
      if (ch != ':') return false;
      continue;
    }
    const bool hex = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f') || (ch >= 'A' && ch <= 'F');
    if (!hex) return false;
  }
  return true;
}

inline std::optional<std::string> percentDecode(std::string_view text) {
  std::string out;
  out.reserve(text.size());
  auto hex = [](char ch) -> int {
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
    if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
    return -1;
  };
  for (std::size_t i = 0; i < text.size(); ++i) {
    if (text[i] != '%') {
      out.push_back(text[i]);
      continue;
    }
    if (i + 2 >= text.size()) return std::nullopt;
    const int hi = hex(text[i + 1]);
    const int lo = hex(text[i + 2]);
    if (hi < 0 || lo < 0) return std::nullopt;
    out.push_back(static_cast<char>((hi << 4) | lo));
    i += 2;
  }
  return out;
}

}  // namespace arcarini
