#pragma once

#include "app/Cli.hpp"
#include "audio/Sfx.hpp"
#include "core/Config.hpp"
#include "input/Input.hpp"
#include "launcher/EvdevMonitor.hpp"
#include "launcher/HttpServer.hpp"
#include "launcher/LaunchController.hpp"
#include "launcher/Process.hpp"
#include "launcher/QuitChord.hpp"
#include "library/Manifest.hpp"
#include "system/Services.hpp"
#include "ui/Renderer.hpp"
#include "ui/UiState.hpp"

#include <chrono>
#include <functional>
#include <future>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

struct SDL_Window;
struct SDL_Renderer;

namespace arcarini {

class Application {
 public:
  int run(const Cli& cli);

 private:
  enum class Suspend { None, Hide, Release, Holding };

  bool boot();
  void shutdown();
  bool createVideo();
  void releaseVideo();
  void restoreShell();
  FrameContext makeContext() const;
  std::vector<std::string> hints() const;
  std::vector<RowView> rows() const;
  Hud makeHud() const;
  void render();
  void dispatch(const Command& command);
  void launchGame(const GameManifest& game);
  std::unique_ptr<IProcess> spawnGame(const GameManifest& game, std::string& error);
  void pumpGame(std::int64_t now);
  void pollWork();
  void pollIcons(std::int64_t now);
  void maybeRefresh();
  void beginWork(std::function<std::function<void()>()> work);
  void showToast(std::string text);
  void handleClick(int x, int y);
  std::filesystem::path findConfig() const;
  std::filesystem::path findGames() const;
  std::filesystem::path findMappings() const;

  Cli cli_;
  AppConfig config_;
  std::filesystem::path exe_;
  std::filesystem::path gamesDir_;
  bool mock_ = false;
  SystemServices systems_;
  std::vector<GameManifest> games_;
  std::vector<BtDevice> devices_;
  std::vector<WifiNetwork> networks_;
  UiState ui_;
  Input input_;
  Sfx sfx_;
  Renderer renderer_;
  SDL_Window* window_ = nullptr;
  SDL_Renderer* sdl_ = nullptr;
  PosixProcessService processes_;
  LaunchController launcher_;
  HttpServer server_;
  std::unique_ptr<EvdevMonitor> monitor_;
  std::unique_ptr<QuitChord> chord_;
  Suspend suspend_ = Suspend::None;
  bool suspended_ = false;
  bool running_ = false;
  int exitCode_ = 0;
  bool wifiUp_ = false;
  bool btUp_ = false;
  bool askedControllers_ = false;
  bool askedWifi_ = false;
  std::string toast_;
  std::int64_t toastUntil_ = 0;
  std::int64_t lastIcons_ = 0;
  std::optional<std::future<std::function<void()>>> pending_;
  std::optional<std::future<std::pair<bool, bool>>> icons_;
  std::string holdingTitle_;
  std::string holdingTag_;
};

}  // namespace arcarini
