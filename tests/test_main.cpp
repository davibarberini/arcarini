#include "core/Config.hpp"
#include "core/File.hpp"
#include "core/Json.hpp"
#include "core/Utf8.hpp"
#include "launcher/HttpServer.hpp"
#include "launcher/LaunchController.hpp"
#include "launcher/LaunchPlan.hpp"
#include "launcher/QuitChord.hpp"
#include "library/Manifest.hpp"
#include "system/MockServices.hpp"
#include "system/Parsers.hpp"
#include "ui/UiState.hpp"
#include "VirtualGamepad.hpp"

#include <catch2/catch_test_macros.hpp>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <filesystem>
#include <fstream>

namespace {

class FakeProcess final : public arcarini::IProcess {
 public:
  bool alive = true;
  bool* killedFlag = nullptr;
  bool running() const override { return alive; }
  int exitCode() const override { return 0; }
  void terminate() override {
    alive = false;
    if (killedFlag) *killedFlag = true;
  }
};

arcarini::GameManifest sampleGame() {
  arcarini::GameManifest game;
  game.id = "demo";
  game.title = "Demo";
  game.runtime = arcarini::Runtime::Command;
  game.entry = "sh";
  game.root = "/tmp";
  return game;
}

std::filesystem::path scratch() {
  const auto path = std::filesystem::temp_directory_path() / "arcarini-tests";
  std::filesystem::remove_all(path);
  std::filesystem::create_directories(path);
  return path;
}

}  // namespace

TEST_CASE("json parseia objeto e preserva chaves") {
  std::string error;
  auto json = arcarini::Json::parse(R"({"title":"Arcarini","volume":70,"menuSounds":true})", &error);
  REQUIRE(json);
  REQUIRE(json->stringOr("title", "") == "Arcarini");
  REQUIRE(json->intOr("volume", 0) == 70);
  REQUIRE(json->boolOr("menuSounds", false));
  json->set("volume", arcarini::Json::numberValue(40));
  const std::string dumped = json->dump();
  auto again = arcarini::Json::parse(dumped, &error);
  REQUIRE(again);
  REQUIRE(again->intOr("volume", 0) == 40);
  REQUIRE(again->stringOr("title", "") == "Arcarini");
}

TEST_CASE("json rejeita lixo e aceita escapes") {
  std::string error;
  REQUIRE_FALSE(arcarini::Json::parse("{", &error));
  REQUIRE_FALSE(error.empty());
  auto json = arcarini::Json::parse(R"({"nome":"op\u00e7\u00e3o"})");
  REQUIRE(json);
  REQUIRE(json->stringOr("nome", "") == "opção");
}

TEST_CASE("config grava volume sem perder o navegador") {
  const auto dir = scratch();
  const auto path = dir / "config.json";
  arcarini::writeTextFile(path, arcarini::defaultConfig().document.dump());
  arcarini::AppConfig config;
  REQUIRE(arcarini::loadConfigFile(path, config, nullptr));
  REQUIRE(config.volume == 70);
  arcarini::applyAudioPrefs(config, 35, false);
  REQUIRE(arcarini::saveConfigFile(config, nullptr));
  arcarini::AppConfig loaded;
  REQUIRE(arcarini::loadConfigFile(path, loaded, nullptr));
  REQUIRE(loaded.volume == 35);
  REQUIRE_FALSE(loaded.menuSounds);
  REQUIRE(loaded.document.find("browser"));
}

TEST_CASE("resolveBrowser escolhe cog, chromium ou open") {
  arcarini::BrowserSettings settings;
  unsetenv("WAYLAND_DISPLAY");
  auto cog = arcarini::resolveBrowser(settings, [](const std::string& name) { return name == "cog"; }, false);
  REQUIRE(cog.command == "cog");
  REQUIRE(cog.env["COG_PLATFORM_NAME"] == "drm");
  REQUIRE(cog.args.at(0) == "-P");
  auto chrome = arcarini::resolveBrowser(settings, [](const std::string& name) { return name == "chromium"; }, false);
  REQUIRE(chrome.command == "chromium");
  REQUIRE(chrome.args.size() > 2);
  auto mac = arcarini::resolveBrowser(settings, [](const std::string& name) { return name == "open"; }, true);
  REQUIRE(mac.command == "open");
  REQUIRE(mac.detach);
}

