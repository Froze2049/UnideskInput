#include "input/source/socket_protocol.h"

#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <unordered_map>

namespace unideskinput {

namespace {

std::string ToLowerAscii(std::string_view input) {
  std::string out;
  out.reserve(input.size());
  for (char ch : input) {
    out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
  }
  return out;
}

bool AppendUtf8(uint32_t cp, std::string* out) {
  if (cp <= 0x7FU) {
    out->push_back(static_cast<char>(cp));
    return true;
  }
  if (cp <= 0x7FFU) {
    out->push_back(static_cast<char>(0xC0U | (cp >> 6)));
    out->push_back(static_cast<char>(0x80U | (cp & 0x3FU)));
    return true;
  }
  if (cp <= 0xFFFFU) {
    out->push_back(static_cast<char>(0xE0U | (cp >> 12)));
    out->push_back(static_cast<char>(0x80U | ((cp >> 6) & 0x3FU)));
    out->push_back(static_cast<char>(0x80U | (cp & 0x3FU)));
    return true;
  }
  if (cp <= 0x10FFFFU) {
    out->push_back(static_cast<char>(0xF0U | (cp >> 18)));
    out->push_back(static_cast<char>(0x80U | ((cp >> 12) & 0x3FU)));
    out->push_back(static_cast<char>(0x80U | ((cp >> 6) & 0x3FU)));
    out->push_back(static_cast<char>(0x80U | (cp & 0x3FU)));
    return true;
  }
  return false;
}

int HexDigitValue(char ch) {
  if (ch >= '0' && ch <= '9') {
    return ch - '0';
  }
  if (ch >= 'a' && ch <= 'f') {
    return 10 + (ch - 'a');
  }
  if (ch >= 'A' && ch <= 'F') {
    return 10 + (ch - 'A');
  }
  return -1;
}

void AppendIdField(std::string* json, bool has_id, bool id_is_string, std::string_view id) {
  if (!has_id) {
    return;
  }
  json->append(",\"id\":");
  if (id_is_string) {
    json->push_back('"');
    json->append(EscapeJsonString(id));
    json->push_back('"');
  } else {
    json->append(id);
  }
}

void SetError(std::string* error, std::string_view message) {
  if (error != nullptr) {
    error->assign(message);
  }
}

enum class JsonValueType {
  String,
  Number,
  Bool,
  Null,
  Other,
};

struct JsonValue {
  JsonValueType type = JsonValueType::Null;
  std::string str_value;
  std::string raw_number;
  bool is_integer = false;
  bool bool_value = false;
  double num_value = 0.0;
};

class FlatJsonReader {
 public:
  explicit FlatJsonReader(std::string_view input) : input_(input) {
  }

  void SkipWhitespace() {
    while (pos_ < input_.size()) {
      const char ch = input_[pos_];
      if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        pos_++;
      } else {
        break;
      }
    }
  }

  bool AtEnd() const {
    return pos_ >= input_.size();
  }

  char Peek() const {
    return pos_ < input_.size() ? input_[pos_] : '\0';
  }

  bool Consume(char expected) {
    if (pos_ < input_.size() && input_[pos_] == expected) {
      pos_++;
      return true;
    }
    return false;
  }

  bool ParseHex4(uint16_t* out) {
    if (pos_ + 4 > input_.size()) {
      return false;
    }
    uint16_t value = 0;
    for (int i = 0; i < 4; i++) {
      int digit = HexDigitValue(input_[pos_ + static_cast<size_t>(i)]);
      if (digit < 0) {
        return false;
      }
      value = static_cast<uint16_t>((value << 4) | digit);
    }
    pos_ += 4;
    *out = value;
    return true;
  }

