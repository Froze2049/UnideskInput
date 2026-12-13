#include "games/azur_promilia/pages/page_hero.h"
#include "il2cpp/il2cpp_runtime.h"
#include "utils/task_utils.h"

using il2cpp::core::UnityEngine::Vector2;
using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

namespace {

constexpr const char* kCheckSubModulesTask = "check_sub_modules";

}  // namespace

PageHero::PageHero(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageHero::OnPreOpen(void* page) {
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
  void* AnimRoot = il2cpp_->UnityEngine_Transform_Find(transform, "AnimRoot");
  if (AnimRoot == nullptr) {
    return;
  }

  TaskUtils::RunRepeatedTask(kCheckSubModulesTask, 0.1f, [this, AnimRoot]() {
    void* talentModule = il2cpp_->UnityEngine_Transform_Find(AnimRoot, "talentModule");
    if (talentModule != nullptr && talentModule != last_module_talent_) {
      last_module_talent_ = talentModule;
      SetupModuleTalent(talentModule);
    }

    void* moduleAccessory = il2cpp_->UnityEngine_Transform_Find(AnimRoot, "moduleAccessory");
    if (moduleAccessory != nullptr && moduleAccessory != last_module_accessory_) {
      last_module_accessory_ = moduleAccessory;
      SetupModuleAccessory(moduleAccessory);
    }

    void* moduleGrade = il2cpp_->UnityEngine_Transform_Find(AnimRoot, "moduleGrade");
    if (moduleGrade != nullptr && moduleGrade != last_module_grade_) {
      last_module_grade_ = moduleGrade;
      SetupModuleGrade(moduleGrade);
    }
  });
}

void PageHero::OnClosed() {
  TaskUtils::CancelTask(kCheckSubModulesTask);
  last_module_talent_ = nullptr;
  last_module_accessory_ = nullptr;
  last_module_grade_ = nullptr;
}

void PageHero::SetupModuleTalent(void* transform) {
  void* title = il2cpp_->UnityEngine_Transform_Find(transform, "Board/talentContent/title");
  if (title != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(title, Vector2{528.0f, 505.0f});
  }

  void* equipNode = il2cpp_->UnityEngine_Transform_Find(transform, "Board/talentContent/equipNode");
  if (equipNode != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(equipNode, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(equipNode, Vector2{498.0f, -32.0f});
  }
}

void PageHero::SetupModuleAccessory(void* transform) {
  void* root = il2cpp_->UnityEngine_Transform_Find(transform, "Board/root");
  if (root != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(root, Vector3{1.0f, 1.0f, 1.0f});
  }
}

void PageHero::SetupModuleGrade(void* transform) {
  il2cpp_->UnityEngine_Transform_SetLocalScale(transform, Vector3{1.25f, 1.25f, 1.25f});
  il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(transform, Vector2{-50.0f, 0.0f});

  void* pure = il2cpp_->UnityEngine_Transform_Find(transform, "pure/pure");
  if (pure != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(pure);
    position.x += 50.0f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(pure, position);
  }

  void* tree = il2cpp_->UnityEngine_Transform_Find(transform, "board/tree");
  if (tree != nullptr) {
    int child_count = il2cpp_->UnityEngine_Transform_GetChildCount(tree);
    for (int i = 0; i < child_count; i++) {
      void* child = il2cpp_->UnityEngine_Transform_GetChild(tree, i);
      void* txt = il2cpp_->UnityEngine_Transform_Find(child, "rotate/star/txt_cellFate");
      if (txt != nullptr) {
        il2cpp_->UnityEngine_Transform_SetLocalScale(txt, Vector3{0.8f, 0.8f, 0.8f});
      }
    }
  }
}

}  // namespace unideskinput::azur_promilia
