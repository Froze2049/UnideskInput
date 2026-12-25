#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "il2cpp/il2cpp_runtime.h"
#include "input/input_configuration.h"
#include "input/source/input_source.h"
#include "input/handler/input_handler.h"
#include "input/source/keyboard_input_source.h"
#include "input/source/mouse_input_source.h"
#include "input/source/mouse_scroll_input_source.h"
#include "input/source/socket_input_source.h"

namespace unideskinput {

using Il2CppRuntime = il2cpp::core::Il2CppRuntime;

class InputManager : public InputSourceListener {
 public:
  static InputManager& GetInstance();

  void Initialize(Il2CppRuntime* il2cpp,
      const InputConfiguration& configuration);
  void AddInputHandler(std::unique_ptr<InputHandler> handler);
  void Tick();
  void SetKeyboardInputEnable(bool enable);
  void SetMouseInputEnable(bool enable);
  void SetMouseScrollSource(MouseScrollSource source);
  void SetMouseSource(MouseSource source);
  void SetKeyboardSource(KeyboardSource source);
  // Injection entry points used by SocketInputSource; bypass focus gating.
  void InjectKey(KeyCode keycode, bool pressed);
  void InjectMouseButton(int button, bool pressed);
  void InjectMousePosition(float x, float y);
  void InjectMouseMoved(float delta_x, float delta_y, bool apply_sensitivity);
  void InjectMouseScroll(float delta_x, float delta_y, bool apply_sensitivity);

 private:
  InputManager() = default;
  ~InputManager() = default;
  void OnKeyChanged(KeyCode keycode, bool pressed);
  void OnMouseButtonChanged(int button, bool pressed);
  void OnMousePositionChanged(float x, float y);
  void OnMouseMoved(float delta_x, float delta_y);
  void OnMouseScroll(float delta_x, float delta_y);
  void CheckResolutionChanged();
  void NotifyResolutionChanged();
  void OnWindowFocusChanged(bool focused);
  void UpdateSocketRuntimeSnapshot();
  void HandleSocketCommand(const SocketCommand& command);

  std::vector<std::unique_ptr<InputSource>> input_sources_;
  // Owned by input_sources_; kept typed for the source APIs.
  MouseScrollInputSource* mouse_scroll_input_source_ = nullptr;
  MouseInputSource* mouse_input_source_ = nullptr;
  KeyboardInputSource* keyboard_input_source_ = nullptr;
  std::unique_ptr<SocketInputSource> socket_input_source_;
  std::vector<std::unique_ptr<InputHandler>> input_handlers_;
  bool enable_keyboard_input_ = true;
  bool enable_mouse_input_ = true;
  bool is_focused_ = true;
  Il2CppRuntime* il2cpp_ = nullptr;
  std::string bundle_id_;
  int last_render_width_ = 0;
  int last_render_height_ = 0;
  uint32_t snapshot_tick_counter_ = 0;
  float base_scroll_sensitivity_ = 1.0f;
};

}  // namespace unideskinput