  bool ParseString(std::string* out, std::string* error) {
    if (!Consume('"')) {
      SetError(error, "expected string");
      return false;
    }
    out->clear();
    while (pos_ < input_.size()) {
      const unsigned char uch = static_cast<unsigned char>(input_[pos_++]);
      if (uch == '"') {
        return true;
      }
      if (uch < 0x20) {
        SetError(error, "unescaped control character in string");
        return false;
      }
      if (uch == '\\') {
        if (pos_ >= input_.size()) {
          SetError(error, "unterminated escape sequence");
          return false;
        }
        const char esc = input_[pos_++];
        switch (esc) {
          case '"':
            out->push_back('"');
            break;
          case '\\':
            out->push_back('\\');
            break;
          case '/':
            out->push_back('/');
            break;
          case 'b':
            out->push_back('\b');
            break;
          case 'f':
            out->push_back('\f');
            break;
          case 'n':
            out->push_back('\n');
            break;
          case 'r':
            out->push_back('\r');
            break;
          case 't':
            out->push_back('\t');
            break;
          case 'u': {
            uint16_t code_unit = 0;
            if (!ParseHex4(&code_unit)) {
              SetError(error, "invalid unicode escape");
              return false;
            }
            uint32_t code_point = code_unit;
            if (code_unit >= 0xD800U && code_unit <= 0xDBFFU) {
              if (!Consume('\\') || !Consume('u')) {
                SetError(error, "missing low surrogate in unicode escape");
                return false;
              }
              uint16_t low = 0;
              if (!ParseHex4(&low) || low < 0xDC00U || low > 0xDFFFU) {
                SetError(error, "invalid low surrogate in unicode escape");
                return false;
              }
              code_point = 0x10000U +
                           ((static_cast<uint32_t>(code_unit - 0xD800U) << 10) |
                               static_cast<uint32_t>(low - 0xDC00U));
            } else if (code_unit >= 0xDC00U && code_unit <= 0xDFFFU) {
              SetError(error, "unexpected low surrogate in unicode escape");
              return false;
            }
            if (!AppendUtf8(code_point, out)) {
              SetError(error, "invalid unicode code point");
              return false;
            }
            break;
          }
          default:
            SetError(error, "invalid escape character");
            return false;
        }
      } else {
        out->push_back(static_cast<char>(uch));
      }
    }
    SetError(error, "unterminated string");
    return false;
  }

  bool ParseNumber(JsonValue* out, std::string* error) {
    const size_t start = pos_;
    if (pos_ < input_.size() && input_[pos_] == '-') {
      pos_++;
    }
    if (pos_ >= input_.size()) {
      SetError(error, "invalid number");
      return false;
    }
    if (input_[pos_] == '0') {
      pos_++;
    } else if (input_[pos_] >= '1' && input_[pos_] <= '9') {
      while (pos_ < input_.size() && input_[pos_] >= '0' && input_[pos_] <= '9') {
        pos_++;
      }
    } else {
      SetError(error, "invalid number");
      return false;
    }

    bool is_integer = true;
    if (pos_ < input_.size() && input_[pos_] == '.') {
      is_integer = false;
      pos_++;
      if (pos_ >= input_.size() || input_[pos_] < '0' || input_[pos_] > '9') {
        SetError(error, "invalid fractional number");
        return false;
      }
      while (pos_ < input_.size() && input_[pos_] >= '0' && input_[pos_] <= '9') {
        pos_++;
      }
    }

    if (pos_ < input_.size() && (input_[pos_] == 'e' || input_[pos_] == 'E')) {
      is_integer = false;
      pos_++;
      if (pos_ < input_.size() && (input_[pos_] == '+' || input_[pos_] == '-')) {
        pos_++;
      }
      if (pos_ >= input_.size() || input_[pos_] < '0' || input_[pos_] > '9') {
        SetError(error, "invalid exponent in number");
        return false;
      }
      while (pos_ < input_.size() && input_[pos_] >= '0' && input_[pos_] <= '9') {
        pos_++;
      }
    }

    std::string raw(input_.substr(start, pos_ - start));
    errno = 0;
    char* end_ptr = nullptr;
    double parsed = std::strtod(raw.c_str(), &end_ptr);
    if (end_ptr != raw.c_str() + raw.size() || !std::isfinite(parsed)) {
      SetError(error, "number out of range");
      return false;
    }
    // ERANGE with parsed == 0.0 is harmless underflow; non-zero ERANGE is overflow.
    if (errno == ERANGE && parsed != 0.0) {
      SetError(error, "number out of range");
      return false;
    }

    out->type = JsonValueType::Number;
    out->raw_number = std::move(raw);
    out->is_integer = is_integer;
    out->num_value = parsed;
    return true;
  }

  bool ParseLiteral(std::string_view literal) {
    if (input_.substr(pos_, literal.size()) == literal) {
      pos_ += literal.size();
      return true;
    }
    return false;
  }

