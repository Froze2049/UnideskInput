#include "games/genshin/genshin_game.h"

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <unordered_map>

#include "games/genshin/genshin_legacy_input_handler.h"
#include "il2cpp/il2cpp_runtime.h"
#include "input/input_manager.h"
#include "utils/aarch64.h"
#include "utils/assemble_utils.h"
#include "utils/log.h"
#include "utils/memory_utils.h"
#include "utils/platform_utils.h"
#include "utils/task_utils.h"

using il2cpp::core::UnityEngine::RuntimePlatform;

namespace unideskinput {

namespace {

struct ProbeEntry {
  int64_t last_log_ms = 0;
  int log_count = 0;
};

void ProbeUnmatchedCaller(const char* api_name, void* addr, intptr_t base_addr) {
  if (addr == nullptr) {
    return;
  }

  const auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::steady_clock::now().time_since_epoch()).count();
  const uintptr_t key = reinterpret_cast<uintptr_t>(addr) ^
                        (api_name[0] == 'M' ? 0x1ULL : 0x2ULL);

  int log_count = 0;
  {
    static std::mutex mu;
    static std::unordered_map<uintptr_t, ProbeEntry> seen;
    std::lock_guard<std::mutex> lock(mu);
    auto& entry = seen[key];
    if (entry.log_count == 0) {
      entry.log_count = 1;
      entry.last_log_ms = now_ms;
      log_count = 1;
    } else if (entry.log_count < 30 && (now_ms - entry.last_log_ms) >= 3000) {
      entry.log_count++;
      entry.last_log_ms = now_ms;
      log_count = entry.log_count;
    } else {
      return;
    }
  }

  const intptr_t offset = reinterpret_cast<intptr_t>(addr) - base_addr;
  const uint32_t* p = reinterpret_cast<const uint32_t*>(addr);
  char buf[256];
  std::snprintf(
      buf, sizeof(buf),
      "genshin-probe[%s] #%d off=0x%tx inst=%08x %08x %08x %08x %08x %08x %08x %08x",
      api_name, log_count, offset,
      p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7]);
  LogInfo(buf);
}

bool MatchesLayoutManagerInitFunc(void* addr) {
  uint32_t* p = reinterpret_cast<uint32_t*>(addr);
  int matches = 0;
  for (int i = 0; i < 10; i++, p++) {
    uint32_t inst = *p;
    // CMP W0, #0xB
    if (inst == 0x71002C1F) {
      matches++;
    }
    // CMP W0, #0x19
    else if (inst == 0x7100641F) {
      matches++;
    }
    // CMP W0, #0x22
    else if (inst == 0x7100881F) {
      matches++;
    }
    // CMP W0, #0x23
    else if (inst == 0x71008C1F) {
      matches++;
    }
  }
  return matches == 4;
}

bool MatchesInputManagerInitFunc(void* addr) {
  uint32_t* p = reinterpret_cast<uint32_t*>(addr);
  int matches = 0;
  for (int i = 0; i < 10; i++, p++) {
    uint32_t inst = *p;
    // CMP W0, #0xB
    if (inst == 0x71002C1F) {
      matches++;
    }
    // CMP W0, #0x22
    else if (inst == 0x7100881F) {
      matches++;
    }
    // MOV X9, #0x602000000 (two instructions)
    else if (inst == 0xD2A04009) {
      matches++;
    }
    else if (inst == 0xF2C000C9) {
      matches++;
    }
  }
  return matches == 4;
}

// LayoutManager runtime mobile platform bitmask check (bits 8, 11, 35):
//   MOV W8, W0; MOV W9, #1; LSL X8, X9, X8; MOV X9, #0x900; MOVK X9, #0x8, LSL #32
bool MatchesLayoutManagerMobileMaskFunc(void* addr) {
  const uint32_t* p = reinterpret_cast<const uint32_t*>(addr);
  return p[0] == 0x2A0003E8 && p[1] == 0x52800029 && p[2] == 0x9AC82128 &&
         p[3] == 0xD2812009 && p[4] == 0xF2C00109;
}

// InputManager runtime mobile platform check during controller switch (bits 8, 11):
//   CMP W0, #0xB; MOV W8, #0x900; LSR W8, W8, W0; CSEL W8, WZR, W8, HI; AND W0, W8, #1
bool MatchesInputManagerIsMobileFunc(void* addr) {
  const uint32_t* p = reinterpret_cast<const uint32_t*>(addr);
  return p[0] == 0x71002C1F && p[1] == 0x52812008 && p[2] == 0x1AC02508 &&
         p[3] == 0x1A8883E8 && p[4] == 0x12000100;
}

// Settings UI platform switch (CMP #0xB, #0x19, #0x23, #0x22)
bool MatchesSettingsPlatformSwitchFunc(void* addr) {
  return MatchesLayoutManagerInitFunc(addr);
}

