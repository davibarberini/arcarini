#pragma once

#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace arcarini {

struct SpawnRequest {
  std::string file;
  std::vector<std::string> args;
  std::filesystem::path cwd;
  std::map<std::string, std::string> env;
  bool detach = false;
};

class IProcess {
 public:
  virtual ~IProcess() = default;
  virtual bool running() const = 0;
  virtual int exitCode() const = 0;
  virtual void terminate() = 0;
};

class ProcessService {
 public:
  virtual ~ProcessService() = default;
  virtual std::unique_ptr<IProcess> spawn(const SpawnRequest& request, std::string* error) = 0;
};

class PosixProcessService final : public ProcessService {
 public:
  std::unique_ptr<IProcess> spawn(const SpawnRequest& request, std::string* error) override;
};

class BoundProcess final : public IProcess {
 public:
  BoundProcess(std::unique_ptr<IProcess> inner, std::function<void()> onStop);
  ~BoundProcess() override;
  bool running() const override;
  int exitCode() const override;
  void terminate() override;

 private:
  void stopOnce();
  std::unique_ptr<IProcess> inner_;
  std::function<void()> onStop_;
  bool stopped_ = false;
};

}  // namespace arcarini
