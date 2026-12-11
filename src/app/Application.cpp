#include "app/Application.hpp"

#include "core/File.hpp"
#include "core/Log.hpp"
#include "launcher/LaunchPlan.hpp"
#include "ui/Layout.hpp"

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

#include <algorithm>
#include <csignal>
#include <cstdio>
#include <cstring>
#include <ctime>

#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

namespace arcarini {
namespace {

std::int64_t nowMs() { return static_cast<std::int64_t>(SDL_GetTicks()); }

volatile std::sig_atomic_t askedStop = 0;

void onStopSignal(int sig) {
  if (askedStop) {
    std::signal(sig, SIG_DFL);
    std::raise(sig);
    return;
  }
  askedStop = 1;
}

std::filesystem::path executablePath(const std::string& argv0) {
#if defined(__APPLE__)
  char buffer[4096];
  uint32_t size = sizeof(buffer);
  if (_NSGetExecutablePath(buffer, &size) == 0) return std::filesystem::weakly_canonical(buffer);
#elif defined(__linux__)
  std::error_code error;
  const auto path = std::filesystem::weakly_canonical("/proc/self/exe", error);
  if (!error) return path;
#else
  (void)argv0;
#endif
  return std::filesystem::absolute(argv0);
}

std::string clockText() {
  const std::time_t now = std::time(nullptr);
  std::tm local{};
#if defined(_WIN32)
  localtime_s(&local, &now);
#else
  localtime_r(&now, &local);
#endif
  char buffer[8];
  std::snprintf(buffer, sizeof(buffer), "%02d:%02d", local.tm_hour, local.tm_min);
  return buffer;
}

const char* driverName() {
  const char* name = SDL_GetCurrentVideoDriver();
  return name ? name : "";
}

}  // namespace

int Application::run(const Cli& cli) {
  cli_ = cli;
  if (!boot()) return 1;
  if (!cli_.screenshot.empty()) {
    render();
    const bool saved = renderer_.saveBmp(cli_.screenshot);
    shutdown();
    return saved ? 0 : 1;
  }
  std::signal(SIGINT, onStopSignal);
  std::signal(SIGTERM, onStopSignal);
  running_ = true;
  while (running_) {
    if (askedStop) break;
    const std::int64_t frameStart = nowMs();
    if (launcher_.phase() == LaunchController::Phase::Running) {
      pumpGame(frameStart);
    } else {
      pollWork();
      pollIcons(frameStart);
      maybeRefresh();
      if (toastUntil_ > 0 && frameStart > toastUntil_) toast_.clear();
      const InputFrame frame = input_.pump(frameStart, true);
      if (frame.quit && config_.allowQuit) running_ = false;
      const FrameContext context = makeContext();
      ui_.clampLists(context.gameCount, context.listCount);
      for (Action action : frame.actions) {
        const bool acted = ui_.handle(action, context);
        const auto commands = ui_.takeCommands();
        if (!commands.empty()) {
          sfx_.playConfirm();
          for (const Command& command : commands) dispatch(command);
        } else if (acted) {
          if (action == Action::Back) sfx_.playBack();
          else sfx_.playNavigate();
        }
      }
      if (frame.mouseDown) {
        int x = 0;
        int y = 0;
        if (renderer_.logicalPoint(frame.mouseX, frame.mouseY, x, y)) handleClick(x, y);
      }
      render();
      renderer_.present();
    }
    const std::int64_t elapsed = nowMs() - frameStart;
    if (elapsed < 16 && launcher_.phase() != LaunchController::Phase::Running) {
      SDL_Delay(static_cast<Uint32>(16 - elapsed));
    }
  }
  shutdown();
  return exitCode_;
}

bool Application::boot() {
  log::setVerbose(cli_.verbose);
  exe_ = executablePath(cli_.argv0);
  const auto configPath = findConfig();
  if (!configPath.empty()) {
    std::string error;
    if (!loadConfigFile(configPath, config_, &error)) {
      log::error(error);
      config_ = defaultConfig();
    }
  } else {
    config_ = defaultConfig();
  }
  if (cli_.fullscreen) config_.fullscreen = true;
  if (cli_.windowed) config_.fullscreen = false;
  mock_ = cli_.mock;
  gamesDir_ = findGames();
  std::vector<std::string> warnings;
  games_ = scanLibrary(gamesDir_, &warnings);
  for (const auto& warning : warnings) log::warn(warning);
  log::info("jogos: " + std::to_string(games_.size()));

  systems_ = createSystemServices(mock_);
  ui_.setVolume(config_.volume);
  ui_.setMenuSounds(config_.menuSounds);
  if (mock_) {
    devices_ = systems_.bluetooth->scan();
    networks_ = systems_.wifi->scan();
    wifiUp_ = systems_.wifi->connected();
    btUp_ = systems_.bluetooth->anyConnected();
    askedControllers_ = true;
    askedWifi_ = true;
  } else {
    systems_.audio->setVolume(config_.volume);
  }
  if (cli_.screen == "settings" || cli_.screen == "controllers") ui_.show(Screen::Settings, SettingsTab::Controllers);
  else if (cli_.screen == "wifi") ui_.show(Screen::Settings, SettingsTab::Wifi);
  else if (cli_.screen == "volume") ui_.show(Screen::Settings, SettingsTab::Volume);
  else if (cli_.screen == "system") ui_.show(Screen::Settings, SettingsTab::System);

  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
  SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
  SDL_SetHint(SDL_HINT_VIDEO_MINIMIZE_ON_FOCUS_LOSS, "0");
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER | SDL_INIT_AUDIO) != 0) {
    log::error(SDL_GetError());
    return false;
  }
  IMG_Init(IMG_INIT_PNG);
  TTF_Init();
  if (!createVideo()) {
    log::error(SDL_GetError());
    return false;
  }
  input_.loadMappings(findMappings());
  input_.openControllers();
  sfx_.open();
  sfx_.setEnabled(config_.menuSounds);
  sfx_.setVolume(config_.volume);
  monitor_ = std::make_unique<EvdevMonitor>(config_.quitHoldMs);
  chord_ = std::make_unique<QuitChord>(config_.quitHoldMs);
  launcher_.setStarter([this](const GameManifest& game, std::string& error) { return spawnGame(game, error); });
  return true;
}

