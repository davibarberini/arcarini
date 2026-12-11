#pragma once

#include "library/Manifest.hpp"
#include "launcher/Process.hpp"

#include <functional>
#include <string>

namespace arcarini {

class LaunchController {
 public:
  enum class Phase { Idle, Running, Failed };

  using Starter = std::function<std::unique_ptr<IProcess>(const GameManifest& game, std::string& error)>;

  void setStarter(Starter starter);
  bool launch(const GameManifest& game);
  void tick();
  void requestStop();

  Phase phase() const { return phase_; }
  const std::string& error() const { return error_; }
  const std::string& gameId() const { return gameId_; }

 private:
  Starter starter_;
  std::unique_ptr<IProcess> process_;
  Phase phase_ = Phase::Idle;
  std::string error_;
  std::string gameId_;
};

}  // namespace arcarini
