#include "games/azur_promilia/pages/page_accessory_soul_essence_equipment.h"
#include "il2cpp/il2cpp_runtime.h"
#include "utils/task_utils.h"

using il2cpp::core::UnityEngine::Vector2;

namespace unideskinput::azur_promilia {

namespace {

constexpr const char* kCheckEquipmentModuleTask = "check_equipment_module";

}  // namespace

PageAccessorySoulEssenceEquipment::PageAccessorySoulEssenceEquipment(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageAccessorySoulEssenceEquipment::OnPreOpen(void* page) {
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
  void* accessorySoulEssenceContent = il2cpp_->UnityEngine_Transform_Find(transform, "Board/accessorySoulEssenceContent");
  if (accessorySoulEssenceContent == nullptr) {
    return;
  }
  TaskUtils::RunRepeatedTask(kCheckEquipmentModuleTask, 0.1f, [this, accessorySoulEssenceContent]() {
    void* moduleAccessoryEquipment = il2cpp_->UnityEngine_Transform_Find(accessorySoulEssenceContent, "moduleAccessoryEquipment");
    if (moduleAccessoryEquipment != nullptr) {
      SetupModuleEquipment(moduleAccessoryEquipment);
      TaskUtils::CancelTask(kCheckEquipmentModuleTask);
    }
  });
}

void PageAccessorySoulEssenceEquipment::OnClosed() {
  TaskUtils::CancelTask(kCheckEquipmentModuleTask);
}

void PageAccessorySoulEssenceEquipment::SetupModuleEquipment(void* transform) {
  void* Content = il2cpp_->UnityEngine_Transform_Find(transform, "board/bag/bagList/Viewport/Content");
  if (Content != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(Content);
    position.x = 0.0f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(Content, position);
  }
}

}  // namespace unideskinput::azur_promilia