void Application::shutdown() {
  if (pending_) {
    pending_->wait();
    pending_.reset();
  }
  if (icons_) {
    icons_->wait();
    icons_.reset();
  }
  if (launcher_.phase() == LaunchController::Phase::Running) launcher_.requestStop();
  server_.stop();
  sfx_.close();
  renderer_.close();
  if (sdl_) SDL_DestroyRenderer(sdl_);
  if (window_) SDL_DestroyWindow(window_);
  sdl_ = nullptr;
  window_ = nullptr;
  TTF_Quit();
  IMG_Quit();
  SDL_Quit();
}

bool Application::createVideo() {
  Uint32 flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI;
  if (config_.fullscreen) flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
  window_ = SDL_CreateWindow("Arcarini", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, config_.width, config_.height,
                             flags);
  if (!window_) return false;
  sdl_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (!sdl_) sdl_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_SOFTWARE);
  if (!sdl_) return false;
  if (config_.fullscreen) SDL_ShowCursor(SDL_DISABLE);
  return renderer_.open(window_, sdl_, config_.fontPath);
}

void Application::releaseVideo() {
  renderer_.close();
  if (sdl_) SDL_DestroyRenderer(sdl_);
  if (window_) SDL_DestroyWindow(window_);
  sdl_ = nullptr;
  window_ = nullptr;
  SDL_VideoQuit();
}

