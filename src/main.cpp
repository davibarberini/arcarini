#include "app/Application.hpp"
#include "app/Cli.hpp"
#include "launcher/EvdevMonitor.hpp"
#include "launcher/HttpServer.hpp"

#include <SDL.h>

#include <cstdlib>
#include <iostream>
#include <string>

#include <pthread.h>
#include <signal.h>
#include <unistd.h>

namespace arcarini {

int serveMain(const Cli& cli) {
  sigset_t set;
  sigemptyset(&set);
  sigaddset(&set, SIGINT);
  sigaddset(&set, SIGTERM);
  pthread_sigmask(SIG_BLOCK, &set, nullptr);
  HttpServer server;
  if (!server.start("127.0.0.1", cli.servePort, cli.serveRoot)) {
    std::cerr << "arcarini: erro: servidor http\n";
    return 1;
  }
  int sig = 0;
  sigwait(&set, &sig);
  server.stop();
  return 0;
}

int watchMain(const Cli& cli) {
  EvdevMonitor monitor(1500);
  const pid_t pid = static_cast<pid_t>(cli.watchPid);
  while (kill(pid, 0) == 0) {
    if (monitor.poll()) {
      kill(-pid, SIGTERM);
      usleep(400000);
      if (kill(pid, 0) == 0) kill(-pid, SIGKILL);
      return 0;
    }
    usleep(20000);
  }
  return 0;
}

void printHelp() {
  std::cout << "Arcarini\n"
            << "  arcarini [--mock-system] [--fullscreen] [--windowed] [--verbose]\n"
            << "           [--config arquivo] [--games pasta]\n"
            << "           [--screenshot arquivo.bmp] [--screen home|settings|wifi|volume|system]\n"
            << "  arcarini --serve pasta [porta]\n"
            << "  arcarini --watch-quit pid\n";
}

Cli parseCli(int argc, char** argv) {
  Cli cli;
  if (argc > 0 && argv[0]) cli.argv0 = argv[0];
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    auto next = [&]() -> std::string {
      if (i + 1 >= argc) return {};
      return argv[++i];
    };
    if (arg == "--mock-system") cli.mock = true;
    else if (arg == "--fullscreen") cli.fullscreen = true;
    else if (arg == "--windowed") cli.windowed = true;
    else if (arg == "--verbose") cli.verbose = true;
    else if (arg == "--help" || arg == "-h") cli.help = true;
    else if (arg == "--config") cli.configPath = next();
    else if (arg == "--games") cli.gamesPath = next();
    else if (arg == "--screenshot") cli.screenshot = next();
    else if (arg == "--screen") cli.screen = next();
    else if (arg == "--watch-quit") cli.watchPid = std::atoi(next().c_str());
    else if (arg == "--serve") {
      cli.serve = true;
      if (i + 1 < argc && argv[i + 1][0] != '-') cli.serveRoot = argv[++i];
      if (i + 1 < argc && argv[i + 1][0] != '-') cli.servePort = std::atoi(argv[++i]);
    }
  }
  return cli;
}

}  // namespace arcarini

int main(int argc, char** argv) {
  SDL_SetMainReady();
  const arcarini::Cli cli = arcarini::parseCli(argc, argv);
  if (cli.help) {
    arcarini::printHelp();
    return 0;
  }
  if (cli.serve) return arcarini::serveMain(cli);
  if (cli.watchPid > 0) return arcarini::watchMain(cli);
  arcarini::Application app;
  return app.run(cli);
}