TEST_CASE("manifesto e biblioteca") {
  const auto dir = scratch();
  const auto root = dir / "pulse";
  std::filesystem::create_directories(root);
  const char* json = R"({
    "id": "pulse",
    "title": "Pulse",
    "runtime": "native",
    "entry": "pulse",
    "args": ["--fullscreen"],
    "env": {"ARCARINI_CHILD_FULLSCREEN": "1"}
  })";
  auto game = arcarini::parseManifest(json, root, nullptr);
  REQUIRE(game);
  REQUIRE(game->runtime == arcarini::Runtime::Native);
  REQUIRE(game->args.at(0) == "--fullscreen");
  REQUIRE(arcarini::runtimeTag(game->runtime) == std::string("NATIVE"));
  REQUIRE_FALSE(arcarini::parseManifest(R"({"id":"x","title":"X","runtime":"lua","entry":"."})", root, nullptr));
  std::ofstream(root / "game.json") << json;
  std::filesystem::create_directories(dir / "outro");
  const auto games = arcarini::scanLibrary(dir, nullptr);
  REQUIRE(games.size() == 1);
  REQUIRE(games[0].id == "pulse");
}

TEST_CASE("biblioteca de exemplo") {
  const auto games = arcarini::scanLibrary(std::filesystem::path(ARCARINI_SOURCE_DIR) / "games", nullptr);
  REQUIRE(games.size() >= 4);
  int web = 0;
  int native = 0;
  for (const auto& game : games) {
    if (game.runtime == arcarini::Runtime::Web) ++web;
    if (game.runtime == arcarini::Runtime::Native) ++native;
    REQUIRE_FALSE(game.title.empty());
    REQUIRE_FALSE(game.entry.empty());
  }
  REQUIRE(web >= 3);
  REQUIRE(native >= 1);
}

TEST_CASE("plano de lancamento web, nativo e comando") {
  const auto root = scratch() / "web";
  std::filesystem::create_directories(root);
  arcarini::GameManifest game;
  game.id = "web";
  game.title = "Web";
  game.runtime = arcarini::Runtime::Web;
  game.entry = ".";
  game.root = root;
  arcarini::BrowserSettings browser;
  browser.command = "cog";
  browser.args = {"{url}"};
  auto plan = arcarini::makeLaunchPlan(game, browser, 8765, nullptr);
  REQUIRE(plan);
  REQUIRE(plan->serveFiles);
  REQUIRE(plan->openUrl == "http://127.0.0.1:8765/");
  REQUIRE(plan->process.args.at(0) == plan->openUrl);
  const auto script = arcarini::handoffScript(*plan, "/usr/local/bin/arcarini", 8765);
  REQUIRE(script.find("--serve") != std::string::npos);
  REQUIRE(script.find("cog") != std::string::npos);

  game.runtime = arcarini::Runtime::Native;
  game.entry = "ausente";
  REQUIRE_FALSE(arcarini::makeLaunchPlan(game, browser, 1, nullptr));

  game.runtime = arcarini::Runtime::Command;
  game.entry = "sh";
  game.args = {"-c", "true"};
  plan = arcarini::makeLaunchPlan(game, browser, 1, nullptr);
  REQUIRE(plan);
  REQUIRE(plan->process.file == "sh");
  REQUIRE_FALSE(plan->serveFiles);
}

TEST_CASE("maquina de estados do launcher") {
  arcarini::LaunchController controller;
  FakeProcess* process = nullptr;
  bool killed = false;
  int starts = 0;
  controller.setStarter([&](const arcarini::GameManifest&, std::string&) -> std::unique_ptr<arcarini::IProcess> {
    ++starts;
    auto owned = std::make_unique<FakeProcess>();
    owned->killedFlag = &killed;
    process = owned.get();
    return owned;
  });
  REQUIRE(controller.launch(sampleGame()));
  REQUIRE(controller.phase() == arcarini::LaunchController::Phase::Running);
  controller.tick();
  REQUIRE(controller.phase() == arcarini::LaunchController::Phase::Running);
  process->alive = false;
  controller.tick();
  REQUIRE(controller.phase() == arcarini::LaunchController::Phase::Idle);

  killed = false;
  REQUIRE(controller.launch(sampleGame()));
  controller.requestStop();
  REQUIRE(killed);
  REQUIRE(controller.phase() == arcarini::LaunchController::Phase::Idle);
  REQUIRE(starts == 2);

  controller.setStarter([](const arcarini::GameManifest&, std::string& error) {
    error = "falhou";
    return std::unique_ptr<arcarini::IProcess>();
  });
  REQUIRE_FALSE(controller.launch(sampleGame()));
  REQUIRE(controller.phase() == arcarini::LaunchController::Phase::Failed);
  REQUIRE(controller.error() == "falhou");
}