void Application::restoreShell() {
  if (suspend_ == Suspend::Release || !window_) {
    SDL_VideoInit(nullptr);
    createVideo();
    input_.openControllers();
  } else if (window_) {
    SDL_ShowWindow(window_);
    SDL_RaiseWindow(window_);
  }
  sfx_.open();
  sfx_.setEnabled(ui_.menuSounds());
  sfx_.setVolume(ui_.volume());
  suspended_ = false;
  suspend_ = Suspend::None;
  if (chord_) chord_->reset();
}

FrameContext Application::makeContext() const {
  FrameContext context;
  context.gameCount = static_cast<int>(games_.size());
  context.allowQuit = config_.allowQuit;
  context.busy = pending_.has_value();
  if (ui_.screen() != Screen::Settings) return context;
  if (ui_.tab() == SettingsTab::Controllers) {
    for (const BtDevice& device : devices_) {
      context.items.push_back(ListItemInfo{device.paired, device.connected, device.trusted, false, false});
      context.labels.push_back(device.name);
    }
  } else if (ui_.tab() == SettingsTab::Wifi) {
    for (const WifiNetwork& network : networks_) {
      context.items.push_back(ListItemInfo{false, false, false, !network.security.empty(), network.inUse});
      context.labels.push_back(network.ssid);
    }
  } else if (ui_.tab() == SettingsTab::System) {
    context.labels.push_back("REINICIAR");
    context.labels.push_back("DESLIGAR");
    if (config_.allowQuit) context.labels.push_back("SAIR");
  }
  context.listCount = static_cast<int>(context.labels.size());
  return context;
}

std::vector<std::string> Application::hints() const {
  if (launcher_.phase() == LaunchController::Phase::Running && suspend_ == Suspend::Holding) return {"B VOLTAR"};
  if (ui_.screen() == Screen::Home) return {"A JOGAR", "B VOLTAR", "START OPÇÕES"};
  if (ui_.screen() == Screen::Password) return {"A OK", "B VOLTAR"};
  if (ui_.tab() == SettingsTab::Volume) return {ui_.menuSounds() ? "A SOM OFF" : "A SOM ON", "B VOLTAR"};
  if (ui_.tab() == SettingsTab::System) return {ui_.powerArmed() ? "A SIM" : "A CONFIRMA", "B VOLTAR"};
  if (ui_.tab() == SettingsTab::Wifi) {
    std::string primary = "A CONECTAR";
    if (ui_.listIndex() >= 0 && ui_.listIndex() < static_cast<int>(networks_.size())) {
      const WifiNetwork& network = networks_[static_cast<std::size_t>(ui_.listIndex())];
      if (network.inUse) primary = "A CORTAR";
      else if (!network.security.empty()) primary = "A SENHA";
    }
    return {primary, "Y BUSCAR", "B VOLTAR"};
  }
  std::string primary = "A PAREAR";
  if (ui_.listIndex() >= 0 && ui_.listIndex() < static_cast<int>(devices_.size())) {
    const BtDevice& device = devices_[static_cast<std::size_t>(ui_.listIndex())];
    if (!device.paired) primary = "A PAREAR";
    else if (!device.connected) primary = "A CONECTAR";
    else primary = "A DESCONECTAR";
  }
  return {primary, "Y BUSCAR", "B VOLTAR"};
}

std::vector<RowView> Application::rows() const {
  std::vector<RowView> list;
  if (ui_.screen() != Screen::Settings) return list;
  if (ui_.tab() == SettingsTab::Controllers) {
    for (const BtDevice& device : devices_) {
      std::string tag;
      if (device.connected) tag = "CONECTADO";
      else if (device.trusted) tag = "CONFIÁVEL";
      else if (device.paired) tag = "PAREADO";
      list.push_back({device.name, tag});
    }
  } else if (ui_.tab() == SettingsTab::Wifi) {
    for (const WifiNetwork& network : networks_) {
      std::string tag = std::to_string(network.signal);
      if (network.inUse) tag += " ON";
      else if (network.security.empty()) tag += " ABERTA";
      list.push_back({network.ssid, tag});
    }
  } else if (ui_.tab() == SettingsTab::System) {
    list.push_back({"REINICIAR", ui_.powerArmed() && ui_.listIndex() == 0 ? "CONFIRMA" : ""});
    list.push_back({"DESLIGAR", ui_.powerArmed() && ui_.listIndex() == 1 ? "CONFIRMA" : ""});
    if (config_.allowQuit) list.push_back({"SAIR", ui_.powerArmed() && ui_.listIndex() == 2 ? "CONFIRMA" : ""});
  }
  return list;
}