// Settings UI iPhone-only control option branch:
//   CMP W0, #0x8; B.NE ...; BL ...; MOV X19, X0; BL ...; CBZ W0, ...
bool MatchesSettingsIPhoneCheckFunc(void* addr) {
  const uint32_t* p = reinterpret_cast<const uint32_t*>(addr);
  return p[0] == 0x7100201F &&
         (p[1] & 0xFF00001F) == 0x54000001 &&
         (p[2] & 0xFC000000) == 0x94000000 &&
         p[3] == 0xAA0003F3 &&
         (p[4] & 0xFC000000) == 0x94000000 &&
         (p[5] & 0xFF00001F) == 0x34000000;
}

bool IsRuntimePCPlatformCaller(void* addr) {
  static void* layout_mobile_mask_caller = nullptr;
  static void* input_is_mobile_caller = nullptr;
  static void* settings_platform_caller = nullptr;
  static void* settings_iphone_caller = nullptr;

  if (addr != nullptr &&
      (addr == layout_mobile_mask_caller ||
       addr == input_is_mobile_caller ||
       addr == settings_platform_caller ||
       addr == settings_iphone_caller)) {
    return true;
  }

  if (layout_mobile_mask_caller == nullptr && MatchesLayoutManagerMobileMaskFunc(addr)) {
    layout_mobile_mask_caller = addr;
    LogInfo("genshin: matched LayoutManager runtime mobile check");
    return true;
  }
  if (input_is_mobile_caller == nullptr && MatchesInputManagerIsMobileFunc(addr)) {
    input_is_mobile_caller = addr;
    LogInfo("genshin: matched InputManager runtime mobile check");
    return true;
  }
  if (settings_platform_caller == nullptr && MatchesSettingsPlatformSwitchFunc(addr)) {
    settings_platform_caller = addr;
    LogInfo("genshin: matched Settings platform switch");
    return true;
  }
  if (settings_iphone_caller == nullptr && MatchesSettingsIPhoneCheckFunc(addr)) {
    settings_iphone_caller = addr;
    LogInfo("genshin: matched Settings iPhone check");
    return true;
  }

  return false;
}

}  // namespace

GenshinGame* GenshinGame::instance_ = nullptr;

GenshinGame::GenshinGame() {
  SetIsHoyoGame(true);
  SetStartupDelay(0.0f);
  SetIl2CppRuntime(std::make_unique<GenshinIl2CppRuntime>(GetUnityLibraryPath()));
  il2cpp_ = GetIl2CppRuntime<GenshinIl2CppRuntime>();
  instance_ = this;
}

bool GenshinGame::MatchesBundleId(const char* bundle_id) {
  return strcmp(bundle_id, "com.miHoYo.Yuanshen") == 0 ||
      strcmp(bundle_id, "com.miHoYo.GenshinImpact") == 0;
}

void GenshinGame::InitializeInput() {
  InputConfiguration configuration;
  configuration.enable_input_system_input = false;
  configuration.enable_legacy_input = false;
  configuration.base_scroll_sensitivity = 0.1f;
  InputManager::GetInstance().Initialize(il2cpp_, configuration);
  InputManager::GetInstance().AddInputHandler(
      std::make_unique<GenshinLegacyInputHandler>(il2cpp_));
  InputManager::GetInstance().AddInputHandler(
      std::make_unique<MouseToTouchInputHandler>(il2cpp_, GetTouchCallers()));
}

void GenshinGame::InitializePCMode() {
  SetupLayoutVersion();
  SetupInputDeviceType();
  SetupRewiredKeyboard();
  SetupRewiredMouse();
  CheckIsShowUnityView();
  LogInfo("genshin: pc mode setup complete");
}

void GenshinGame::SetupLayoutVersion() {
  void* func = il2cpp_->GetMethodPointer_Miscs_GetApplicationPlatform();
  if (func != nullptr) {
    AssembleUtils::Redirect(func, reinterpret_cast<void*>(&Miscs_GetApplicationPlatform));
  }
}

int GenshinGame::Miscs_GetApplicationPlatform() {
  void* addr = __builtin_return_address(0);
  const bool matched = instance_ != nullptr && instance_->IsLayoutManagerInitFunc(addr);
  if (!matched && instance_ != nullptr && instance_->il2cpp_ != nullptr) {
    ProbeUnmatchedCaller("Miscs", addr, instance_->il2cpp_->GetBaseAddress());
  }
  if (matched) {
    return static_cast<int>(RuntimePlatform::WindowsPlayer);
  } else {
    return static_cast<int>(RuntimePlatform::IPhonePlayer);
  }
}

