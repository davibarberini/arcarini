#include "launcher/Process.hpp"

#include "core/Utf8.hpp"

#include <cerrno>
#include <cstring>
#include <functional>
#include <utility>
#include <vector>

#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

extern char** environ;

namespace arcarini {
namespace {

class PosixProcess final : public IProcess {
 public:
  PosixProcess(pid_t pid, bool detach) : pid_(pid), alive_(true), detach_(detach) {}

  bool running() const override {
    if (pid_ > 0 && !reaped_) {
      int status = 0;
      const pid_t result = waitpid(pid_, &status, WNOHANG);
      if (result == pid_ || (result < 0 && errno != EINTR)) {
        reaped_ = true;
        if (result == pid_) {
          if (WIFEXITED(status)) code_ = WEXITSTATUS(status);
          else code_ = -1;
        }
        if (!detach_) alive_ = false;
      }
    }
    return alive_;
  }

  int exitCode() const override { return code_; }

  void terminate() override {
    if (pid_ > 0 && !reaped_) {
      kill(-pid_, SIGTERM);
      kill(pid_, SIGTERM);
      for (int i = 0; i < 40; ++i) {
        running();
        if (reaped_) break;
        usleep(10000);
      }
      if (running()) {
        kill(-pid_, SIGKILL);
        kill(pid_, SIGKILL);
        int status = 0;
        waitpid(pid_, &status, 0);
        reaped_ = true;
      }
    }
    alive_ = false;
  }

 private:
  pid_t pid_ = -1;
  mutable bool reaped_ = false;
  mutable bool alive_ = false;
  mutable int code_ = -1;
  bool detach_ = false;
};

}  // namespace

std::unique_ptr<IProcess> PosixProcessService::spawn(const SpawnRequest& request, std::string* error) {
  if (request.file.empty()) {
    if (error) *error = "comando vazio";
    return nullptr;
  }
  std::string script;
  if (!request.cwd.empty()) script += "cd " + shellQuote(request.cwd.string()) + " && ";
  script += "exec " + shellQuote(request.file);
  for (const auto& arg : request.args) script += " " + shellQuote(arg);

  std::string shell = "/bin/sh";
  std::string flag = "-c";
  std::vector<char*> argv;
  argv.push_back(shell.data());
  argv.push_back(flag.data());
  argv.push_back(script.data());
  argv.push_back(nullptr);

  std::vector<std::string> envStorage;
  std::vector<char*> envp;
  for (char** entry = environ; entry && *entry; ++entry) {
    const std::string row(*entry);
    const auto eq = row.find('=');
    const std::string key = eq == std::string::npos ? row : row.substr(0, eq);
    if (request.env.count(key)) continue;
    envStorage.push_back(row);
  }
  for (const auto& entry : request.env) {
    if (!isEnvName(entry.first)) continue;
    envStorage.push_back(entry.first + "=" + entry.second);
  }
  envp.reserve(envStorage.size() + 1);
  for (auto& row : envStorage) envp.push_back(row.data());
  envp.push_back(nullptr);

  posix_spawnattr_t attr;
  posix_spawnattr_init(&attr);
  posix_spawnattr_setflags(&attr, POSIX_SPAWN_SETPGROUP);
  posix_spawnattr_setpgroup(&attr, 0);
  pid_t pid = -1;
  const int rc = posix_spawn(&pid, "/bin/sh", nullptr, &attr, argv.data(), envp.data());
  posix_spawnattr_destroy(&attr);
  if (rc != 0) {
    if (error) *error = std::strerror(rc);
    return nullptr;
  }
  return std::make_unique<PosixProcess>(pid, request.detach);
}

BoundProcess::BoundProcess(std::unique_ptr<IProcess> inner, std::function<void()> onStop)
    : inner_(std::move(inner)), onStop_(std::move(onStop)) {}

BoundProcess::~BoundProcess() { stopOnce(); }

bool BoundProcess::running() const { return inner_ && inner_->running(); }

int BoundProcess::exitCode() const { return inner_ ? inner_->exitCode() : -1; }

void BoundProcess::terminate() {
  if (inner_) inner_->terminate();
  stopOnce();
}

void BoundProcess::stopOnce() {
  if (stopped_) return;
  stopped_ = true;
  if (onStop_) onStop_();
}

}  // namespace arcarini