Hud Application::makeHud() const {
  Hud hud;
  hud.clock = clockText();
  hud.wifi = wifiUp_;
  hud.bluetooth = btUp_;
  hud.settings = ui_.screen() != Screen::Home;
  hud.busy = pending_.has_value();
  hud.toast = toast_;
  hud.hints = hints();
  hud.rows = rows();
  hud.holding = launcher_.phase() == LaunchController::Phase::Running && suspend_ == Suspend::Holding;
  hud.holdingTitle = holdingTitle_;
  hud.holdingTag = holdingTag_;
  int pads = input_.controllerCount();
  if (mock_ && pads == 0) {
    for (const BtDevice& device : devices_) {
      if (device.connected) ++pads;
    }
  }
  hud.pads = pads;
  return hud;
}

void Application::render() { renderer_.draw(ui_, games_, makeHud()); }

void Application::showToast(std::string text) {
  toast_ = std::move(text);
  toastUntil_ = nowMs() + 1600;
}

void Application::beginWork(std::function<std::function<void()>()> work) {
  if (pending_) return;
  pending_ = std::async(std::launch::async, std::move(work));
}

void Application::pollWork() {
  if (!pending_) return;
  if (pending_->wait_for(std::chrono::milliseconds(0)) != std::future_status::ready) return;
  auto apply = pending_->get();
  pending_.reset();
  if (apply) apply();
}

void Application::pollIcons(std::int64_t now) {
  if (icons_ && icons_->wait_for(std::chrono::milliseconds(0)) == std::future_status::ready) {
    const auto state = icons_->get();
    icons_.reset();
    wifiUp_ = state.first;
    btUp_ = state.second;
  }
  if (mock_ || icons_ || launcher_.phase() == LaunchController::Phase::Running) return;
  if (lastIcons_ != 0 && now - lastIcons_ < 3000) return;
  lastIcons_ = now;
  auto* wifi = systems_.wifi.get();
  auto* bluetooth = systems_.bluetooth.get();
  icons_ = std::async(std::launch::async, [wifi, bluetooth] {
    return std::make_pair(wifi->connected(), bluetooth->anyConnected());
  });
}

void Application::maybeRefresh() {
  if (pending_ || ui_.screen() != Screen::Settings) return;
  if (ui_.tab() == SettingsTab::Controllers && !askedControllers_) {
    askedControllers_ = true;
    auto* bluetooth = systems_.bluetooth.get();
    beginWork([this, bluetooth]() -> std::function<void()> {
      auto found = bluetooth->paired();
      if (found.empty()) found = bluetooth->scan();
      return [this, found = std::move(found)]() mutable { devices_ = std::move(found); };
    });
  } else if (ui_.tab() == SettingsTab::Wifi && !askedWifi_) {
    askedWifi_ = true;
    auto* wifi = systems_.wifi.get();
    beginWork([this, wifi]() -> std::function<void()> {
      auto found = wifi->scan();
      return [this, found = std::move(found)]() mutable { networks_ = std::move(found); };
    });
  }
}

