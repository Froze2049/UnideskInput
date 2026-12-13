#include "games/azur_promilia/pages/page_dungeon_entrust_entrance.h"

#include "utils/log.h"
#include "utils/task_utils.h"

using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

namespace {

constexpr const char* kAreaEntranceTask = "area_entrance";
constexpr const char* kMultiplayEntranceTask = "multiplay_entrance";

}  // namespace

PageDungeonEntrustEntrance::PageDungeonEntrustEntrance(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageDungeonEntrustEntrance::OnPreOpen(void* page) {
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

  TaskUtils::RunRepeatedTask(kAreaEntranceTask, 0.1f, [this, transform]() {
    void* rightRoot =
      il2cpp_->UnityEngine_Transform_Find(transform, "board/ModuleDungeonEntrustAreaEntrust/go_entranceRoot/rightRoot");
    if (rightRoot != nullptr) {
      il2cpp_->UnityEngine_Transform_SetLocalScale(rightRoot, Vector3{1.0f, 1.0f, 1.0f});
      TaskUtils::CancelTask(kAreaEntranceTask);
    }
  });

  TaskUtils::RunRepeatedTask(kMultiplayEntranceTask, 0.1f, [this, transform]() {
    void* go_entranceRoot =
      il2cpp_->UnityEngine_Transform_Find(transform, "board/ModuleDungeonEntrustMultiplayer/go_entranceRoot");
    if (go_entranceRoot != nullptr) {
      il2cpp_->UnityEngine_Transform_SetLocalScale(go_entranceRoot, Vector3{1.0f, 1.0f, 1.0f});
      TaskUtils::CancelTask(kMultiplayEntranceTask);
    }
  });
}

void PageDungeonEntrustEntrance::OnClosed() {
  TaskUtils::CancelTask(kAreaEntranceTask);
  TaskUtils::CancelTask(kMultiplayEntranceTask);
}

}  // namespace unideskinput::azur_promilia
