#include "games/endfield/endfield_game.h"

#include <dlfcn.h>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

#include "input/input_manager.h"
#include "utils/assemble_utils.h"
#include "utils/log.h"
#include "utils/memory_utils.h"
#include "utils/task_utils.h"

namespace unideskinput {

using il2cpp::core::UnityEngine::RuntimePlatform;
using il2cpp::endfield::InputType;

namespace {

using Il2CppDomainGetFunc = void* (*)();
using Il2CppDomainGetAssembliesFunc = void** (*)(void* domain, size_t* size);
using Il2CppAssemblyGetImageFunc = void* (*)(void* assembly);
using Il2CppImageGetNameFunc = const char* (*)(void* image);
using Il2CppClassFromNameFunc = void* (*)(void* image, const char* ns, const char* name);
using Il2CppClassGetMethodFromNameFunc = void* (*)(void* klass, const char* name, int args_count);

bool ImageNameMatches(const char* actual, const char* expected) {
  if (actual == nullptr || expected == nullptr) {
    return false;
  }
  if (strcmp(actual, expected) == 0) {
    return true;
  }
  // Also accept matching without the trailing ".dll" suffix.
  const size_t expected_len = strlen(expected);
  if (expected_len > 4 && strcmp(expected + expected_len - 4, ".dll") == 0) {
    return strlen(actual) == expected_len - 4 &&
        strncmp(actual, expected, expected_len - 4) == 0;
  }
  return false;
}

void* ResolveIl2CppMethodPointer(const std::string& unity_path,
    const char* image_name, const char* ns, const char* class_name,
    const char* method_name, int args_count) {
  void* handle = dlopen(unity_path.c_str(), RTLD_NOLOAD | RTLD_LAZY);
  if (handle == nullptr) {
    handle = RTLD_DEFAULT;
  }

  auto domain_get = reinterpret_cast<Il2CppDomainGetFunc>(dlsym(handle, "il2cpp_domain_get"));
  auto get_assemblies = reinterpret_cast<Il2CppDomainGetAssembliesFunc>(dlsym(handle, "il2cpp_domain_get_assemblies"));
  auto assembly_get_image = reinterpret_cast<Il2CppAssemblyGetImageFunc>(dlsym(handle, "il2cpp_assembly_get_image"));
  auto image_get_name = reinterpret_cast<Il2CppImageGetNameFunc>(dlsym(handle, "il2cpp_image_get_name"));
  auto class_from_name = reinterpret_cast<Il2CppClassFromNameFunc>(dlsym(handle, "il2cpp_class_from_name"));
  auto get_method = reinterpret_cast<Il2CppClassGetMethodFromNameFunc>(dlsym(handle, "il2cpp_class_get_method_from_name"));

  if (domain_get == nullptr || get_assemblies == nullptr ||
      assembly_get_image == nullptr || image_get_name == nullptr ||
      class_from_name == nullptr || get_method == nullptr) {
    LogError("endfield: failed to resolve il2cpp runtime exports");
    return nullptr;
  }

  void* domain = domain_get();
  if (domain == nullptr) {
    return nullptr;
  }

  size_t assembly_count = 0;
  void** assemblies = get_assemblies(domain, &assembly_count);
  if (assemblies == nullptr) {
    return nullptr;
  }

  for (size_t i = 0; i < assembly_count; ++i) {
    void* image = assembly_get_image(assemblies[i]);
    if (image == nullptr) {
      continue;
    }
    const char* name = image_get_name(image);
    if (!ImageNameMatches(name, image_name)) {
      continue;
    }
    void* klass = class_from_name(image, ns, class_name);
    if (klass == nullptr) {
      return nullptr;
    }
    void* method = get_method(klass, method_name, args_count);
    if (method == nullptr) {
      return nullptr;
    }
    return *reinterpret_cast<void* const*>(method);
  }

  return nullptr;
}

int PatchIsMobileCalls(void* func, void* get_is_mobile, int max_instructions) {
  if (func == nullptr || get_is_mobile == nullptr) {
    return 0;
  }

  // MOV X0, #1
  uint8_t mov_x0_one[] = {0x20, 0x00, 0x80, 0xD2};

  uint32_t* cursor = reinterpret_cast<uint32_t*>(AssembleUtils::SkipIndirectCalls(func));
  uint32_t* end = cursor + max_instructions;
  int patched = 0;

  while (cursor < end) {
    int remaining = static_cast<int>(end - cursor);
    void* bl = AssembleUtils::FindFirstBL(cursor, get_is_mobile, remaining);
    if (bl == nullptr) {
      break;
    }
    MemoryUtils::WriteMemory(bl, mov_x0_one, sizeof(mov_x0_one));
    patched++;
    cursor = reinterpret_cast<uint32_t*>(bl) + 1;
  }

  return patched;
}

}  // namespace

EndfieldGame::EndfieldGame() {
  SetIl2CppRuntime(std::make_unique<EndfieldIl2CppRuntime>(GetUnityLibraryPath()));
  il2cpp_ = GetIl2CppRuntime<EndfieldIl2CppRuntime>();
}

bool EndfieldGame::MatchesBundleId(const char* bundle_id) {
  return strcmp(bundle_id, "com.hypergryph.endfield") == 0 ||
      strcmp(bundle_id, "com.gryphline.endfield.ios") == 0;
}

void EndfieldGame::InitializeInput() {
  InputConfiguration configuration;
  configuration.enable_input_system_input = true;
  configuration.enable_legacy_input = true;
  configuration.mouse_x_axis_name = "MouseAxis1";
  configuration.mouse_y_axis_name = "MouseAxis2";
  InputManager::GetInstance().Initialize(il2cpp_, configuration);
}

void EndfieldGame::InitializePCMode() {
  // Wait for DeviceInfo.Init() to be called, it will set the initial input type
  // to touch.
  auto condition = [this]() {
    return il2cpp_->DeviceInfo_GetInputType() == InputType::Touch;
  };

  auto callback = [this]() {
    il2cpp_->DeviceInfo_SetPlatform(RuntimePlatform::WindowsPlayer);
    il2cpp_->DeviceInfo_SetInputType(InputType::Keyboard);
    SetupGamepadInput();
    LogInfo("endfield: pc mode setup complete");
  };

  TaskUtils::WaitUntil(0.1f, condition, callback);
}

void EndfieldGame::SetupGamepadInput() {
  const std::string unity_path = GetUnityLibraryPath();
  void* get_is_mobile = ResolveIl2CppMethodPointer(
      unity_path, "Common.Beyond.dll", "Beyond", "DeviceInfo", "get_isMobile", 0);
  if (get_is_mobile == nullptr) {
    LogError("endfield: failed to resolve Beyond.DeviceInfo.get_isMobile");
    return;
  }
  get_is_mobile = AssembleUtils::SkipIndirectCalls(get_is_mobile);

  void* check_gamepad_key = ResolveIl2CppMethodPointer(
      unity_path, "Input.Beyond.dll", "Beyond.Input", "InputManager", "_CheckGamepadKeyCode", -1);
  void* get_trigger_value = ResolveIl2CppMethodPointer(
      unity_path, "Input.Beyond.dll", "Beyond.Input", "InputManager", "GetGamepadTriggerValue", -1);

  int patched_key = PatchIsMobileCalls(check_gamepad_key, get_is_mobile, 1024);
  int patched_trigger = PatchIsMobileCalls(get_trigger_value, get_is_mobile, 128);
  char msg[128];
  snprintf(msg, sizeof(msg),
      "endfield: patched gamepad isMobile checks (key=%d, trigger=%d)",
      patched_key, patched_trigger);
  LogInfo(msg);
}

}  // namespace unideskinput