  bool SkipNestedValue(int depth, std::string* error) {
    if (depth > 8) {
      SetError(error, "JSON nesting too deep");
      return false;
    }
    SkipWhitespace();
    if (AtEnd()) {
      SetError(error, "unexpected end of JSON");
      return false;
    }
    const char ch = Peek();
    if (ch == '"') {
      std::string dummy;
      return ParseString(&dummy, error);
    }
    if (ch == '-' || (ch >= '0' && ch <= '9')) {
      JsonValue dummy;
      return ParseNumber(&dummy, error);
    }
    if (ParseLiteral("true") || ParseLiteral("false") || ParseLiteral("null")) {
      return true;
    }
    if (Consume('[')) {
      SkipWhitespace();
      if (Consume(']')) {
        return true;
      }
      while (true) {
        if (!SkipNestedValue(depth + 1, error)) {
          return false;
        }
        SkipWhitespace();
        if (Consume(']')) {
          return true;
        }
        if (!Consume(',')) {
          SetError(error, "expected ',' or ']'");
          return false;
        }
      }
    }
    if (Consume('{')) {
      SkipWhitespace();
      if (Consume('}')) {
        return true;
      }
      while (true) {
        SkipWhitespace();
        std::string key;
        if (!ParseString(&key, error)) {
          return false;
        }
        SkipWhitespace();
        if (!Consume(':')) {
          SetError(error, "expected ':'");
          return false;
        }
        if (!SkipNestedValue(depth + 1, error)) {
          return false;
        }
        SkipWhitespace();
        if (Consume('}')) {
          return true;
        }
        if (!Consume(',')) {
          SetError(error, "expected ',' or '}'");
          return false;
        }
      }
    }
    SetError(error, "unexpected token in JSON");
    return false;
  }

  bool ParseValue(JsonValue* out, std::string* error) {
    SkipWhitespace();
    if (AtEnd()) {
      SetError(error, "unexpected end of JSON");
      return false;
    }
    const char ch = Peek();
    if (ch == '"') {
      out->type = JsonValueType::String;
      return ParseString(&out->str_value, error);
    }
    if (ch == '-' || (ch >= '0' && ch <= '9')) {
      return ParseNumber(out, error);
    }
    if (ParseLiteral("true")) {
      out->type = JsonValueType::Bool;
      out->bool_value = true;
      return true;
    }
    if (ParseLiteral("false")) {
      out->type = JsonValueType::Bool;
      out->bool_value = false;
      return true;
    }
    if (ParseLiteral("null")) {
      out->type = JsonValueType::Null;
      return true;
    }
    if (ch == '{' || ch == '[') {
      out->type = JsonValueType::Other;
      return SkipNestedValue(1, error);
    }
    SetError(error, "unexpected token in JSON");
    return false;
  }

