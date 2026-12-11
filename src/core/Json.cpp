#include "core/Json.hpp"

#include "core/Utf8.hpp"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>

namespace arcarini {
namespace {

class Parser {
 public:
  Parser(std::string_view text, std::string* error) : text_(text), error_(error) {}

  std::optional<Json> parse() {
    skip();
    Json value;
    if (!parseValue(value)) return std::nullopt;
    skip();
    if (index_ != text_.size()) return fail("lixo apos o json");
    return value;
  }

 private:
  std::optional<Json> fail(const char* message) {
    if (error_ && error_->empty()) *error_ = message;
    return std::nullopt;
  }

  bool failBool(const char* message) {
    if (error_ && error_->empty()) *error_ = message;
    return false;
  }

  void skip() {
    while (index_ < text_.size() &&
           std::isspace(static_cast<unsigned char>(text_[index_]))) {
      ++index_;
    }
  }

  bool consume(char expected) {
    skip();
    if (index_ >= text_.size() || text_[index_] != expected) return false;
    ++index_;
    return true;
  }

  bool parseValue(Json& out) {
    skip();
    if (index_ >= text_.size()) return failBool("json incompleto");
    const char ch = text_[index_];
    if (ch == '"') {
      out = Json::string("");
      return parseString(out.str);
    }
    if (ch == '{') return parseObject(out);
    if (ch == '[') return parseArray(out);
    if (ch == 't') return parseLiteral("true", Json::boolean(true), out);
    if (ch == 'f') return parseLiteral("false", Json::boolean(false), out);
    if (ch == 'n') return parseLiteral("null", Json::null(), out);
    if (ch == '-' || std::isdigit(static_cast<unsigned char>(ch))) return parseNumber(out);
    return failBool("valor invalido");
  }

  bool parseLiteral(std::string_view literal, Json value, Json& out) {
    if (text_.substr(index_, literal.size()) != literal) return failBool("literal invalido");
    index_ += literal.size();
    out = std::move(value);
    return true;
  }

  bool parseString(std::string& out) {
    if (!consume('"')) return failBool("string esperada");
    out.clear();
    while (index_ < text_.size()) {
      const char ch = text_[index_++];
      if (ch == '"') return true;
      if (ch == '\\') {
        if (index_ >= text_.size()) return failBool("escape incompleto");
        const char esc = text_[index_++];
        switch (esc) {
          case '"':
          case '\\':
          case '/':
            out.push_back(esc);
            break;
          case 'b':
            out.push_back('\b');
            break;
          case 'f':
            out.push_back('\f');
            break;
          case 'n':
            out.push_back('\n');
            break;
          case 'r':
            out.push_back('\r');
            break;
          case 't':
            out.push_back('\t');
            break;
          case 'u': {
            if (index_ + 4 > text_.size()) return failBool("unicode incompleto");
            int code = 0;
            for (int n = 0; n < 4; ++n) {
              const char hex = text_[index_++];
              code <<= 4;
              if (hex >= '0' && hex <= '9') code += hex - '0';
              else if (hex >= 'a' && hex <= 'f') code += hex - 'a' + 10;
              else if (hex >= 'A' && hex <= 'F') code += hex - 'A' + 10;
              else return failBool("unicode invalido");
            }
            appendUtf8(out, static_cast<char32_t>(code));
            break;
          }
          default:
            return failBool("escape invalido");
        }
        continue;
      }
      if (static_cast<unsigned char>(ch) < 0x20) return failBool("controle na string");
      out.push_back(ch);
    }
    return failBool("string sem fim");
  }

  bool parseNumber(Json& out) {
    const std::size_t start = index_;
    if (text_[index_] == '-') ++index_;
    if (index_ >= text_.size() || !std::isdigit(static_cast<unsigned char>(text_[index_]))) {
      return failBool("numero invalido");
    }
    if (text_[index_] == '0') {
      ++index_;
    } else {
      while (index_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[index_]))) ++index_;
    }
    if (index_ < text_.size() && text_[index_] == '.') {
      ++index_;
      if (index_ >= text_.size() || !std::isdigit(static_cast<unsigned char>(text_[index_]))) {
        return failBool("numero invalido");
      }
      while (index_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[index_]))) ++index_;
    }
    if (index_ < text_.size() && (text_[index_] == 'e' || text_[index_] == 'E')) {
      ++index_;
      if (index_ < text_.size() && (text_[index_] == '+' || text_[index_] == '-')) ++index_;
      if (index_ >= text_.size() || !std::isdigit(static_cast<unsigned char>(text_[index_]))) {
        return failBool("numero invalido");
      }
      while (index_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[index_]))) ++index_;
    }
    const std::string slice(text_.substr(start, index_ - start));
    char* end = nullptr;
    const double value = std::strtod(slice.c_str(), &end);
    if (end != slice.c_str() + slice.size() || !std::isfinite(value)) return failBool("numero invalido");
    out = Json::numberValue(value);
    return true;
  }

  bool parseArray(Json& out) {
    if (!consume('[')) return failBool("array esperado");
    out = Json::array();
    skip();
    if (consume(']')) return true;
    while (true) {
      Json item;
      if (!parseValue(item)) return false;
      out.arr.push_back(std::move(item));
      skip();
      if (consume(']')) return true;
      if (!consume(',')) return failBool("virgula esperada");
    }
  }

  bool parseObject(Json& out) {
    if (!consume('{')) return failBool("objeto esperado");
    out = Json::object();
    skip();
    if (consume('}')) return true;
    while (true) {
      skip();
      std::string key;
      if (!parseString(key)) return false;
      if (!consume(':')) return failBool("dois pontos esperados");
      Json value;
      if (!parseValue(value)) return false;
      out.set(std::move(key), std::move(value));
      skip();
      if (consume('}')) return true;
      if (!consume(',')) return failBool("virgula esperada");
    }
  }

  std::string_view text_;
  std::size_t index_ = 0;
  std::string* error_ = nullptr;
};