void Application::dispatch(const Command& command) {
  switch (command.type) {
    case CommandType::Launch:
      if (command.index >= 0 && command.index < static_cast<int>(games_.size())) {
        launchGame(games_[static_cast<std::size_t>(command.index)]);
      }
      break;
    case CommandType::SetVolume:
      systems_.audio->setVolume(command.value);
      sfx_.setVolume(command.value);
      applyAudioPrefs(config_, command.value, ui_.menuSounds());
      saveConfigFile(config_, nullptr);
      break;
    case CommandType::ToggleMenuSounds:
      sfx_.setEnabled(command.value != 0);
      applyAudioPrefs(config_, ui_.volume(), command.value != 0);
      saveConfigFile(config_, nullptr);
      break;
    case CommandType::Quit:
      running_ = false;
      break;
    case CommandType::Reboot:
      if (!systems_.power->reboot().ok) {
        showToast("FALHOU");
        sfx_.playError();
      }
      break;
    case CommandType::PowerOff:
      if (!systems_.power->powerOff().ok) {
        showToast("FALHOU");
        sfx_.playError();
      }
      break;
    case CommandType::BluetoothScan:
    case CommandType::BluetoothPair:
    case CommandType::BluetoothTrust:
    case CommandType::BluetoothConnect:
    case CommandType::BluetoothDisconnect: {
      auto* bluetooth = systems_.bluetooth.get();
      std::string address;
      if (command.index >= 0 && command.index < static_cast<int>(devices_.size())) {
        address = devices_[static_cast<std::size_t>(command.index)].address;
      }
      const CommandType type = command.type;
      beginWork([this, bluetooth, address, type]() -> std::function<void()> {
        ServiceStatus status{true, ""};
        std::vector<BtDevice> scanned;
        if (type == CommandType::BluetoothScan) scanned = bluetooth->scan();
        else if (type == CommandType::BluetoothPair) status = bluetooth->pair(address);
        else if (type == CommandType::BluetoothTrust) status = bluetooth->trust(address);
        else if (type == CommandType::BluetoothConnect) status = bluetooth->connect(address);
        else status = bluetooth->disconnect(address);
        return [this, status, scanned = std::move(scanned), address, type]() mutable {
          if (type == CommandType::BluetoothScan) {
            devices_ = std::move(scanned);
            btUp_ = false;
            for (const BtDevice& device : devices_) btUp_ = btUp_ || device.connected;
            return;
          }
          if (!status.ok) {
            showToast("FALHOU");
            sfx_.playError();
            return;
          }
          for (BtDevice& device : devices_) {
            if (device.address != address) continue;
            if (type == CommandType::BluetoothPair) device.paired = true;
            if (type == CommandType::BluetoothTrust) device.trusted = true;
            if (type == CommandType::BluetoothConnect) device.connected = true;
            if (type == CommandType::BluetoothDisconnect) device.connected = false;
          }
        };
      });
      break;
    }
    case CommandType::WifiScan:
    case CommandType::WifiConnect:
    case CommandType::WifiDisconnect: {
      auto* wifi = systems_.wifi.get();
      const CommandType type = command.type;
      const std::string ssid = command.text;
      const std::string password = command.extra;
      beginWork([this, wifi, type, ssid, password]() -> std::function<void()> {
        ServiceStatus status{true, ""};
        std::vector<WifiNetwork> scanned;
        if (type == CommandType::WifiScan) scanned = wifi->scan();
        else if (type == CommandType::WifiConnect) status = wifi->connect(ssid, password);
        else status = wifi->disconnect();
        return [this, status, scanned = std::move(scanned), type, ssid]() mutable {
          if (type == CommandType::WifiScan) {
            networks_ = std::move(scanned);
            wifiUp_ = false;
            for (const WifiNetwork& network : networks_) wifiUp_ = wifiUp_ || network.inUse;
            return;
          }
          if (!status.ok) {
            showToast("FALHOU");
            sfx_.playError();
            return;
          }
          if (type == CommandType::WifiDisconnect) {
            for (WifiNetwork& network : networks_) network.inUse = false;
            wifiUp_ = false;
            return;
          }
          for (WifiNetwork& network : networks_) network.inUse = network.ssid == ssid;
          wifiUp_ = true;
        };
      });
      break;
    }
  }
}