TEST_CASE("atalho select+start e guide") {
  arcarini::QuitChord chord(1500);
  chord.setSelect(true);
  chord.setStart(true);
  REQUIRE_FALSE(chord.update(0));
  REQUIRE_FALSE(chord.update(1499));
  REQUIRE(chord.update(1500));
  REQUIRE_FALSE(chord.update(1800));
  chord.setStart(false);
  chord.setSelect(false);
  REQUIRE_FALSE(chord.update(2000));
  chord.setSelect(true);
  chord.setStart(true);
  REQUIRE_FALSE(chord.update(2000));
  REQUIRE(chord.update(3500));

  arcarini::QuitChord guide(1500);
  guide.setGuide(true);
  REQUIRE_FALSE(guide.update(0));
  REQUIRE(guide.update(1500));
  arcarini::QuitChord alone(1500);
  alone.setSelect(true);
  REQUIRE_FALSE(alone.update(5000));
}

TEST_CASE("navegacao da home e das configuracoes") {
  arcarini::UiState ui;
  arcarini::FrameContext home;
  home.gameCount = 3;
  REQUIRE(ui.handle(arcarini::Action::Right, home));
  REQUIRE(ui.gameIndex() == 1);
  REQUIRE_FALSE(ui.handle(arcarini::Action::Left, home) == false);
  REQUIRE(ui.gameIndex() == 0);
  REQUIRE(ui.handle(arcarini::Action::Right, home));
  REQUIRE(ui.handle(arcarini::Action::Right, home));
  REQUIRE_FALSE(ui.handle(arcarini::Action::Right, home));
  REQUIRE(ui.handle(arcarini::Action::Confirm, home));
  auto commands = ui.takeCommands();
  REQUIRE(commands.size() == 1);
  REQUIRE(commands[0].type == arcarini::CommandType::Launch);
  REQUIRE(commands[0].index == 2);

  REQUIRE(ui.handle(arcarini::Action::Start, home));
  REQUIRE(ui.screen() == arcarini::Screen::Settings);
  arcarini::FrameContext settings;
  settings.listCount = 2;
  settings.items = {arcarini::ListItemInfo{false, false, false, false, false},
                    arcarini::ListItemInfo{true, false, true, false, false}};
  settings.labels = {"DualShock 4", "8BitDo Pro 2"};
  REQUIRE(ui.handle(arcarini::Action::Confirm, settings));
  commands = ui.takeCommands();
  REQUIRE(commands[0].type == arcarini::CommandType::BluetoothPair);
  REQUIRE(ui.handle(arcarini::Action::Down, settings));
  REQUIRE(ui.handle(arcarini::Action::Confirm, settings));
  commands = ui.takeCommands();
  REQUIRE(commands[0].type == arcarini::CommandType::BluetoothConnect);
  REQUIRE(ui.handle(arcarini::Action::Trust, settings));
  commands = ui.takeCommands();
  REQUIRE(commands[0].type == arcarini::CommandType::BluetoothTrust);

  REQUIRE(ui.handle(arcarini::Action::TabNext, settings));
  REQUIRE(ui.tab() == arcarini::SettingsTab::Wifi);
  arcarini::FrameContext wifi;
  wifi.listCount = 1;
  wifi.items = {arcarini::ListItemInfo{false, false, false, true, false}};
  wifi.labels = {"Casa"};
  REQUIRE(ui.handle(arcarini::Action::Confirm, wifi));
  REQUIRE(ui.screen() == arcarini::Screen::Password);
  REQUIRE(ui.pendingSsid() == "Casa");
  REQUIRE(ui.handle(arcarini::Action::Confirm, wifi));
  REQUIRE(ui.password() == "A");
  ui.clickKey(4, 1);
  commands = ui.takeCommands();
  REQUIRE(commands[0].type == arcarini::CommandType::WifiConnect);
  REQUIRE(commands[0].text == "Casa");
  REQUIRE(commands[0].extra == "A");
  REQUIRE(ui.screen() == arcarini::Screen::Settings);

  REQUIRE(ui.handle(arcarini::Action::TabNext, settings));
  REQUIRE(ui.tab() == arcarini::SettingsTab::Volume);
  REQUIRE(ui.handle(arcarini::Action::Right, settings));
  commands = ui.takeCommands();
  REQUIRE(commands[0].type == arcarini::CommandType::SetVolume);
  REQUIRE(commands[0].value == 75);
  REQUIRE(ui.handle(arcarini::Action::Confirm, settings));
  commands = ui.takeCommands();
  REQUIRE(commands[0].type == arcarini::CommandType::ToggleMenuSounds);
  REQUIRE_FALSE(ui.menuSounds());

  REQUIRE(ui.handle(arcarini::Action::TabNext, settings));
  arcarini::FrameContext system;
  system.listCount = 3;
  system.allowQuit = true;
  REQUIRE(ui.handle(arcarini::Action::Confirm, system));
  REQUIRE(ui.powerArmed());
  REQUIRE(ui.takeCommands().empty());
  REQUIRE(ui.handle(arcarini::Action::Confirm, system));
  commands = ui.takeCommands();
  REQUIRE(commands[0].type == arcarini::CommandType::Reboot);
  REQUIRE(ui.handle(arcarini::Action::Back, system));
  REQUIRE(ui.screen() == arcarini::Screen::Home);

  settings.busy = true;
  ui.handle(arcarini::Action::Start, home);
  REQUIRE_FALSE(ui.handle(arcarini::Action::Scan, settings));
}

