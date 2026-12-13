#include "games/azur_promilia/pages/page_battle_pass_main.h"
#include "il2cpp/il2cpp_runtime.h"
#include "utils/task_utils.h"

using il2cpp::core::UnityEngine::Vector2;
using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

namespace {

constexpr const char* kCheckRewardModuleTask = "check_reward_module";
constexpr const char* kCheckTaskModuleTask = "check_task_module";

}  // namespace

PageBattlePassMain::PageBattlePassMain(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageBattlePassMain::OnPreOpen(void* page) {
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
  void* safeContent = il2cpp_->UnityEngine_Transform_Find(transform, "board/safeContent");
  if (safeContent == nullptr) {
    return;
  }

  TaskUtils::RunRepeatedTask(kCheckRewardModuleTask, 0.1f, [this, safeContent]() {
    void* ModuleReward = il2cpp_->UnityEngine_Transform_Find(safeContent, "ModuleReward");
    if (ModuleReward != nullptr && il2cpp_->UnityEngine_Transform_GetChildCount(ModuleReward) > 0) {
      SetupModuleReward(ModuleReward);
      TaskUtils::CancelTask(kCheckRewardModuleTask);
    }
  });

  TaskUtils::RunRepeatedTask(kCheckTaskModuleTask, 0.1f, [this, safeContent]() {
    void* ModuleTask = il2cpp_->UnityEngine_Transform_Find(safeContent, "ModuleTask");
    if (ModuleTask != nullptr && il2cpp_->UnityEngine_Transform_GetChildCount(ModuleTask) > 0) {
      SetupModuleTask(ModuleTask);
      TaskUtils::CancelTask(kCheckTaskModuleTask);
    }
  });

  SetupOthers(safeContent);
}

void PageBattlePassMain::OnClosed() {
  TaskUtils::CancelTask(kCheckRewardModuleTask);
  TaskUtils::CancelTask(kCheckTaskModuleTask);
}

void PageBattlePassMain::SetupModuleReward(void* transform) {
  if (transform == nullptr) {
    return;
  }

  void* rewardInfos = il2cpp_->UnityEngine_Transform_Find(transform, "content/offsetReward/rewardInfos");
  if (rewardInfos != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(rewardInfos, Vector2{625.0f, -255.0f});

    TaskUtils::RunDelayed(0.2f, [this, rewardInfos](){
      void* rewardTableView = il2cpp_->UnityEngine_Transform_Find(rewardInfos, "rewardTableView");
      if (rewardTableView != nullptr) {
        Vector2 size_delta = il2cpp_->UnityEngine_RectTransform_GetSizeDelta(rewardTableView);
        size_delta.x = -180.0f;
        il2cpp_->UnityEngine_RectTransform_SetSizeDelta(rewardTableView, size_delta);

        void* game_object = il2cpp_->UnityEngine_Component_GetGameObject(rewardTableView);
        void* type = il2cpp_->LScrollRect_GetType();
        void* scroll_rect = il2cpp_->UnityEngine_GameObject_GetComponent(game_object, type);
        if (scroll_rect != nullptr) {
          il2cpp_->LScrollRect_SetNeedRefresh(scroll_rect, true);
        }
      }
    });

    void* constReward = il2cpp_->UnityEngine_Transform_Find(rewardInfos, "constReward");
    if (constReward != nullptr) {
      Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(constReward);
      position.x = 50.0f;
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(constReward, position);
    }
  }

  void* btns = il2cpp_->UnityEngine_Transform_Find(transform, "content/offsetBtns/btns");
  if (btns != nullptr) {
      Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(btns);
      position.y = -400.0f;
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(btns, position);
  }
}

void PageBattlePassMain::SetupModuleTask(void* transform) {
  if (transform == nullptr) {
    return;
  }

  void* infos = il2cpp_->UnityEngine_Transform_Find(transform, "content/offset_infos/infos");
  if (infos != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(infos, Vector2{666.0f, -280.0f});

    void* taskTableView = il2cpp_->UnityEngine_Transform_Find(infos, "taskList/taskTableView");
    if (taskTableView != nullptr) {
      Vector2 size_delta = il2cpp_->UnityEngine_RectTransform_GetSizeDelta(taskTableView);
      size_delta.x += 143.3f;
      il2cpp_->UnityEngine_RectTransform_SetSizeDelta(taskTableView, size_delta);
      Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(taskTableView);
      position.x += 143.3f / 2;
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(taskTableView, position);

      void* game_object = il2cpp_->UnityEngine_Component_GetGameObject(taskTableView);
      void* type = il2cpp_->LScrollRect_GetType();
      void* scroll_rect = il2cpp_->UnityEngine_GameObject_GetComponent(game_object, type);
      if (scroll_rect != nullptr) {
        il2cpp_->LScrollRect_SetNeedRefresh(scroll_rect, true);
      }
    }
  }

  void* btns = il2cpp_->UnityEngine_Transform_Find(transform, "content/offset_btns/btns");
  if (btns != nullptr) {
      Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(btns);
      position.y = -400.0f;
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(btns, position);
  }
}

void PageBattlePassMain::SetupOthers(void* transform) {
  void* moduleBattlePassTime = il2cpp_->UnityEngine_Transform_Find(transform, "offsetTime/moduleBattlePassTime");
  if (moduleBattlePassTime != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(moduleBattlePassTime, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(moduleBattlePassTime, Vector2{465.0f, 260.0f});
  }

  void* moduleBattlePassLevel = il2cpp_->UnityEngine_Transform_Find(transform, "offsetLevel/moduleBattlePassLevel");
  if (moduleBattlePassLevel != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(moduleBattlePassLevel, Vector3{0.92f, 0.92f, 0.92f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(moduleBattlePassLevel, Vector2{700.0f, 58.0f});
  }

  void* soulEssencePreviewInfos = il2cpp_->UnityEngine_Transform_Find(transform, "offsetSoulInfo/soulEssencePreviewInfos");
  if (soulEssencePreviewInfos != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(soulEssencePreviewInfos, Vector2{-224.0f, -246.0f});
  }
}

}  // namespace unideskinput::azur_promilia
