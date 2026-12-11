#include "core/Log.hpp"

#include <iostream>

namespace arcarini::log {
namespace {
bool gVerbose = false;
}

void setVerbose(bool enabled) { gVerbose = enabled; }
bool verbose() { return gVerbose; }

void info(std::string_view message) {
  if (gVerbose) std::cerr << "arcarini: " << message << '\n';
}

void warn(std::string_view message) { std::cerr << "arcarini: " << message << '\n'; }

void error(std::string_view message) { std::cerr << "arcarini: erro: " << message << '\n'; }

}  // namespace arcarini::log
