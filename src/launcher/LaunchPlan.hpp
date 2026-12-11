#pragma once

#include "core/Config.hpp"
#include "library/Manifest.hpp"
#include "launcher/Process.hpp"

#include <optional>
#include <string>

namespace arcarini {

struct LaunchPlan {
  std::string gameId;
  bool serveFiles = false;
  std::filesystem::path serveRoot;
  std::string openUrl;
  SpawnRequest process;
};

std::optional<LaunchPlan> makeLaunchPlan(const GameManifest& game, const BrowserSettings& browser, int port,
                                         std::string* error);

std::string handoffScript(const LaunchPlan& plan, const std::filesystem::path& arcariniExe, int port);

}  // namespace arcarini
