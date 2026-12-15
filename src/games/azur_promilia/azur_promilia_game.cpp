#include "games/azur_promilia/azur_promilia_game.h"

#include <cstdint>
#include <cstring>
#include <string>

#include "il2cpp/azur_promilia_runtime.h"
#include "input/input_manager.h"
#include "utils/aarch64.h"
#include "utils/assemble_utils.h"
#include "utils/log.h"
#include "utils/memory_utils.h"
#include "utils/task_utils.h"
#include "utils/unity_utils.h"

using il2cpp::azur_promilia::EPlatform;
using il2cpp::azur_promilia::EUIStatus;

namespace unideskinput {

AzurPromiliaGame* AzurPromiliaGame::instance_ = nullptr;

AzurPromiliaGame::AzurPromiliaGame() {
  SetStartupDelay(0.0f);
  SetIl2CppRuntime(
      std::make_unique<AzurPromiliaIl2CppRuntime>(GetUnityLibraryPath()));
  il2cpp_ = GetIl2CppRuntime<AzurPromiliaIl2CppRuntime>();
  page_manager_ = std::make_unique<AzurPromiliaPageManager>(il2cpp_);
  instance_ = this;
}

bool AzurPromiliaGame::MatchesBundleId(const char* bundle_id) {
  return strcmp(bundle_id, "com.manjuu.promilia.ios") == 0 ||
      strcmp(bundle_id, "com.jimi.azurpromilia") == 0 ||
      strcmp(bundle_id, "com.nexon.azurpromilia") == 0 ||
      strcmp(bundle_id, "com.Yostar.AzurpromiliaJP") == 0;
}

void AzurPromiliaGame::InitializeInput() {
  bool has_keyboard = true;
  while (has_keyboard) {
    void* keyboard = il2cpp_->UnityEngine_InputSystem_GetDevice("Keyboard");
    if (keyboard != nullptr) {
      il2cpp_->UnityEngine_InputSystem_RemoveDevice(keyboard);
      LogInfo("azur_promilia: existing keyboard instance removed");
    } else {
      has_keyboard = false;
    }
  }

  InputConfiguration configuration;
  configuration.enable_input_system_input = true;
  configuration.enable_legacy_input = true;
  configuration.resolution_may_change = true;
  InputManager::GetInstance().Initialize(il2cpp_, configuration);
}

void AzurPromiliaGame::InitializePCMode() {
  il2cpp_->RuntimeConfigurationManager_SetClientUiPlatformPc();
  RefreshAOTBehaviorOnPlatform();
  DisableResolutionChange();
  WaitAssembliesAndSetup();
}

void AzurPromiliaGame::RefreshAOTBehaviorOnPlatform() {
  auto condition = [this]() {
    return il2cpp_->UnityEngine_GameObject_Find_UIRoot() != nullptr;
  };

  auto callback = [this]() {
    void* ui_root = il2cpp_->UnityEngine_GameObject_Find_UIRoot();
    void* type = il2cpp_->AOTBehaviorOnPlatform_GetType();
    void* bev = il2cpp_->UnityEngine_GameObject_GetComponent(ui_root, type);
    if (bev != nullptr) {
      il2cpp_->AOTBehaviorOnPlatform_SetPlatform(EPlatform::Standalone);
      il2cpp_->AOTBehaviorOnPlatform_Execute(bev);
      LogInfo("azur_promilia: AOTBehaviorOnPlatform refreshed");
    } else {
      LogError("azur_promilia: cannot get AOTBehaviorOnPlatform from UI Root");
    }
  };

  TaskUtils::WaitUntil(1.0f, condition, callback);
}

void AzurPromiliaGame::DisableResolutionChange() {
  void* func = il2cpp_->GetMethodPointer_UnityEngine_Screen_SetResolution();
  if (func == nullptr) {
    return;
  }
  uint8_t instruction[] = {0xC0, 0x03, 0x5F, 0xD6};  // RET
  MemoryUtils::WriteMemory(func, instruction, sizeof(instruction));
}

void AzurPromiliaGame::WaitAssembliesAndSetup() {
  auto condition = [this]() {
    return il2cpp_->InputManager_GetType() != nullptr;
  };

  auto callback = [this]() {
    SetupFrameRate();
    SetupDynamicAtlasPadding();
    SetupCameraMovement();
    SetupMouseDragAndScroll();
    SetupSoulEssencePrefabPlatform();
    SetupGachaShowAssets();
    DisableStandbyDetector();
    RegisterUIEvents();
    SetupUISceneAssets();
    LogInfo("azur_promilia: pc mode setup complete");
  };

  TaskUtils::WaitUntil(0.1f, condition, callback);
}

void AzurPromiliaGame::SetupFrameRate() {
  void* func = il2cpp_->GetMethodPointer_DeviceQualityValueHandler_HandleTargetFrameRate();
  if (func == nullptr) {
    return;
  }
  void* target = il2cpp_->GetMethodPointer_AppConfigManager_GetIsMobilePlatform();
  if (target == nullptr) {
    return;
  }
  void* bl = AssembleUtils::FindFirstBL(func, target, 100);
  if (bl != nullptr) {
    uint8_t instruction[] = {0x00, 0x00, 0x80, 0xD2};  // MOV X0, #0
    MemoryUtils::WriteMemory(bl, instruction, sizeof(instruction));

    void* next = reinterpret_cast<void*>(reinterpret_cast<uint32_t*>(bl) + 1);
    void* bl2 = AssembleUtils::FindFirstBL(next, target, 100);
    if (bl2 != nullptr) {
      MemoryUtils::WriteMemory(bl2, instruction, sizeof(instruction));
    }
  } else {
    LogError("azur_promilia: cannot find AppConfigManager.IsMobilePlatform in DeviceQualityValueHandler.HandleTargetFrameRate()");
  }
}

void AzurPromiliaGame::SetupDynamicAtlasPadding() {
  void* func = il2cpp_->GetMethodPointer_DynamicAtlasManager_Initialize();
  if (func == nullptr) {
    return;
  }
  void* target = il2cpp_->GetMethodPointer_AppConfigManager_GetIsMobilePlatformForUI();
  if (target == nullptr) {
    return;
  }
  void* bl = AssembleUtils::FindFirstBL(func, target, 128);
  if (bl == nullptr) {
    LogError("azur_promilia: cannot find AppConfigManager.IsMobilePlatformForUI in DynamicAtlasManager.Initialize()");
    return;
  }
  uint8_t instruction[] = {0x20, 0x00, 0x80, 0xD2};  // MOV X0, #1
  MemoryUtils::WriteMemory(bl, instruction, sizeof(instruction));
}

void AzurPromiliaGame::SetupCameraMovement() {
  void* func = il2cpp_->GetMethodPointer_VirtualCameraInputProvider_InitTouch();
  if (func == nullptr) {
    return;
  }
  void* target = il2cpp_->GetMethodPointer_UnityEngine_Application_GetIsMobilePlatform();
  if (target == nullptr) {
    return;
  }
  void* bl = AssembleUtils::FindFirstBL(func, target, 256);
  if (bl != nullptr) {
    uint8_t instruction[] = {0x00, 0x00, 0x80, 0xD2};  // MOV X0, #0
    MemoryUtils::WriteMemory(bl, instruction, sizeof(instruction));

    void* next = reinterpret_cast<void*>(reinterpret_cast<uint32_t*>(bl) + 1);
    void* bl2 = AssembleUtils::FindFirstBL(next, target, 256);
    if (bl2 != nullptr) {
      MemoryUtils::WriteMemory(bl2, instruction, sizeof(instruction));
    }
  } else {
    LogError("azur_promilia: cannot find Application.isMobilePlatform in VirtualCameraInputProvider.InitTouch()");
  }
}

void AzurPromiliaGame::SetupMouseDragAndScroll() {
  PatchGetAllFingersNoAlloc();
  PatchGetFingerCount();
}

void AzurPromiliaGame::PatchGetAllFingersNoAlloc() {
  void* func = il2cpp_->GetMethodPointer_FingerCenter_GetAllFingersNoAlloc();
  if (func == nullptr) {
    return;
  }
  void* target = il2cpp_->GetMethodPointer_InputManager_GetIsEnableGamePad();
  if (target == nullptr) {
    return;
  }
  void* bl = AssembleUtils::FindFirstBL(func, target, 100);
  if (bl != nullptr) {
    uint8_t instruction[] = {0x20, 0x00, 0x80, 0xD2};  // MOV X0, #1
    MemoryUtils::WriteMemory(bl, instruction, sizeof(instruction));

    void* next = reinterpret_cast<void*>(reinterpret_cast<uint32_t*>(bl) + 1);
    void* bl2 = AssembleUtils::FindFirstBL(next, target, 100);
    if (bl2 != nullptr) {
      MemoryUtils::WriteMemory(bl2, instruction, sizeof(instruction));
    }
  } else {
    LogInfo("azur_promilia: cannot find InputManager.IsEnableGamePad in FingerCenter.GetAllFingersNoAlloc(), try alternative solution");

    uint32_t* p = reinterpret_cast<uint32_t*>(func);
    p++;
    while (!aarch64::IsStpPreIndex(*p)) {
      // MOV X0, #0; BL IsEnableGamePad
      if (*p == 0xD2800000 && aarch64::IsBl(*(p + 1))) {
        uint8_t instruction[] = {0x20, 0x00, 0x80, 0xD2};  // MOV X0, #1
        MemoryUtils::WriteMemory(p + 1, instruction, sizeof(instruction));
      }
      p++;
    }
  }
}

void AzurPromiliaGame::PatchGetFingerCount() {
  void* func = il2cpp_->GetMethodPointer_FingerCenter_GetFingerCount();
  if (func == nullptr) {
    return;
  }
  void* target = il2cpp_->GetMethodPointer_InputManager_GetIsEnableGamePad();
  if (target == nullptr) {
    return;
  }
  void* bl = AssembleUtils::FindFirstBL(func, target, 100);
  if (bl != nullptr) {
    uint8_t instruction[] = {0x20, 0x00, 0x80, 0xD2};  // MOV X0, #1
    MemoryUtils::WriteMemory(bl, instruction, sizeof(instruction));

    void* next = reinterpret_cast<void*>(reinterpret_cast<uint32_t*>(bl) + 1);
    void* bl2 = AssembleUtils::FindFirstBL(next, target, 100);
    if (bl2 != nullptr) {
      MemoryUtils::WriteMemory(bl2, instruction, sizeof(instruction));
    }
  } else {
    LogInfo("azur_promilia: cannot find InputManager.IsEnableGamePad in FingerCenter.GetFingerCount(), try alternative solution");

    uint32_t* p = reinterpret_cast<uint32_t*>(func);
    p++;
    while (!aarch64::IsStpPreIndex(*p)) {
      // MOV X0, #0; BL IsEnableGamePad
      if (*p == 0xD2800000 && aarch64::IsBl(*(p + 1))) {
        uint8_t instruction[] = {0x20, 0x00, 0x80, 0xD2};  // MOV X0, #1
        MemoryUtils::WriteMemory(p + 1, instruction, sizeof(instruction));
      }
      p++;
    }
  }
}

void AzurPromiliaGame::SetupSoulEssencePrefabPlatform() {
  void* func = il2cpp_->GetMethodPointer_SoulEssenceMovieHelper_SetSoulEssencePrefabPlatformStyle();
  if (func == nullptr) {
    return;
  }

  uint32_t* p = reinterpret_cast<uint32_t*>(func);
  for (int i = 0; i < 10; i++) {
    // Change MOV X21, X1 to MOV X21, #1
    // X1 is bMobile, it should always be 'true'.
    if (*p == 0xAA0103F5) {
      uint8_t instruction[] = {0x35, 0x00, 0x80, 0xD2};
      MemoryUtils::WriteMemory(p, instruction, sizeof(instruction));
      break;
    }
    p++;
  }
}

void AzurPromiliaGame::SetupGachaShowAssets() {
  void* func = il2cpp_->GetMethodPointer_PageGachaShow_OnPreOpenGacha();
  if (func == nullptr) {
    return;
  }
  void* target = il2cpp_->GetMethodPointer_AppConfigManager_GetIsMobilePlatformForUI();
  if (target == nullptr) {
    return;
  }
  void* bl = AssembleUtils::FindFirstBL(func, target, 800);
  if (bl != nullptr) {
    uint8_t instruction[] = {0x20, 0x00, 0x80, 0xD2};  // MOV X0, #1
    MemoryUtils::WriteMemory(bl, instruction, sizeof(instruction));

    void* next = reinterpret_cast<void*>(reinterpret_cast<uint32_t*>(bl) + 1);
    void* bl2 = AssembleUtils::FindFirstBL(next, target, 100);
    if (bl2 != nullptr) {
      MemoryUtils::WriteMemory(bl2, instruction, sizeof(instruction));
    }
  } else {
    LogError("azur_promilia: cannot find AppConfigManager.IsMobilePlatformForUI in PageGachaShow.OnPreOpenGacha()");
  }
}

void AzurPromiliaGame::DisableStandbyDetector() {
  void* func = il2cpp_->GetMethodPointer_StandbyInputDetector_HasRecentInput();
  if (func == nullptr) {
    return;
  }
  uint8_t instruction[] = {0x20, 0x00, 0x80, 0xD2, 0xC0, 0x03, 0x5F, 0xD6};  // return true
  MemoryUtils::WriteMemory(func, instruction, sizeof(instruction));
}

void AzurPromiliaGame::RegisterUIEvents() {
  TaskUtils::RunDelayed(1.0f, [this]() {
    il2cpp_->UIManager_RegisterEvent(EUIStatus::PreOpen, reinterpret_cast<void*>(&AzurPromiliaGame::OnPagePreOpen));
    il2cpp_->UIManager_RegisterEvent(EUIStatus::Closed, reinterpret_cast<void*>(&AzurPromiliaGame::OnPageClosed));
  });
}

void AzurPromiliaGame::OnPagePreOpen(int status, void* varlist) {
  if (instance_ == nullptr) {
    return;
  }

  void* raw_page_name = instance_->il2cpp_->VarList_GetString(varlist, 0);
  const std::string page_name = UnityUtils::StringToUtf8(instance_->il2cpp_, raw_page_name);
  instance_->page_manager_->OnPagePreOpen(page_name, raw_page_name);
}

void AzurPromiliaGame::OnPageClosed(int status, void* varlist) {
  if (instance_ == nullptr) {
    return;
  }

  void* raw_page_name = instance_->il2cpp_->VarList_GetString(varlist, 0);
  const std::string page_name = UnityUtils::StringToUtf8(instance_->il2cpp_, raw_page_name);
  instance_->page_manager_->OnPageClosed(page_name);
}

namespace {

using GOLoaderSpawnFn = void* (*)(void*, void*, void*, bool, int, int, bool, bool);
using GOLoaderSpawnAsyncFn = uint32_t (*)(void*, void*, void*, void*, bool, int, int, bool, bool, bool, bool);

UDI_GENERATE_STUB(GOLoader_Spawn_Original);
UDI_GENERATE_STUB(GOLoader_SpawnAsync_Original);

constexpr const char* kPathComponentStandalone = "UIScene/Standlone/";
constexpr const char* kPathComponentMobile = "UIScene/Mobile/";

}  // namespace

void AzurPromiliaGame::SetupUISceneAssets() {
  void* spawn = il2cpp_->GetMethodPointer_GOLoader_Spawn();
  if (spawn == nullptr) {
    LogError("azur_promilia: GOLoader.Spawn method not found");
    return;
  }

  void* spawn_async = il2cpp_->GetMethodPointer_GOLoader_SpawnAsync();
  if (spawn_async == nullptr) {
    LogError("azur_promilia: GOLoader.SpawnAsync method not found");
    return;
  }

  AssembleUtils::Hook(
      spawn, reinterpret_cast<void*>(&AzurPromiliaGame::GOLoader_Spawn),
      reinterpret_cast<void*>(&GOLoader_Spawn_Original));
  AssembleUtils::Hook(
      spawn_async, reinterpret_cast<void*>(&AzurPromiliaGame::GOLoader_SpawnAsync),
      reinterpret_cast<void*>(&GOLoader_SpawnAsync_Original));
}

void* AzurPromiliaGame::GOLoader_Spawn(void* go_loader, void* asset_path,
    void* parent, bool default_active, int operation_module, int priority,
    bool instantiate_async, bool set_origin_anchored_position) {

  if (instance_ != nullptr) {
    asset_path = instance_->ToMobileAssetPath(asset_path);
  }

  return reinterpret_cast<GOLoaderSpawnFn>(&GOLoader_Spawn_Original)(
      go_loader, asset_path, parent, default_active, operation_module, priority,
      instantiate_async, set_origin_anchored_position);
}

uint32_t AzurPromiliaGame::GOLoader_SpawnAsync(void* go_loader, void* asset_path,
    void* callback, void* parent, bool default_active, int operation_module,
    int priority, bool instantiate_async, bool set_origin_anchored_position,
    bool load_prefab_sync, bool is_ui) {

  if (instance_ != nullptr) {
    asset_path = instance_->ToMobileAssetPath(asset_path);
  }

  return reinterpret_cast<GOLoaderSpawnAsyncFn>(&GOLoader_SpawnAsync_Original)(
      go_loader, asset_path, callback, parent, default_active, operation_module,
      priority, instantiate_async, set_origin_anchored_position, load_prefab_sync, is_ui);
}

void* AzurPromiliaGame::ToMobileAssetPath(void* asset_path) {
  if (UnityUtils::StringContainsAscii(il2cpp_, asset_path, kPathComponentStandalone)) {
    return il2cpp_->System_String_Replace(asset_path,
        il2cpp_->Il2CppString_New(kPathComponentStandalone),
        il2cpp_->Il2CppString_New(kPathComponentMobile));
  }
  return asset_path;
}

}  // namespace unideskinput