 private:
  std::string_view input_;
  size_t pos_ = 0;
};

bool ParseStrictInt(const JsonValue& value, int* out) {
  if (value.type != JsonValueType::Number || !value.is_integer) {
    return false;
  }
  errno = 0;
  char* end_ptr = nullptr;
  long long parsed = std::strtoll(value.raw_number.c_str(), &end_ptr, 10);
  if (errno == ERANGE || end_ptr != value.raw_number.c_str() + value.raw_number.size()) {
    return false;
  }
  if (parsed < std::numeric_limits<int>::min() || parsed > std::numeric_limits<int>::max()) {
    return false;
  }
  *out = static_cast<int>(parsed);
  return true;
}

bool ParseCoordSpace(std::string_view coord, MouseCoordSpace* out) {
  if (coord == "norm_tl") {
    *out = MouseCoordSpace::NormTopLeft;
    return true;
  }
  if (coord == "pixel_tl") {
    *out = MouseCoordSpace::PixelTopLeft;
    return true;
  }
  if (coord == "unity_bl") {
    *out = MouseCoordSpace::UnityBottomLeft;
    return true;
  }
  return false;
}

const std::unordered_map<std::string, KeyCode>& KeyNameMap() {
  static const std::unordered_map<std::string, KeyCode> kMap = {
    {"backspace", KeyCode::Backspace},
    {"tab", KeyCode::Tab},
    {"clear", KeyCode::Clear},
    {"return", KeyCode::Return},
    {"enter", KeyCode::Return},
    {"pause", KeyCode::Pause},
    {"escape", KeyCode::Escape},
    {"esc", KeyCode::Escape},
    {"space", KeyCode::Space},
    {"comma", KeyCode::Comma},
    {"minus", KeyCode::Minus},
    {"period", KeyCode::Period},
    {"slash", KeyCode::Slash},
    {"semicolon", KeyCode::Semicolon},
    {"equals", KeyCode::Equals},
    {"leftbracket", KeyCode::LeftBracket},
    {"backslash", KeyCode::Backslash},
    {"rightbracket", KeyCode::RightBracket},
    {"backquote", KeyCode::BackQuote},
    {"quote", KeyCode::Quote},
    {"0", KeyCode::Alpha0},
    {"1", KeyCode::Alpha1},
    {"2", KeyCode::Alpha2},
    {"3", KeyCode::Alpha3},
    {"4", KeyCode::Alpha4},
    {"5", KeyCode::Alpha5},
    {"6", KeyCode::Alpha6},
    {"7", KeyCode::Alpha7},
    {"8", KeyCode::Alpha8},
    {"9", KeyCode::Alpha9},
    {"alpha0", KeyCode::Alpha0},
    {"alpha1", KeyCode::Alpha1},
    {"alpha2", KeyCode::Alpha2},
    {"alpha3", KeyCode::Alpha3},
    {"alpha4", KeyCode::Alpha4},
    {"alpha5", KeyCode::Alpha5},
    {"alpha6", KeyCode::Alpha6},
    {"alpha7", KeyCode::Alpha7},
    {"alpha8", KeyCode::Alpha8},
    {"alpha9", KeyCode::Alpha9},
    {"a", KeyCode::A},
    {"b", KeyCode::B},
    {"c", KeyCode::C},
    {"d", KeyCode::D},
    {"e", KeyCode::E},
    {"f", KeyCode::F},
    {"g", KeyCode::G},
    {"h", KeyCode::H},
    {"i", KeyCode::I},
    {"j", KeyCode::J},
    {"k", KeyCode::K},
    {"l", KeyCode::L},
    {"m", KeyCode::M},
    {"n", KeyCode::N},
    {"o", KeyCode::O},
    {"p", KeyCode::P},
    {"q", KeyCode::Q},
    {"r", KeyCode::R},
    {"s", KeyCode::S},
    {"t", KeyCode::T},
    {"u", KeyCode::U},
    {"v", KeyCode::V},
    {"w", KeyCode::W},
    {"x", KeyCode::X},
    {"y", KeyCode::Y},
    {"z", KeyCode::Z},
    {"delete", KeyCode::Delete},
    {"del", KeyCode::Delete},
    {"uparrow", KeyCode::UpArrow},
    {"up", KeyCode::UpArrow},
    {"downarrow", KeyCode::DownArrow},
    {"down", KeyCode::DownArrow},
    {"rightarrow", KeyCode::RightArrow},
    {"right", KeyCode::RightArrow},
    {"leftarrow", KeyCode::LeftArrow},
    {"left", KeyCode::LeftArrow},
    {"insert", KeyCode::Insert},
    {"home", KeyCode::Home},
    {"end", KeyCode::End},
    {"pageup", KeyCode::PageUp},
    {"pagedown", KeyCode::PageDown},
    {"f1", KeyCode::F1},
    {"f2", KeyCode::F2},
    {"f3", KeyCode::F3},
    {"f4", KeyCode::F4},
    {"f5", KeyCode::F5},
    {"f6", KeyCode::F6},
    {"f7", KeyCode::F7},
    {"f8", KeyCode::F8},
    {"f9", KeyCode::F9},
    {"f10", KeyCode::F10},
    {"f11", KeyCode::F11},
    {"f12", KeyCode::F12},
    {"f13", KeyCode::F13},
    {"f14", KeyCode::F14},
    {"f15", KeyCode::F15},
    {"numlock", KeyCode::Numlock},
    {"capslock", KeyCode::CapsLock},
    {"scrolllock", KeyCode::ScrollLock},
    {"rightshift", KeyCode::RightShift},
    {"rshift", KeyCode::RightShift},
    {"leftshift", KeyCode::LeftShift},
    {"lshift", KeyCode::LeftShift},
    {"rightcontrol", KeyCode::RightControl},
    {"rightctrl", KeyCode::RightControl},
    {"rctrl", KeyCode::RightControl},
    {"leftcontrol", KeyCode::LeftControl},
    {"leftctrl", KeyCode::LeftControl},
    {"lctrl", KeyCode::LeftControl},
    {"rightalt", KeyCode::RightAlt},
    {"ralt", KeyCode::RightAlt},
    {"leftalt", KeyCode::LeftAlt},
    {"lalt", KeyCode::LeftAlt},
    {"leftmeta", KeyCode::LeftMeta},
    {"leftcommand", KeyCode::LeftCommand},
    {"leftapple", KeyCode::LeftApple},
    {"leftwindows", KeyCode::LeftWindows},
    {"rightmeta", KeyCode::RightMeta},
    {"rightcommand", KeyCode::RightCommand},
    {"rightapple", KeyCode::RightApple},
    {"rightwindows", KeyCode::RightWindows},
    {"altgr", KeyCode::AltGr},
    {"mouse0", KeyCode::Mouse0},
    {"mouse1", KeyCode::Mouse1},
    {"mouse2", KeyCode::Mouse2},
    {"mouse3", KeyCode::Mouse3},
    {"mouse4", KeyCode::Mouse4},
    {"mouse5", KeyCode::Mouse5},
    {"mouse6", KeyCode::Mouse6},
  };
  return kMap;
}

}  // namespace

