#pragma once

#include <string>

namespace arcarini {

struct Cli {
  bool mock = false;
  bool fullscreen = false;
  bool windowed = false;
  bool verbose = false;
  bool help = false;
  std::string configPath;
  std::string gamesPath;
  std::string screenshot;
  std::string screen = "home";
  std::string argv0 = "arcarini";
  int watchPid = 0;
  bool serve = false;
  std::string serveRoot = ".";
  int servePort = 8765;
};

Cli parseCli(int argc, char** argv);

}  // namespace arcarini
