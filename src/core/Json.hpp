#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace arcarini {

class Json {
 public:
  enum class Type { Null, Bool, Number, String, Array, Object };

  Type type = Type::Null;
  bool b = false;
  double number = 0;
  std::string str;
  std::vector<Json> arr;
  std::vector<std::pair<std::string, Json>> obj;

  static Json null();
  static Json boolean(bool value);
  static Json numberValue(double value);
  static Json string(std::string value);
  static Json array();
  static Json object();

  static std::optional<Json> parse(std::string_view text, std::string* error = nullptr);

  const Json* find(std::string_view key) const;
  Json* find(std::string_view key);
  void set(std::string key, Json value);

  std::optional<std::string> asString() const;
  std::optional<bool> asBool() const;
  std::optional<double> asNumber() const;

  std::string stringOr(std::string_view key, std::string fallback) const;
  int intOr(std::string_view key, int fallback) const;
  bool boolOr(std::string_view key, bool fallback) const;

  std::string dump(int indent = 2) const;
};

}  // namespace arcarini
