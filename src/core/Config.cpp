#include "core/Config.hpp"

#include "core/File.hpp"
#include "core/Utf8.hpp"

#include <algorithm>
#include <cstdlib>
#include <functional>

namespace arcarini {
namespace {

constexpr std::string_view kDefaultConfig = R"({
  "width": 1280,
  "height": 720,
  "fullscreen": false,
  "launchMode": "inprocess",
  "httpPort": 8765,
  "menuSounds": true,
  "volume": 70,
  "quitHoldMs": 1500,
  "allowQuit": true,
  "devEscapeQuits": true,
  "gamesDir": "games",
  "fontPath": "",
  "browser": {
    "command": "",
    "args": [],
    "detach": false,
    "env": {}
  }
})";

int clampInt(int value, int lo, int hi) { return std::max(lo, std::min(value, hi)); }

void readBrowser(const Json& doc, BrowserSettings& browser) {
  const Json* node = doc.find("browser");
  if (!node || node->type != Json::Type::Object) return;
  browser.command = node->stringOr("command", "");
  browser.detach = node->boolOr("detach", false);
  if (const Json* args = node->find("args"); args && args->type == Json::Type::Array) {
    browser.args.clear();
    for (const Json& item : args->arr) {
      if (item.type == Json::Type::String) browser.args.push_back(item.str);
    }
  }
  if (const Json* env = node->find("env"); env && env->type == Json::Type::Object) {
    browser.env.clear();
    for (const auto& entry : env->obj) {
      if (entry.second.type == Json::Type::String && isEnvName(entry.first)) {
        browser.env[entry.first] = entry.second.str;
      }
    }
  }
}

}  // namespace

AppConfig defaultConfig() {
  AppConfig config;
  auto parsed = Json::parse(kDefaultConfig);
  if (parsed) config.document = *parsed;
  readBrowser(config.document, config.browser);
  return config;
}

bool loadConfigFile(const std::filesystem::path& path, AppConfig& out, std::string* error) {
  const auto text = readTextFile(path);
  if (!text) {
    if (error) *error = "nao abriu " + path.string();
    return false;
  }
  auto parsed = Json::parse(*text, error);
  if (!parsed || parsed->type != Json::Type::Object) {
    if (error && error->empty()) *error = "config nao e objeto";
    return false;
  }
  AppConfig config = defaultConfig();
  config.document = *parsed;
  config.source = path;
  config.width = clampInt(parsed->intOr("width", config.width), 320, 3840);
  config.height = clampInt(parsed->intOr("height", config.height), 240, 2160);
  config.fullscreen = parsed->boolOr("fullscreen", config.fullscreen);
  config.launchMode = parsed->stringOr("launchMode", config.launchMode);
  if (config.launchMode != "inprocess" && config.launchMode != "handoff") config.launchMode = "inprocess";
  config.httpPort = clampInt(parsed->intOr("httpPort", config.httpPort), 1, 65535);
  config.menuSounds = parsed->boolOr("menuSounds", config.menuSounds);
  config.volume = clampInt(parsed->intOr("volume", config.volume), 0, 100);
  config.quitHoldMs = clampInt(parsed->intOr("quitHoldMs", config.quitHoldMs), 200, 10000);
  config.allowQuit = parsed->boolOr("allowQuit", config.allowQuit);
  config.devEscapeQuits = parsed->boolOr("devEscapeQuits", config.devEscapeQuits);
  config.gamesDir = parsed->stringOr("gamesDir", config.gamesDir);
  config.fontPath = parsed->stringOr("fontPath", config.fontPath);
  config.browser = {};
  readBrowser(*parsed, config.browser);
  out = std::move(config);
  return true;
}

bool saveConfigFile(const AppConfig& config, std::string* error) {
  if (config.source.empty()) {
    if (error) *error = "config sem caminho";
    return false;
  }
  if (!writeTextFile(config.source, config.document.dump())) {
    if (error) *error = "nao gravou " + config.source.string();
    return false;
  }
  return true;
}

void applyAudioPrefs(AppConfig& config, int volume, bool menuSounds) {
  config.volume = clampInt(volume, 0, 100);
  config.menuSounds = menuSounds;
  if (config.document.type != Json::Type::Object) config.document = Json::object();
  config.document.set("volume", Json::numberValue(config.volume));
  config.document.set("menuSounds", Json::boolean(config.menuSounds));
}

BrowserSettings resolveBrowser(BrowserSettings settings, const std::function<bool(const std::string&)>& exists,
                               bool apple) {
  if (!settings.command.empty()) return settings;
  if (exists("cog")) {
    settings.command = "cog";
    const char* wayland = std::getenv("WAYLAND_DISPLAY");
    if (wayland != nullptr && wayland[0] != '\0') {
      if (settings.args.empty()) settings.args = {"{url}"};
      if (!settings.env.count("COG_PLATFORM_WL_VIEW_FULLSCREEN")) {
        settings.env["COG_PLATFORM_WL_VIEW_FULLSCREEN"] = "1";
      }
    } else if (settings.args.empty()) {
      settings.args = {"-P", "drm", "{url}"};
      settings.env["COG_PLATFORM_NAME"] = "drm";
    }
    return settings;
  }
  const char* chromium[] = {"chromium", "chromium-browser", "google-chrome", "google-chrome-stable", nullptr};
  for (int i = 0; chromium[i] != nullptr; ++i) {
    if (!exists(chromium[i])) continue;
    settings.command = chromium[i];
    if (settings.args.empty()) {
      settings.args = {"--kiosk",
                       "--app={url}",
                       "--noerrdialogs",
                       "--disable-infobars",
                       "--disable-session-crashed-bubble",
                       "--autoplay-policy=no-user-gesture-required",
                       "--start-fullscreen"};
    }
    return settings;
  }
  if (apple && exists("open")) {
    settings.command = "open";
    settings.detach = true;
    if (settings.args.empty()) settings.args = {"{url}"};
  }
  return settings;
}

bool commandOnPath(const std::string& name) {
  if (name.empty()) return false;
  if (name.find('/') != std::string::npos) {
    std::error_code error;
    return std::filesystem::is_regular_file(name, error);
  }
  const char* path = std::getenv("PATH");
  if (!path) return false;
  std::string paths(path);
  std::size_t start = 0;
  while (start <= paths.size()) {
    const std::size_t end = paths.find(':', start);
    const std::size_t count = (end == std::string::npos ? paths.size() : end) - start;
    const auto candidate = std::filesystem::path(paths.substr(start, count)) / name;
    std::error_code error;
    if (std::filesystem::is_regular_file(candidate, error)) return true;
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return false;
}

}  // namespace arcarini
