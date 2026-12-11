#pragma once

#include "core/Json.hpp"

#include <filesystem>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace arcarini {

struct BrowserSettings {
  std::string command;
  std::vector<std::string> args;
  bool detach = false;
  std::map<std::string, std::string> env;
};

struct AppConfig {
  int width = 1280;
  int height = 720;
  bool fullscreen = false;
  std::string launchMode = "inprocess";
  int httpPort = 8765;
  bool menuSounds = true;
  int volume = 70;
  int quitHoldMs = 1500;
  bool allowQuit = true;
  bool devEscapeQuits = true;
  std::string gamesDir = "games";
  std::string fontPath;
  BrowserSettings browser;
  std::filesystem::path source;
  Json document;
};

AppConfig defaultConfig();
bool loadConfigFile(const std::filesystem::path& path, AppConfig& out, std::string* error);
bool saveConfigFile(const AppConfig& config, std::string* error);
void applyAudioPrefs(AppConfig& config, int volume, bool menuSounds);

BrowserSettings resolveBrowser(BrowserSettings settings, const std::function<bool(const std::string&)>& exists,
                               bool apple);
bool commandOnPath(const std::string& name);

}  // namespace arcarini
