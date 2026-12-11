#include "library/Manifest.hpp"

#include "core/File.hpp"
#include "core/Json.hpp"
#include "core/Utf8.hpp"

#include <algorithm>

namespace arcarini {
namespace {

bool fillStringList(const Json* node, std::vector<std::string>& out) {
  if (!node) return true;
  if (node->type != Json::Type::Array) return false;
  for (const Json& item : node->arr) {
    if (item.type != Json::Type::String) return false;
    out.push_back(item.str);
  }
  return true;
}

}  // namespace

std::filesystem::path GameManifest::coverPath() const {
  const auto path = root / "cover.png";
  std::error_code error;
  if (std::filesystem::is_regular_file(path, error)) return path;
  return {};
}

const char* runtimeTag(Runtime runtime) {
  switch (runtime) {
    case Runtime::Web:
      return "WEB";
    case Runtime::Native:
      return "NATIVE";
    case Runtime::Command:
      return "CMD";
  }
  return "CMD";
}

const char* runtimeName(Runtime runtime) {
  switch (runtime) {
    case Runtime::Web:
      return "web";
    case Runtime::Native:
      return "native";
    case Runtime::Command:
      return "command";
  }
  return "command";
}

std::optional<GameManifest> parseManifest(std::string_view json, const std::filesystem::path& root,
                                          std::string* error) {
  auto parsed = Json::parse(json, error);
  if (!parsed || parsed->type != Json::Type::Object) {
    if (error && error->empty()) *error = "manifesto invalido";
    return std::nullopt;
  }
  GameManifest game;
  game.root = root;
  game.id = parsed->stringOr("id", "");
  game.title = parsed->stringOr("title", "");
  game.entry = parsed->stringOr("entry", "");
  game.workingDir = parsed->stringOr("workingDir", "");
  const std::string runtime = parsed->stringOr("runtime", "");
  if (runtime == "web") game.runtime = Runtime::Web;
  else if (runtime == "native") game.runtime = Runtime::Native;
  else if (runtime == "command") game.runtime = Runtime::Command;
  else {
    if (error) *error = "runtime invalido";
    return std::nullopt;
  }
  if (game.id.empty() || game.id.find('/') != std::string::npos || game.id.find('\\') != std::string::npos) {
    if (error) *error = "id invalido";
    return std::nullopt;
  }
  if (game.title.empty() || game.entry.empty()) {
    if (error) *error = "titulo ou entry ausente";
    return std::nullopt;
  }
  if (!fillStringList(parsed->find("args"), game.args)) {
    if (error) *error = "args invalidos";
    return std::nullopt;
  }
  if (const Json* env = parsed->find("env")) {
    if (env->type != Json::Type::Object) {
      if (error) *error = "env invalido";
      return std::nullopt;
    }
    for (const auto& entry : env->obj) {
      if (entry.second.type != Json::Type::String || !isEnvName(entry.first)) {
        if (error) *error = "env invalido";
        return std::nullopt;
      }
      game.env[entry.first] = entry.second.str;
    }
  }
  return game;
}

std::vector<GameManifest> scanLibrary(const std::filesystem::path& gamesDir, std::vector<std::string>* warnings) {
  std::vector<GameManifest> games;
  std::error_code error;
  if (!std::filesystem::is_directory(gamesDir, error)) {
    if (warnings) warnings->push_back("pasta de jogos ausente");
    return games;
  }
  for (std::filesystem::directory_iterator it(gamesDir, error), end; !error && it != end; it.increment(error)) {
    std::error_code itemError;
    if (!it->is_directory(itemError)) continue;
    const auto manifestPath = it->path() / "game.json";
    if (!std::filesystem::is_regular_file(manifestPath, itemError)) continue;
    const auto text = readTextFile(manifestPath);
    if (!text) {
      if (warnings) warnings->push_back(it->path().filename().string() + ": nao abriu");
      continue;
    }
    std::string parseError;
    auto game = parseManifest(*text, it->path(), &parseError);
    if (!game) {
      if (warnings) warnings->push_back(it->path().filename().string() + ": " + parseError);
      continue;
    }
    games.push_back(std::move(*game));
  }
  std::sort(games.begin(), games.end(), [](const GameManifest& a, const GameManifest& b) {
    return toUpperAscii(a.title) < toUpperAscii(b.title);
  });
  return games;
}

}  // namespace arcarini
