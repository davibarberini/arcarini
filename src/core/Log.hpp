#pragma once

#include <string_view>

namespace arcarini::log {

void setVerbose(bool enabled);
bool verbose();
void info(std::string_view message);
void warn(std::string_view message);
void error(std::string_view message);

}  // namespace arcarini::log
