#pragma once

#include <cstddef>
#include <string>
#include <string_view>

#include "input/keycode.h"

namespace unideskinput {

static constexpr int kSocketProtocolVersion = 1;
static constexpr size_t kMaxSocketLineBytes = 4096;

enum class SocketCommandType {
  Ping,
  Info,
  Key,
  MouseMoveAbs,
  MouseButton,
  MouseMoveDelta,
  MouseScroll,
  ReleaseAll,
};

enum class MouseCoordSpace {
  NormTopLeft,
  PixelTopLeft,
  UnityBottomLeft,
};

struct SocketCommand {
  SocketCommandType type = SocketCommandType::Ping;
  bool has_id = false;
  bool id_is_string = false;
  std::string id;
  bool ack = true;
  KeyCode keycode = KeyCode::None;
  bool pressed = false;
  int button = 0;
  bool has_position = false;
  float x = 0.0f;
  float y = 0.0f;
  MouseCoordSpace coord_space = MouseCoordSpace::NormTopLeft;
  float dx = 0.0f;
  float dy = 0.0f;
  bool apply_sensitivity = false;
};

struct SocketRuntimeSnapshot {
  std::string bundle_id;
  int render_width = 0;
  int render_height = 0;
  bool focused = true;
  bool cursor_visible = true;
  int cursor_lock_state = 0;
};

// Parses one flat NDJSON command line (without or with trailing CR/LF).
// Returns false and populates |error| if validation or JSON parsing fails.
bool ParseSocketCommand(std::string_view line, SocketCommand* out, std::string* error);

// Maps a case-insensitive Unity KeyCode name (or common alias) to KeyCode.
// Returns KeyCode::None if the name is unknown.
KeyCode KeyCodeFromName(std::string_view name);

// Returns true when |code| is within the valid Unity KeyCode integer range.
bool IsValidUnityKeyCode(int code);

// Converts coordinates from |space| into Unity screen coordinates (origin bottom-left).
void ConvertMouseCoordsToUnity(float x, float y, MouseCoordSpace space,
    int render_width, int render_height, float* out_x, float* out_y);

const char* SocketCommandTypeToString(SocketCommandType type);

std::string EscapeJsonString(std::string_view input);

std::string FormatSocketPingResponse(const SocketCommand& command);

std::string FormatSocketInfoResponse(const SocketCommand& command,
    const SocketRuntimeSnapshot& snapshot);

std::string FormatSocketAckResponse(const SocketCommand& command);

std::string FormatSocketErrorResponse(std::string_view error,
    bool has_id = false, bool id_is_string = false, std::string_view id = {});

}  // namespace unideskinput