TEST_CASE("bluetooth e wifi simulados") {
  arcarini::MockBluetoothService bluetooth;
  REQUIRE(bluetooth.anyConnected());
  REQUIRE(bluetooth.paired().size() == 2);
  REQUIRE_FALSE(bluetooth.connect("A4:C1:38:44:55:66").ok);
  REQUIRE(bluetooth.pair("A4:C1:38:44:55:66").ok);
  REQUIRE(bluetooth.trust("A4:C1:38:44:55:66").ok);
  REQUIRE(bluetooth.connect("A4:C1:38:44:55:66").ok);
  REQUIRE(bluetooth.disconnect("E4:17:D8:11:22:33").ok);
  REQUIRE(bluetooth.scan().size() == 3);

  arcarini::MockWifiService wifi;
  REQUIRE(wifi.connected());
  REQUIRE_FALSE(wifi.connect("Casa", "").ok);
  REQUIRE(wifi.connect("Casa", "segredo").ok);
  REQUIRE_FALSE(wifi.networks[0].inUse);
  REQUIRE(wifi.networks[1].inUse);
  REQUIRE(wifi.connect("Vizinho", "").ok);
  REQUIRE(wifi.disconnect().ok);
  REQUIRE_FALSE(wifi.connected());

  arcarini::MockAudioService audio;
  REQUIRE(audio.setVolume(125).ok);
  REQUIRE(audio.volume() == 100);
  arcarini::MockPowerService power;
  REQUIRE(power.reboot().ok);
  REQUIRE(power.lastRequest() == arcarini::PowerRequest::Reboot);
  REQUIRE(power.powerOff().ok);
  REQUIRE(power.lastRequest() == arcarini::PowerRequest::PowerOff);
}