bool IsValidUnityKeyCode(int code) {
  return code > 0 && code <= 329;
}

KeyCode KeyCodeFromName(std::string_view name) {
  if (name.empty()) {
    return KeyCode::None;
  }
  const std::string lower = ToLowerAscii(name);
  const auto& map = KeyNameMap();
  const auto it = map.find(lower);
  return it != map.end() ? it->second : KeyCode::None;
}

void ConvertMouseCoordsToUnity(float x, float y, MouseCoordSpace space,
    int render_width, int render_height, float* out_x, float* out_y) {
  if (out_x == nullptr || out_y == nullptr) {
    return;
  }
  switch (space) {
    case MouseCoordSpace::NormTopLeft:
      *out_x = x * static_cast<float>(render_width);
      *out_y = (1.0f - y) * static_cast<float>(render_height);
      break;
    case MouseCoordSpace::PixelTopLeft:
      *out_x = x;
      *out_y = static_cast<float>(render_height) - y;
      break;
    case MouseCoordSpace::UnityBottomLeft:
      *out_x = x;
      *out_y = y;
      break;
  }
}

const char* SocketCommandTypeToString(SocketCommandType type) {
  switch (type) {
    case SocketCommandType::Ping:
      return "ping";
    case SocketCommandType::Info:
      return "info";
    case SocketCommandType::Key:
      return "key";
    case SocketCommandType::MouseMoveAbs:
      return "mouse_move_abs";
    case SocketCommandType::MouseButton:
      return "mouse_button";
    case SocketCommandType::MouseMoveDelta:
      return "mouse_move_delta";
    case SocketCommandType::MouseScroll:
      return "mouse_scroll";
    case SocketCommandType::ReleaseAll:
      return "release_all";
  }
  return "unknown";
}

