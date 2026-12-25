#pragma once

#include <string>

#include "input/input_configuration.h"

namespace unideskinput {

// User-facing input settings, persisted to a plist inside the app container.
struct PluginSettings {
  KeyboardSource keyboard_source = KeyboardSource::GCKeyboard;
  MouseSource mouse_source = MouseSource::GCMouse;
  MouseScrollSource mouse_scroll_source = MouseScrollSource::PanGesture;
  float camera_horizontal_sensitivity = 1.0f;
  float camera_vertical_sensitivity = 1.0f;
  bool camera_vertical_inverted = false;
  float scroll_sensitivity_mouse_visible = 1.0f;
  float scroll_sensitivity_mouse_hidden = 1.0f;
  bool socket_input_enabled = false;
  int socket_port = 27182;
  std::string socket_path;
};

// Single source of truth for the settings window and the input handlers. Every
// access happens on the main thread, so the store is not synchronized.
class PluginSettingsStore {
 public:
  static constexpr float kMinSensitivity = 0.0f;
  static constexpr float kMaxSensitivity = 5.0f;
  static constexpr int kDefaultSocketPort = 27182;
  static constexpr int kMinSocketPort = 0;
  static constexpr int kMaxSocketPort = 65535;

  static PluginSettingsStore& GetInstance();

  // Loads the persisted values; |defaults| seeds every key that the file does
  // not contain yet and is restored by ResetToDefaults().
  void Load(const PluginSettings& defaults);
  void Save();
  void ResetToDefaults();

  const PluginSettings& Get() const {
    return settings_;
  }

  void SetKeyboardSource(KeyboardSource source);
  void SetMouseSource(MouseSource source);
  void SetMouseScrollSource(MouseScrollSource source);
  void SetCameraHorizontalSensitivity(float value);
  void SetCameraVerticalSensitivity(float value);
  void SetCameraVerticalInverted(bool value);
  void SetScrollSensitivityMouseVisible(float value);
  void SetScrollSensitivityMouseHidden(float value);
  void SetSocketInputEnabled(bool value);
  void SetSocketPort(int port);
  void SetSocketPath(const std::string& path);

 private:
  PluginSettingsStore() = default;

  PluginSettings settings_;
  PluginSettings defaults_;
};

}  // namespace unideskinput
