#include "games/azur_promilia/pages/page_bag.h"

using il2cpp::core::UnityEngine::Vector2;
using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

PageBag::PageBag(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageBag::OnPreOpen(void* page) {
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

  void* title = il2cpp_->UnityEngine_Transform_Find(transform, "board/content/title");
  if (title != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(title, Vector3{0.8f, 1.0f, 1.0f});
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(title);
    position.y = -160.0f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(title, position);
  }

  void* bg_content = il2cpp_->UnityEngine_Transform_Find(transform, "board/content/bg_content");
  if (bg_content == nullptr) {
    return;
  }

  void* tab = il2cpp_->UnityEngine_Transform_Find(bg_content, "tab");
  if (tab != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(tab, Vector3{1.0f, 1.0f, 1.0f});
  }

  void* info = il2cpp_->UnityEngine_Transform_Find(bg_content, "info");
  if (info != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(info, Vector3{1.1f, 1.1f, 1.1f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(info, Vector2{750.0f, -30.0f});;
  }

  void* bagLayout = il2cpp_->UnityEngine_Transform_Find(bg_content, "bagLayout");
  if (bagLayout != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetSizeDelta(bagLayout, Vector2{1208.0f, 960.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(bagLayout, Vector2{-175.0f, -20.0f});;

    void* top = il2cpp_->UnityEngine_Transform_Find(bagLayout, "top");
    if (top != nullptr) {
      il2cpp_->UnityEngine_Transform_SetLocalScale(top, Vector3{1.0f, 1.0f, 1.0f});
    }
  }
}

}  // namespace unideskinput::azur_promilia
