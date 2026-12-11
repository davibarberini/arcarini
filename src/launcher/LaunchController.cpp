#include "launcher/LaunchController.hpp"

namespace arcarini {

void LaunchController::setStarter(Starter starter) { starter_ = std::move(starter); }

bool LaunchController::launch(const GameManifest& game) {
  if (phase_ == Phase::Running) return false;
  error_.clear();
  gameId_ = game.id;
  if (!starter_) {
    phase_ = Phase::Failed;
    error_ = "sem launcher";
    return false;
  }
  process_ = starter_(game, error_);
  if (!process_) {
    phase_ = Phase::Failed;
    if (error_.empty()) error_ = "falhou";
    return false;
  }
  phase_ = Phase::Running;
  return true;
}

void LaunchController::tick() {
  if (phase_ != Phase::Running) return;
  if (process_ && process_->running()) return;
  process_.reset();
  phase_ = Phase::Idle;
}

void LaunchController::requestStop() {
  if (phase_ != Phase::Running) return;
  if (process_) process_->terminate();
  process_.reset();
  phase_ = Phase::Idle;
}

}  // namespace arcarini
