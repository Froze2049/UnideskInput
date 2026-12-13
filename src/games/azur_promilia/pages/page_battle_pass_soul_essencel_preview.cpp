#include "games/azur_promilia/pages/page_battle_pass_soul_essencel_preview.h"

using il2cpp::core::UnityEngine::Vector2;
using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

PageBattlePassSoulEssencelPreview::PageBattlePassSoulEssencelPreview(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageBattlePassSoulEssencelPreview::OnPreOpen(void* page) {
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

  void* moduleSoulEssenceCard = il2cpp_->UnityEngine_Transform_Find(transform, "pageSoulEssenceCardTemple/CardRoot/moduleSoulEssenceCard");
  if (moduleSoulEssenceCard != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(moduleSoulEssenceCard, Vector3{1.0f, 1.0f, 1.0f});
  }

  void* moduleSoulEssenceBasicInfo = il2cpp_->UnityEngine_Transform_Find(transform, "pageSoulEssenceCardTemple/board/infoNode/preview/moduleSoulEssenceBasicInfo");
  if (moduleSoulEssenceBasicInfo != nullptr) {
    SetupModuleInfo(moduleSoulEssenceBasicInfo);
  }
}

void PageBattlePassSoulEssencelPreview::SetupModuleInfo(void* transform) {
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

}  // namespace unideskinput::azur_promilia
