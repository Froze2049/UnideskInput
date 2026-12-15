#pragma once

#include <memory>

#include "games/azur_promilia/azur_promilia_page_manager.h"
#include "games/game.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class AzurPromiliaGame : public Game {
 public:
  AzurPromiliaGame();
  ~AzurPromiliaGame() = default;
  static bool MatchesBundleId(const char* bundle_id);
  void InitializeInput() override;
  void InitializePCMode() override;

 private:
  static void OnPagePreOpen(int status, void* varlist);
  static void OnPageClosed(int status, void* varlist);
  static void* GOLoader_Spawn(void* go_loader, void* asset_path, void* parent,
      bool default_active, int operation_module, int priority,
      bool instantiate_async, bool set_origin_anchored_position);
  static uint32_t GOLoader_SpawnAsync(void* go_loader, void* asset_path,
      void* callback, void* parent, bool default_active, int operation_module,
      int priority, bool instantiate_async, bool set_origin_anchored_position,
      bool load_prefab_sync, bool is_ui);
  void RefreshAOTBehaviorOnPlatform();
  void DisableResolutionChange();
  void WaitAssembliesAndSetup();
  void SetupFrameRate();
  void SetupDynamicAtlasPadding();
  void SetupCameraMovement();
  void SetupMouseDragAndScroll();
  void PatchGetAllFingersNoAlloc();
  void PatchGetFingerCount();
  void SetupSoulEssencePrefabPlatform();
  void SetupGachaShowAssets();
  void DisableStandbyDetector();
  void RegisterUIEvents();
  void SetupUISceneAssets();
  void* ToMobileAssetPath(void* asset_path);

  static AzurPromiliaGame* instance_;
  AzurPromiliaIl2CppRuntime* il2cpp_;
  std::unique_ptr<AzurPromiliaPageManager> page_manager_;
};

}  // namespace unideskinput