void dumpString(std::string& out, std::string_view text) {
  out.push_back('"');
  for (unsigned char ch : text) {
    switch (ch) {
      case '"':
        out += "\\\"";
        break;
      case '\\':
        out += "\\\\";
        break;
      case '\b':
        out += "\\b";
        break;
      case '\f':
        out += "\\f";
        break;
      case '\n':
        out += "\\n";
        break;
      case '\r':
        out += "\\r";
        break;
      case '\t':
        out += "\\t";
        break;
      default:
        if (ch < 0x20) {
          char buf[8];
          std::snprintf(buf, sizeof(buf), "\\u%04x", ch);
          out += buf;
        } else {
          out.push_back(static_cast<char>(ch));
        }
    }
  }
  out.push_back('"');
}

void dumpInto(std::string& out, const Json& json, int indent, int level) {
  const auto pad = [&](int steps) { out.append(static_cast<std::size_t>(steps * indent), ' '); };
  switch (json.type) {
    case Json::Type::Null:
      out += "null";
      break;
    case Json::Type::Bool:
      out += json.b ? "true" : "false";
      break;
    case Json::Type::Number: {
      const double value = json.number;
      if (std::floor(value) == value && std::abs(value) < 1e15) {
        out += std::to_string(static_cast<long long>(value));
      } else {
        char buf[64];
        std::snprintf(buf, sizeof(buf), "%.8g", value);
        out += buf;
      }
      break;
    }
    case Json::Type::String:
      dumpString(out, json.str);
      break;
    case Json::Type::Array:
      if (json.arr.empty()) {
        out += "[]";
        break;
      }
      out += "[\n";
      for (std::size_t i = 0; i < json.arr.size(); ++i) {
        pad(level + 1);
        dumpInto(out, json.arr[i], indent, level + 1);
        if (i + 1 != json.arr.size()) out.push_back(',');
        out.push_back('\n');
      }
      pad(level);
      out.push_back(']');
      break;
    case Json::Type::Object:
      if (json.obj.empty()) {
        out += "{}";
        break;
      }
      out += "{\n";
      for (std::size_t i = 0; i < json.obj.size(); ++i) {
        pad(level + 1);
        dumpString(out, json.obj[i].first);
        out += ": ";
        dumpInto(out, json.obj[i].second, indent, level + 1);
        if (i + 1 != json.obj.size()) out.push_back(',');
        out.push_back('\n');
      }
      pad(level);
      out.push_back('}');
      break;
  }
}

}  // namespace

Json Json::null() { return {}; }

Json Json::boolean(bool value) {
  Json json;
  json.type = Type::Bool;
  json.b = value;
  return json;
}

Json Json::numberValue(double value) {
  Json json;
  json.type = Type::Number;
  json.number = value;
  return json;
}

Json Json::string(std::string value) {
  Json json;
  json.type = Type::String;
  json.str = std::move(value);
  return json;
}

Json Json::array() {
  Json json;
  json.type = Type::Array;
  return json;
}

Json Json::object() {
  Json json;
  json.type = Type::Object;
  return json;
}

std::optional<Json> Json::parse(std::string_view text, std::string* error) {
  if (error) error->clear();
  Parser parser(text, error);
  return parser.parse();
}

const Json* Json::find(std::string_view key) const {
  if (type != Type::Object) return nullptr;
  for (const auto& entry : obj) {
    if (entry.first == key) return &entry.second;
  }
  return nullptr;
}

Json* Json::find(std::string_view key) {
  if (type != Type::Object) return nullptr;
  for (auto& entry : obj) {
    if (entry.first == key) return &entry.second;
  }
  return nullptr;
}

void Json::set(std::string key, Json value) {
  if (type != Type::Object) {
    type = Type::Object;
    obj.clear();
  }
  for (auto& entry : obj) {
    if (entry.first == key) {
      entry.second = std::move(value);
      return;
    }
  }
  obj.emplace_back(std::move(key), std::move(value));
}

std::optional<std::string> Json::asString() const {
  if (type != Type::String) return std::nullopt;
  return str;
}

std::optional<bool> Json::asBool() const {
  if (type != Type::Bool) return std::nullopt;
  return b;
}

std::optional<double> Json::asNumber() const {
  if (type != Type::Number) return std::nullopt;
  return number;
}

std::string Json::stringOr(std::string_view key, std::string fallback) const {
  const Json* value = find(key);
  if (!value || value->type != Type::String) return fallback;
  return value->str;
}

int Json::intOr(std::string_view key, int fallback) const {
  const Json* value = find(key);
  if (!value || value->type != Type::Number || !std::isfinite(value->number)) return fallback;
  if (value->number > static_cast<double>(std::numeric_limits<int>::max()) ||
      value->number < static_cast<double>(std::numeric_limits<int>::min())) {
    return fallback;
  }
  return static_cast<int>(value->number);
}

bool Json::boolOr(std::string_view key, bool fallback) const {
  const Json* value = find(key);
  if (!value || value->type != Type::Bool) return fallback;
  return value->b;
}

std::string Json::dump(int indent) const {
  std::string out;
  dumpInto(out, *this, indent, 0);
  out.push_back('\n');
  return out;
}

}  // namespace arcarini
