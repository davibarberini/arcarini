#pragma once

#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace arcarini {

enum class Runtime { Web, Native, Command };

struct GameManifest {
  std::string id;
  std::string title;
  Runtime runtime = Runtime::Web;
  std::string entry;
  std::vector<std::string> args;
  std::string workingDir;
  std::map<std::string, std::string> env;
  std::filesystem::path root;

  std::filesystem::path coverPath() const;
};

const char* runtimeTag(Runtime runtime);
const char* runtimeName(Runtime runtime);

std::optional<GameManifest> parseManifest(std::string_view json, const std::filesystem::path& root,
                                          std::string* error);

std::vector<GameManifest> scanLibrary(const std::filesystem::path& gamesDir, std::vector<std::string>* warnings);

}  // namespace arcarini
