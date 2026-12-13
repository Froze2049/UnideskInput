#include "games/azur_promilia/pages/page_formation_main.h"
#include "il2cpp/il2cpp_runtime.h"
#include "utils/task_utils.h"

using il2cpp::core::UnityEngine::Vector2;
using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

namespace {

constexpr const char* kCheckRecommendPetsTask = "check_recommend_pets";

}  // namespace

PageFormationMain::PageFormationMain(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageFormationMain::OnPreOpen(void* page) {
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
  void* node_editPet = il2cpp_->UnityEngine_Transform_Find(transform, "board/node_editPet");
  if (node_editPet == nullptr) {
    return;
  }

  TaskUtils::RunRepeatedTask(kCheckRecommendPetsTask, 0.1f, [this, node_editPet]() {
    void* module_pet_filter = il2cpp_->UnityEngine_Transform_Find(node_editPet, "modulesSelectPet/moduleRecommend/modulePetFilter");
    if (module_pet_filter != nullptr && module_pet_filter != last_module_pet_filter_) {
      last_module_pet_filter_ = module_pet_filter;
      SetupModulePetFilter(module_pet_filter);
    }
    if (blur_background_ != nullptr) {
      if (il2cpp_->UnityEngine_Object_OpEquality(blur_background_, nullptr)) {
        blur_background_ = nullptr;
      } else {
        il2cpp_->UnityEngine_GameObject_SetActive(blur_background_, false);
      }
    }
  });
}

void PageFormationMain::OnClosed() {
  TaskUtils::CancelTask(kCheckRecommendPetsTask);
  last_module_pet_filter_ = nullptr;
  blur_background_ = nullptr;
}

void PageFormationMain::SetupModulePetFilter(void* transform) {
  void* board = il2cpp_->UnityEngine_Transform_Find(transform, "board");
  if (board == nullptr) {
    return;
  }
  void* pre_BlurBackgroundSetting = il2cpp_->UnityEngine_Transform_Find(board, "pre_BlurBackgroundSetting");
  if (pre_BlurBackgroundSetting != nullptr) {
    blur_background_ = il2cpp_->UnityEngine_Component_GetGameObject(pre_BlurBackgroundSetting);
  }
  void* RootCommonBG = il2cpp_->UnityEngine_Transform_Find(board, "RootCommonBG");
  if (RootCommonBG != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(RootCommonBG, Vector2{890.0f, 0.0f});
  }
  void* moduleSolidBtnDetail = il2cpp_->UnityEngine_Transform_Find(board, "moduleSolidBtnDetail");
  if (moduleSolidBtnDetail != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(moduleSolidBtnDetail, Vector2{336.0f, 78.0f});
  }
  void* petBoxPart = il2cpp_->UnityEngine_Transform_Find(board, "petBoxPart");
  if (petBoxPart != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(petBoxPart, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(petBoxPart, Vector2{68.0f, -20.0f});
  }
}

}  // namespace unideskinput::azur_promilia