TEST_CASE("parsers de bluetooth, wifi e volume") {
  const char* devices = "Device E4:17:D8:11:22:33 8BitDo Pro 2\nDevice AA:BB:CC:DD:EE:FF DualShock 4\n";
  const auto parsed = arcarini::parseBluetoothctlDevices(devices);
  REQUIRE(parsed.size() == 2);
  REQUIRE(parsed[0].second == "8BitDo Pro 2");
  arcarini::BtDevice info;
  arcarini::parseBluetoothctlInfo("\tName: 8BitDo Pro 2\n\tPaired: yes\n\tTrusted: yes\n\tConnected: no\n", info);
  REQUIRE(info.paired);
  REQUIRE(info.trusted);
  REQUIRE_FALSE(info.connected);
  const char* wifi =
      "*:Arcarini:92:WPA2\n"
      ":Lab\\:2:18:WPA2\n"
      ":Vizinho:40:\n";
  const auto networks = arcarini::parseNmcliWifi(wifi);
  REQUIRE(networks.size() == 3);
  REQUIRE(networks[0].inUse);
  REQUIRE(networks[1].ssid == "Lab:2");
  REQUIRE(networks[2].security.empty());
  REQUIRE(arcarini::parseNmcliWifiConnected("wifi:connected\nethernet:disconnected\n"));
  REQUIRE_FALSE(arcarini::parseNmcliWifiConnected("wifi:disconnected\n"));
  REQUIRE(arcarini::parseWpctlVolume("Volume: 0.70\n") == 70);
  REQUIRE(arcarini::parseAmixerVolume("Front Left: Playback 32768 [45%] [-12.00dB] [on]") == 45);
}

TEST_CASE("caminho http nao escapa da raiz") {
  const auto root = scratch() / "site";
  std::filesystem::create_directories(root);
  std::ofstream(root / "index.html") << "<p>ok</p>";
  std::ofstream(root / "cover.png") << "png";
  REQUIRE(arcarini::resolveStaticPath(root, "/"));
  REQUIRE(arcarini::resolveStaticPath(root, "/cover.png"));
  REQUIRE_FALSE(arcarini::resolveStaticPath(root, "/../../etc/passwd"));
  REQUIRE_FALSE(arcarini::resolveStaticPath(root, "/%2e%2e/%2e%2e/etc/passwd"));
  REQUIRE(arcarini::mimeForPath("a.html").find("text/html") != std::string::npos);
  REQUIRE(arcarini::shellQuote("a'b") == "'a'\\''b'");
  REQUIRE(arcarini::isBluetoothAddress("E4:17:D8:11:22:33"));
  REQUIRE_FALSE(arcarini::isBluetoothAddress("nao"));
}

TEST_CASE("servidor http local") {
  const auto root = scratch() / "http";
  std::filesystem::create_directories(root);
  std::ofstream(root / "index.html") << "ARCARINI";
  arcarini::HttpServer server;
  REQUIRE(server.start("127.0.0.1", 0, root));
  const int port = server.port();
  const int fd = socket(AF_INET, SOCK_STREAM, 0);
  REQUIRE(fd >= 0);
  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_port = htons(static_cast<uint16_t>(port));
  inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);
  REQUIRE(connect(fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == 0);
  const char* request = "GET / HTTP/1.0\r\nHost: 127.0.0.1\r\n\r\n";
  REQUIRE(send(fd, request, std::strlen(request), 0) > 0);
  std::string response;
  char buffer[256];
  while (true) {
    const ssize_t n = recv(fd, buffer, sizeof(buffer), 0);
    if (n <= 0) break;
    response.append(buffer, buffer + n);
  }
  close(fd);
  REQUIRE(response.find("200") != std::string::npos);
  REQUIRE(response.find("ARCARINI") != std::string::npos);
  server.stop();
}

TEST_CASE("pacote de controle virtual") {
  arcarini::PadSnapshot snapshot;
  REQUIRE(arcarini::parsePadPacket(
      R"({"type":"pad","buttons":{"south":true,"start":false},"axes":{"lx":-1,"ly":0.5,"lt":1}})", snapshot, nullptr));
  REQUIRE(snapshot.buttons[static_cast<int>(arcarini::VButton::South)]);
  REQUIRE_FALSE(snapshot.buttons[static_cast<int>(arcarini::VButton::Start)]);
  arcarini::MemoryVirtualGamepad pad;
  REQUIRE(pad.open("teste"));
  arcarini::applyPad(pad, snapshot);
  REQUIRE(pad.button(arcarini::VButton::South));
  REQUIRE(pad.axis(arcarini::VAxis::LeftX) == -32767);
  REQUIRE(pad.axis(arcarini::VAxis::LeftTrigger) == 255);
  REQUIRE(pad.flushes() == 1);
}