bool ParseSocketCommand(std::string_view line, SocketCommand* out, std::string* error) {
  if (out == nullptr) {
    SetError(error, "null output command");
    return false;
  }
  *out = SocketCommand{};

  if (line.size() > kMaxSocketLineBytes) {
    SetError(error, "line exceeds maximum length");
    return false;
  }

  while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) {
    line.remove_suffix(1);
  }

  FlatJsonReader reader(line);
  reader.SkipWhitespace();
  if (!reader.Consume('{')) {
    SetError(error, "expected JSON object");
    return false;
  }

  std::unordered_map<std::string, JsonValue> fields;
  reader.SkipWhitespace();
  if (!reader.Consume('}')) {
    while (true) {
      reader.SkipWhitespace();
      std::string key;
      if (!reader.ParseString(&key, error)) {
        return false;
      }
      reader.SkipWhitespace();
      if (!reader.Consume(':')) {
        SetError(error, "expected ':' after field name");
        return false;
      }
      JsonValue value;
      if (!reader.ParseValue(&value, error)) {
        return false;
      }
      fields[std::move(key)] = std::move(value);
      reader.SkipWhitespace();
      if (reader.Consume('}')) {
        break;
      }
      if (!reader.Consume(',')) {
        SetError(error, "expected ',' or '}'");
        return false;
      }
    }
  }

  reader.SkipWhitespace();
  if (!reader.AtEnd()) {
    SetError(error, "unexpected trailing data");
    return false;
  }

  // Extract optional id first so callers can echo it on validation errors.
  if (auto it = fields.find("id"); it != fields.end()) {
    if (it->second.type == JsonValueType::String) {
      out->has_id = true;
      out->id_is_string = true;
      out->id = it->second.str_value;
    } else if (it->second.type == JsonValueType::Number && it->second.is_integer) {
      out->has_id = true;
      out->id_is_string = false;
      out->id = it->second.raw_number;
    } else {
      SetError(error, "id must be a string or integer");
      return false;
    }
  }

  if (auto it = fields.find("ack"); it != fields.end()) {
    if (it->second.type != JsonValueType::Bool) {
      SetError(error, "ack must be a boolean");
      return false;
    }
    out->ack = it->second.bool_value;
  }

  auto op_it = fields.find("op");
  if (op_it == fields.end() || op_it->second.type != JsonValueType::String) {
    SetError(error, "missing or invalid op");
    return false;
  }
  const std::string& op = op_it->second.str_value;

  auto parse_optional_coord = [&](MouseCoordSpace* coord_out) -> bool {
    auto coord_it = fields.find("coord");
    if (coord_it == fields.end()) {
      return true;
    }
    if (coord_it->second.type != JsonValueType::String ||
        !ParseCoordSpace(coord_it->second.str_value, coord_out)) {
      SetError(error, "invalid coord space");
      return false;
    }
    return true;
  };

  auto parse_number_field = [&](const char* field_name, float* out_value) -> bool {
    auto it = fields.find(field_name);
    if (it == fields.end() || it->second.type != JsonValueType::Number) {
      SetError(error, std::string("missing or invalid ") + field_name);
      return false;
    }
    double v = it->second.num_value;
    if (!std::isfinite(v)) {
      SetError(error, std::string("non-finite ") + field_name);
      return false;
    }
    *out_value = static_cast<float>(v);
    return true;
  };

  if (op == "ping") {
    out->type = SocketCommandType::Ping;
    return true;
  }
  if (op == "info") {
    out->type = SocketCommandType::Info;
    return true;
  }
  if (op == "release_all") {
    out->type = SocketCommandType::ReleaseAll;
    return true;
  }
  if (op == "key") {
    out->type = SocketCommandType::Key;
    auto pressed_it = fields.find("pressed");
    if (pressed_it == fields.end() || pressed_it->second.type != JsonValueType::Bool) {
      SetError(error, "missing or invalid pressed");
      return false;
    }
    out->pressed = pressed_it->second.bool_value;

    auto code_it = fields.find("code");
    auto name_it = fields.find("name");
    const bool has_code = code_it != fields.end();
    const bool has_name = name_it != fields.end();
    if (has_code == has_name) {
      SetError(error, "key requires exactly one of code or name");
      return false;
    }
    if (has_code) {
      int code = 0;
      if (!ParseStrictInt(code_it->second, &code) || !IsValidUnityKeyCode(code)) {
        SetError(error, "invalid key code");
        return false;
      }
      out->keycode = static_cast<KeyCode>(code);
    } else {
      if (name_it->second.type != JsonValueType::String) {
        SetError(error, "key name must be a string");
        return false;
      }
      KeyCode kc = KeyCodeFromName(name_it->second.str_value);
      if (kc == KeyCode::None) {
        SetError(error, "unknown key name");
        return false;
      }
      out->keycode = kc;
    }
    return true;
  }
  if (op == "mouse_move_abs") {
    out->type = SocketCommandType::MouseMoveAbs;
    if (!parse_number_field("x", &out->x) || !parse_number_field("y", &out->y)) {
      return false;
    }
    if (!parse_optional_coord(&out->coord_space)) {
      return false;
    }
    out->has_position = true;
    return true;
  }
  if (op == "mouse_button") {
    out->type = SocketCommandType::MouseButton;
    auto button_it = fields.find("button");
    int button = 0;
    if (button_it == fields.end() || !ParseStrictInt(button_it->second, &button) ||
        button < 0 || button > 2) {
      SetError(error, "invalid mouse button");
      return false;
    }
    out->button = button;

    auto pressed_it = fields.find("pressed");
    if (pressed_it == fields.end() || pressed_it->second.type != JsonValueType::Bool) {
      SetError(error, "missing or invalid pressed");
      return false;
    }
    out->pressed = pressed_it->second.bool_value;

    const bool has_x = fields.find("x") != fields.end();
    const bool has_y = fields.find("y") != fields.end();
    if (has_x != has_y) {
      SetError(error, "mouse_button position requires both x and y");
      return false;
    }
    if (has_x) {
      if (!parse_number_field("x", &out->x) || !parse_number_field("y", &out->y)) {
        return false;
      }
      if (!parse_optional_coord(&out->coord_space)) {
        return false;
      }
      out->has_position = true;
    } else if (fields.find("coord") != fields.end()) {
      SetError(error, "coord requires x and y");
      return false;
    }
    return true;
  }
  if (op == "mouse_move_delta" || op == "mouse_scroll") {
    out->type = op == "mouse_move_delta"
                    ? SocketCommandType::MouseMoveDelta
                    : SocketCommandType::MouseScroll;
    if (!parse_number_field("dx", &out->dx) || !parse_number_field("dy", &out->dy)) {
      return false;
    }
    if (auto sens_it = fields.find("apply_sensitivity"); sens_it != fields.end()) {
      if (sens_it->second.type != JsonValueType::Bool) {
        SetError(error, "apply_sensitivity must be a boolean");
        return false;
      }
      out->apply_sensitivity = sens_it->second.bool_value;
    }
    return true;
  }

  SetError(error, "unknown op");
  return false;
}