std::unique_ptr<IProcess> Application::spawnGame(const GameManifest& game, std::string& error) {
  const bool apple =
#if defined(__APPLE__)
      true;
#else
      false;
#endif
  BrowserSettings browser = resolveBrowser(config_.browser, commandOnPath, apple);
  auto plan = makeLaunchPlan(game, browser, config_.httpPort, &error);
  if (!plan) return nullptr;
  if (config_.fullscreen) plan->process.env["ARCARINI_CHILD_FULLSCREEN"] = "1";
  if (plan->serveFiles) {
    if (!server_.start("127.0.0.1", config_.httpPort, plan->serveRoot) &&
        !server_.start("127.0.0.1", 0, plan->serveRoot)) {
      error = "http";
      return nullptr;
    }
    if (server_.port() != config_.httpPort) {
      plan = makeLaunchPlan(game, browser, server_.port(), &error);
      if (!plan) {
        server_.stop();
        return nullptr;
      }
      if (config_.fullscreen) plan->process.env["ARCARINI_CHILD_FULLSCREEN"] = "1";
    }
  }
  auto process = processes_.spawn(plan->process, &error);
  if (!process) {
    server_.stop();
    return nullptr;
  }
  log::info("jogo " + game.id);
  return std::make_unique<BoundProcess>(std::move(process), [this] { server_.stop(); });
}

void Application::launchGame(const GameManifest& game) {
  const bool apple =
#if defined(__APPLE__)
      true;
#else
      false;
#endif
  BrowserSettings browser = resolveBrowser(config_.browser, commandOnPath, apple);
  std::string error;
  auto plan = makeLaunchPlan(game, browser, config_.httpPort, &error);
  if (!plan) {
    showToast("FALHOU");
    sfx_.playError();
    return;
  }
  if (config_.launchMode == "handoff") {
    const auto script = handoffScript(*plan, exe_, config_.httpPort);
    writeTextFile("/tmp/arcarini-handoff.sh", script);
    std::error_code fsError;
    std::filesystem::create_directories("/var/lib/arcarini", fsError);
    writeTextFile("/var/lib/arcarini/handoff.sh", script);
    exitCode_ = 42;
    running_ = false;
    return;
  }
  suspend_ = plan->process.detach ? Suspend::Holding : Suspend::Hide;
  if (!plan->process.detach && std::strcmp(driverName(), "KMSDRM") == 0) suspend_ = Suspend::Release;
  holdingTitle_ = game.title;
  holdingTag_ = runtimeTag(game.runtime);
  SDL_Delay(60);
  if (suspend_ == Suspend::Release) releaseVideo();
  sfx_.close();
  suspended_ = true;
  if (!launcher_.launch(game)) {
    restoreShell();
    showToast("FALHOU");
    sfx_.playError();
    return;
  }
  if (suspend_ == Suspend::Hide && window_) {
    SDL_Delay(120);
    SDL_HideWindow(window_);
  }
}

void Application::pumpGame(std::int64_t now) {
  const bool holding = suspend_ == Suspend::Holding;
  const InputFrame frame = input_.pump(now, holding);
  if (holding) {
    for (Action action : frame.actions) {
      if (action == Action::Back) launcher_.requestStop();
    }
  }
  if (chord_) {
    chord_->setSelect(frame.select);
    chord_->setStart(frame.start);
    chord_->setGuide(frame.guide);
    if (chord_->update(now)) launcher_.requestStop();
  }
  if (monitor_ && monitor_->poll()) launcher_.requestStop();
  if (config_.devEscapeQuits && frame.escape) launcher_.requestStop();
  if (frame.quit && config_.allowQuit) launcher_.requestStop();
  launcher_.tick();
  if (launcher_.phase() != LaunchController::Phase::Running) {
    restoreShell();
    games_ = scanLibrary(gamesDir_, nullptr);
    return;
  }
  if (holding) {
    render();
    renderer_.present();
  } else {
    SDL_Delay(10);
  }
}

