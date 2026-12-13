#include "games/azur_promilia/pages/page_soul_essence_upgrade.h"
#include "il2cpp/il2cpp_runtime.h"
#include "utils/task_utils.h"

using il2cpp::core::UnityEngine::Vector2;
using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

namespace {

constexpr const char* kCheckInfoModuleTask = "check_info_module";
constexpr const char* kCheckLevelUpModuleTask = "check_level_up_module";
constexpr const char* kCheckStarUpModuleTask = "check_star_up_module";

}  // namespace

PageSoulEssenceUpgrade::PageSoulEssenceUpgrade(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageSoulEssenceUpgrade::OnPreOpen(void* page) {
  if (page == nullptr) {
    return;
  }
  void* game_object = il2cpp_->Page_GetGameObject(page);
  if (game_object == nullptr) {
    return;
  }
  void* transform = il2cpp_->UnityEngine_GameObject_GetTransform(game_object);
  if (transform == nullptr) {
    return;
  }

  void* CardRoot = il2cpp_->UnityEngine_Transform_Find(transform, "pageSoulEssenceCardTemple/CardRoot");
  if (CardRoot != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(CardRoot, Vector3{1.0f, 1.0f, 1.0f});
  }

  void* rightInfoNode = il2cpp_->UnityEngine_Transform_Find(transform, "pageSoulEssenceCardTemple/board/content/Board/rightInfoNode");
  if (rightInfoNode != nullptr) {
    TaskUtils::RunRepeatedTask(kCheckInfoModuleTask, 0.1f, [this, rightInfoNode]() {
      void* ModuleSoulEssenceInfo = il2cpp_->UnityEngine_Transform_Find(rightInfoNode, "ModuleSoulEssenceInfo");
      if (ModuleSoulEssenceInfo != nullptr) {
        SetupModuleInfo(ModuleSoulEssenceInfo);
        TaskUtils::CancelTask(kCheckInfoModuleTask);
      }
    });

    TaskUtils::RunRepeatedTask(kCheckLevelUpModuleTask, 0.1f, [this, rightInfoNode]() {
      void* ModuleSoulEssenceLevelUp = il2cpp_->UnityEngine_Transform_Find(rightInfoNode, "ModuleSoulEssenceLevelUp");
      if (ModuleSoulEssenceLevelUp != nullptr) {
        SetupModuleLevelUp(ModuleSoulEssenceLevelUp);
        TaskUtils::CancelTask(kCheckLevelUpModuleTask);
      }
    });

    TaskUtils::RunRepeatedTask(kCheckStarUpModuleTask, 0.1f, [this, rightInfoNode]() {
      void* ModuleSoulEssenceStarUp = il2cpp_->UnityEngine_Transform_Find(rightInfoNode, "ModuleSoulEssenceStarUp");
      if (ModuleSoulEssenceStarUp != nullptr) {
        SetupModuleStarUp(ModuleSoulEssenceStarUp);
        TaskUtils::CancelTask(kCheckStarUpModuleTask);
      }
    });
  }
}

void PageSoulEssenceUpgrade::OnClosed() {
  TaskUtils::CancelTask(kCheckInfoModuleTask);
  TaskUtils::CancelTask(kCheckLevelUpModuleTask);
  TaskUtils::CancelTask(kCheckStarUpModuleTask);
}

void PageSoulEssenceUpgrade::SetupModuleInfo(void* transform) {
  if (transform == nullptr) {
    return;
  }
  void* bg = il2cpp_->UnityEngine_Transform_Find(transform, "bg/bg (1)");
  if (bg != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(bg, Vector2{170.0f, 0.0f});
  }
  void* baseInfo = il2cpp_->UnityEngine_Transform_Find(transform, "baseInfo");
  if (baseInfo != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(baseInfo, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(baseInfo, Vector2{-352.0f, 445.0f});
  }
  void* bottom = il2cpp_->UnityEngine_Transform_Find(transform, "bottom");
  if (bottom != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(bottom, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(bottom, Vector2{-400.0f, 120.0f});
  }
}

void PageSoulEssenceUpgrade::SetupModuleLevelUp(void* transform) {
  if (transform == nullptr) {
    return;
  }
  void* bg = il2cpp_->UnityEngine_Transform_Find(transform, "bg/bg (1)");
  if (bg != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(bg, Vector2{-240.0f, 0.0f});
  }
  void* board = il2cpp_->UnityEngine_Transform_Find(transform, "board");
  if (board == nullptr) {
    return;
  }
  void* infoPart = il2cpp_->UnityEngine_Transform_Find(board, "infoPart");
  if (infoPart != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(infoPart, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(infoPart, Vector2{-354.0f, 176.0f});
  }
  void* maxPart = il2cpp_->UnityEngine_Transform_Find(board, "maxPart");
  if (maxPart != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(maxPart);
    position.x -= 72.5f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(maxPart, position);
  }
  void* lockPart = il2cpp_->UnityEngine_Transform_Find(board, "lockPart");
  if (lockPart != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(lockPart);
    position.x -= 72.5f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(lockPart, position);
  }
  void* upgradePart = il2cpp_->UnityEngine_Transform_Find(board, "upgradePart");
  if (upgradePart != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(upgradePart, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(upgradePart, Vector2{-362.0f, -402.0f});
  }
}

void PageSoulEssenceUpgrade::SetupModuleStarUp(void* transform) {
  if (transform == nullptr) {
    return;
  }
  void* bg = il2cpp_->UnityEngine_Transform_Find(transform, "bg/bg");
  if (bg != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(bg, Vector2{-240.0f, 0.0f});
  }
  void* board = il2cpp_->UnityEngine_Transform_Find(transform, "board");
  if (board != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(board, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(board, Vector2{-352.0f, 0.0f});
  }
}

}  // namespace unideskinput::azur_promilia