std::string EscapeJsonString(std::string_view input) {
  std::string out;
  out.reserve(input.size());
  for (unsigned char ch : input) {
    switch (ch) {
      case '"':
        out.append("\\\"");
        break;
      case '\\':
        out.append("\\\\");
        break;
      case '\b':
        out.append("\\b");
        break;
      case '\f':
        out.append("\\f");
        break;
      case '\n':
        out.append("\\n");
        break;
      case '\r':
        out.append("\\r");
        break;
      case '\t':
        out.append("\\t");
        break;
      default:
        if (ch < 0x20) {
          char buf[8];
          std::snprintf(buf, sizeof(buf), "\\u%04x", ch);
          out.append(buf);
        } else {
          out.push_back(static_cast<char>(ch));
        }
        break;
    }
  }
  return out;
}

std::string FormatSocketPingResponse(const SocketCommand& command) {
  std::string json = "{\"ok\":true,\"op\":\"ping\",\"protocol_version\":";
  json.append(std::to_string(kSocketProtocolVersion));
  AppendIdField(&json, command.has_id, command.id_is_string, command.id);
  json.push_back('}');
  return json;
}

std::string FormatSocketInfoResponse(const SocketCommand& command,
    const SocketRuntimeSnapshot& snapshot) {
  std::string json = "{\"ok\":true,\"op\":\"info\",\"protocol_version\":";
  json.append(std::to_string(kSocketProtocolVersion));
  json.append(",\"bundle_id\":\"");
  json.append(EscapeJsonString(snapshot.bundle_id));
  json.append("\",\"render_width\":");
  json.append(std::to_string(snapshot.render_width));
  json.append(",\"render_height\":");
  json.append(std::to_string(snapshot.render_height));
  json.append(",\"focused\":");
  json.append(snapshot.focused ? "true" : "false");
  json.append(",\"cursor_visible\":");
  json.append(snapshot.cursor_visible ? "true" : "false");
  json.append(",\"cursor_lock_state\":");
  json.append(std::to_string(snapshot.cursor_lock_state));
  AppendIdField(&json, command.has_id, command.id_is_string, command.id);
  json.push_back('}');
  return json;
}

std::string FormatSocketAckResponse(const SocketCommand& command) {
  std::string json = "{\"ok\":true,\"op\":\"";
  json.append(SocketCommandTypeToString(command.type));
  json.push_back('"');
  AppendIdField(&json, command.has_id, command.id_is_string, command.id);
  json.push_back('}');
  return json;
}

std::string FormatSocketErrorResponse(std::string_view error,
    bool has_id, bool id_is_string, std::string_view id) {
  std::string json = "{\"ok\":false,\"error\":\"";
  json.append(EscapeJsonString(error));
  json.push_back('"');
  AppendIdField(&json, has_id, id_is_string, id);
  json.push_back('}');
  return json;
}

}  // namespace unideskinput
