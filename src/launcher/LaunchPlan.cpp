#include "launcher/LaunchPlan.hpp"

#include "core/Utf8.hpp"

#include <sstream>

namespace arcarini {
namespace {

bool startsWith(std::string_view text, std::string_view prefix) {
  return text.size() >= prefix.size() && text.substr(0, prefix.size()) == prefix;
}

std::filesystem::path resolveCwd(const GameManifest& game) {
  if (game.workingDir.empty()) return game.root;
  const std::filesystem::path working(game.workingDir);
  return working.is_absolute() ? working : game.root / working;
}

void mergeEnv(SpawnRequest& request, const GameManifest& game, const BrowserSettings& browser) {
  request.env = browser.env;
  for (const auto& entry : game.env) request.env[entry.first] = entry.second;
}

}  // namespace

std::optional<LaunchPlan> makeLaunchPlan(const GameManifest& game, const BrowserSettings& browser, int port,
                                         std::string* error) {
  LaunchPlan plan;
  plan.gameId = game.id;
  plan.process.cwd = resolveCwd(game);
  mergeEnv(plan.process, game, browser);

  if (game.runtime == Runtime::Web) {
    if (browser.command.empty()) {
      if (error) *error = "navegador ausente";
      return std::nullopt;
    }
    std::string url;
    if (startsWith(game.entry, "http://") || startsWith(game.entry, "https://")) {
      url = game.entry;
    } else {
      std::filesystem::path entry(game.entry);
      if (!entry.is_absolute()) entry = game.root / entry;
      std::error_code fsError;
      if (std::filesystem::is_regular_file(entry, fsError)) {
        plan.serveRoot = entry.parent_path();
        url = "http://127.0.0.1:" + std::to_string(port) + "/" + entry.filename().string();
      } else if (std::filesystem::is_directory(entry, fsError)) {
        plan.serveRoot = entry;
        url = "http://127.0.0.1:" + std::to_string(port) + "/";
      } else {
        if (error) *error = "entry web ausente";
        return std::nullopt;
      }
      plan.serveFiles = true;
    }
    plan.openUrl = url;
    plan.process.file = browser.command;
    plan.process.detach = browser.detach;
    if (startsWith(url, "http://") || startsWith(url, "https://")) plan.process.cwd.clear();
    bool sawUrl = false;
    for (const auto& arg : browser.args) {
      const auto pos = arg.find("{url}");
      if (pos == std::string::npos) {
        plan.process.args.push_back(arg);
        continue;
      }
      sawUrl = true;
      plan.process.args.push_back(arg.substr(0, pos) + url + arg.substr(pos + 5));
    }
    if (!sawUrl) plan.process.args.push_back(url);
    plan.process.args.insert(plan.process.args.end(), game.args.begin(), game.args.end());
    return plan;
  }

  std::filesystem::path entry(game.entry);
  std::filesystem::path resolved;
  if (entry.is_absolute()) {
    resolved = entry;
  } else {
    const auto local = game.root / entry;
    std::error_code fsError;
    if (std::filesystem::exists(local, fsError)) resolved = local;
    else if (game.runtime == Runtime::Command) resolved = entry;
    else {
      if (error) *error = "binario ausente";
      return std::nullopt;
    }
  }
  if (game.runtime == Runtime::Native) {
    std::error_code fsError;
    if (!std::filesystem::is_regular_file(resolved, fsError)) {
      if (error) *error = "binario ausente";
      return std::nullopt;
    }
  }
  plan.process.file = resolved.string();
  plan.process.args = game.args;
  return plan;
}

std::string handoffScript(const LaunchPlan& plan, const std::filesystem::path& arcariniExe, int port) {
  std::ostringstream out;
  out << "#!/bin/sh\nset -u\n";
  if (!plan.process.cwd.empty()) {
    out << "cd " << shellQuote(plan.process.cwd.string()) << " || exit 1\n";
  }
  for (const auto& entry : plan.process.env) {
    if (!isEnvName(entry.first)) continue;
    out << "export " << entry.first << "=" << shellQuote(entry.second) << "\n";
  }
  if (plan.serveFiles) {
    out << shellQuote(arcariniExe.string()) << " --serve " << shellQuote(plan.serveRoot.string()) << " " << port
        << " &\n";
    out << "srv=$!\n";
  }
  out << shellQuote(plan.process.file);
  for (const auto& arg : plan.process.args) out << ' ' << shellQuote(arg);
  out << "\n";
  if (plan.serveFiles) {
    out << "status=$?\nkill \"$srv\" 2>/dev/null\nwait \"$srv\" 2>/dev/null\nexit \"$status\"\n";
  }
  return out.str();
}

}  // namespace arcarini