void Application::handleClick(int x, int y) {
  const FrameContext context = makeContext();
  bool acted = false;
  bool command = false;
  if (ui_.screen() == Screen::Home) {
    if (layout::gear().contains(x, y)) {
      acted = ui_.handle(Action::Start, context);
    } else {
      for (int i = 0; i < static_cast<int>(games_.size()); ++i) {
        if (!layout::card(i, ui_.gameIndex()).contains(x, y)) continue;
        if (i == ui_.gameIndex()) acted = ui_.handle(Action::Confirm, context);
        else acted = ui_.selectGame(i);
        break;
      }
    }
  } else if (ui_.screen() == Screen::Settings) {
    if (!layout::panel().contains(x, y)) {
      acted = ui_.handle(Action::Back, context);
    } else {
      for (int i = 0; i < 4; ++i) {
        if (!layout::tabButton(i).contains(x, y)) continue;
        acted = ui_.clickTab(static_cast<SettingsTab>(i));
      }
      const int limit = ui_.tab() == SettingsTab::System ? static_cast<int>(rows().size())
                                                          : static_cast<int>(context.labels.size());
      for (int i = 0; i < limit; ++i) {
        if (!layout::listRow(i).contains(x, y)) continue;
        acted = ui_.clickRow(i, context);
      }
    }
  } else if (ui_.screen() == Screen::Password) {
    for (int row = 0; row < 5; ++row) {
      const int cols = row == 4 ? 2 : 10;
      for (int col = 0; col < cols; ++col) {
        if (!layout::keyCap(row, col).contains(x, y)) continue;
        acted = ui_.clickKey(row, col);
      }
    }
  }
  const auto commands = ui_.takeCommands();
  command = !commands.empty();
  if (command) {
    sfx_.playConfirm();
    for (const Command& entry : commands) dispatch(entry);
  } else if (acted) {
    sfx_.playNavigate();
  }
}

std::filesystem::path Application::findConfig() const {
  if (!cli_.configPath.empty()) return cli_.configPath;
  const std::filesystem::path cwd = std::filesystem::current_path();
  const std::filesystem::path candidates[] = {
      cwd / "config.json",
      exe_.parent_path() / "config.json",
      exe_.parent_path() / "../share/arcarini/config.json",
      std::filesystem::path("/etc/arcarini/config.json"),
  };
  for (const auto& candidate : candidates) {
    std::error_code error;
    if (std::filesystem::is_regular_file(candidate, error)) return std::filesystem::weakly_canonical(candidate);
  }
  return {};
}

std::filesystem::path Application::findGames() const {
  if (!cli_.gamesPath.empty()) return cli_.gamesPath;
  std::filesystem::path configured(config_.gamesDir);
  if (configured.is_absolute()) return configured;
  const std::filesystem::path cwd = std::filesystem::current_path();
  const std::filesystem::path candidates[] = {
      cwd / configured,
      exe_.parent_path() / configured,
      exe_.parent_path() / "../share/arcarini/games",
      exe_.parent_path() / "../../games",
  };
  for (const auto& candidate : candidates) {
    std::error_code error;
    if (std::filesystem::is_directory(candidate, error)) return std::filesystem::weakly_canonical(candidate);
  }
  return cwd / configured;
}

std::filesystem::path Application::findMappings() const {
  const std::filesystem::path cwd = std::filesystem::current_path();
  const std::filesystem::path candidates[] = {
      cwd / "gamecontrollerdb.txt",
      exe_.parent_path() / "gamecontrollerdb.txt",
      exe_.parent_path() / "../share/arcarini/gamecontrollerdb.txt",
      std::filesystem::path("/etc/arcarini/gamecontrollerdb.txt"),
  };
  for (const auto& candidate : candidates) {
    std::error_code error;
    if (std::filesystem::is_regular_file(candidate, error)) return candidate;
  }
  return {};
}

}  // namespace arcarini