void GenshinGame::SetupInputDeviceType() {
  // Application.get_platform() is only two instructions (MOV X0, #8; RET), so
  // the three-instruction trampoline would overwrite the next function. Reuse
  // Application.get_isMobilePlatform() as the landing area instead.
  void* get_platform = il2cpp_->GetMethodPointer_UnityEngine_Application_GetPlatform();
  if (get_platform == nullptr) {
    return;
  }

  void* is_mobile_platform = il2cpp_->GetMethodPointer_UnityEngine_Application_GetIsMobilePlatform();
  if (is_mobile_platform == nullptr) {
    return;
  }

  // Step 1: Use two instructions to make Application.get_isMobilePlatform()
  // always return false.
  uint8_t return_false[] = {0x00, 0x00, 0x80, 0xD2, 0xC0, 0x03, 0x5F, 0xD6};
  MemoryUtils::WriteMemory(is_mobile_platform, return_false, sizeof(return_false));

  // Step 2: Place the trampoline right after those two instructions.
  void* trampoline = reinterpret_cast<void*>(reinterpret_cast<intptr_t>(is_mobile_platform) + 8);
  AssembleUtils::Redirect(trampoline, reinterpret_cast<void*>(&Application_GetPlatform));

  // Step 3: Patch Application.get_platform() with a single B to the trampoline.
  uint32_t b_jump = aarch64::BuildB(get_platform, trampoline);
  MemoryUtils::WriteMemory(get_platform, reinterpret_cast<uint8_t*>(&b_jump), sizeof(b_jump));
}

int GenshinGame::Application_GetPlatform() {
  void* addr = __builtin_return_address(0);
  const bool matched =
      (instance_ != nullptr && instance_->IsInputManagerInitFunc(addr)) ||
      IsRuntimePCPlatformCaller(addr);
  if (!matched && instance_ != nullptr && instance_->il2cpp_ != nullptr) {
    ProbeUnmatchedCaller("App", addr, instance_->il2cpp_->GetBaseAddress());
  }
  if (matched) {
    return static_cast<int>(RuntimePlatform::WindowsPlayer);
  } else {
    return static_cast<int>(RuntimePlatform::IPhonePlayer);
  }
}

void GenshinGame::SetupRewiredKeyboard() {
  void* func = il2cpp_->GetMethodPointer_ConfigVars_GetPlatformVar_disableKeyboard();
  if (func == nullptr) {
    LogError("genshin: cannot find ConfigVars.GetPlatformVar_disableKeyboard()");
    return;
  }

  uint8_t instruction[] = {0x00, 0x00, 0x80, 0xD2, 0xC0, 0x03, 0x5F, 0xD6};  // return false
  MemoryUtils::WriteMemory(func, instruction, sizeof(instruction));
}

void GenshinGame::SetupRewiredMouse() {
  void* func = il2cpp_->GetMethodPointer_ConfigVars_GetPlatformVar_disableMouse();
  if (func == nullptr) {
    LogError("genshin: cannot find ConfigVars.GetPlatformVar_disableMouse()");
    return;
  }

  uint8_t instruction[] = {0x00, 0x00, 0x80, 0xD2, 0xC0, 0x03, 0x5F, 0xD6};  // return false
  MemoryUtils::WriteMemory(func, instruction, sizeof(instruction));
}

void GenshinGame::CheckIsShowUnityView() {
  TaskUtils::RunRepeatedTask("check_unity_view", 1.0f, []() {
    bool is_show_unity_view = PlatformUtils::IsUnityViewInUIWindow();
    InputManager::GetInstance().SetMouseInputEnable(is_show_unity_view);
  });
}

std::vector<TouchCallerInfo> GenshinGame::GetTouchCallers() {
  std::vector<TouchCallerInfo> callers;
  void* easy_touch_update = il2cpp_->GetMethodPointer_EasyTouch_Update();
  if (easy_touch_update != nullptr) {
    callers.push_back({reinterpret_cast<intptr_t>(easy_touch_update), 512, 0});
  } else {
    LogError("genshin: cannot find EasyTouch.Update()");
  }
  return callers;
}

bool GenshinGame::IsLayoutManagerInitFunc(void* addr) {
  if (layout_manager_init_func_ == nullptr) {
    if (MatchesLayoutManagerInitFunc(addr)) {
      layout_manager_init_func_ = addr;
      LogInfo("genshin: found caller address inside LayoutManager.Init()");
    }
  }
  return addr == layout_manager_init_func_;
}

bool GenshinGame::IsInputManagerInitFunc(void* addr) {
  if (input_manager_init_func_ == nullptr) {
    if (MatchesInputManagerInitFunc(addr)) {
      input_manager_init_func_ = addr;
      LogInfo("genshin: found caller address inside InputManager.Init()");
    }
  }
  return addr == input_manager_init_func_;
}

}  // namespace unideskinput
