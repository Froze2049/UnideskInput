#include "games/azur_promilia/pages/page_shop_ui.h"
#include "il2cpp/il2cpp_runtime.h"

using il2cpp::core::UnityEngine::Vector2;
using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

PageShopUI::PageShopUI(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageShopUI::OnPreOpen(void* page) {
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

  void* tabBg = il2cpp_->UnityEngine_Transform_Find(transform, "board/tabBg/bg");
  if (tabBg != nullptr) {
    Vector2 size_delta = il2cpp_->UnityEngine_RectTransform_GetSizeDelta(tabBg);
    size_delta.y = 180.0f;
    il2cpp_->UnityEngine_RectTransform_SetSizeDelta(tabBg, size_delta);

    void* line = il2cpp_->UnityEngine_Transform_Find(tabBg, "line");
    if (line != nullptr) {
      Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(line);
      position.y = 90.0f;
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(line, position);
    }
  }

  void* moduleShopTabGroup = il2cpp_->UnityEngine_Transform_Find(transform, "board/moduleShopTabGroup");
  if (moduleShopTabGroup != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(moduleShopTabGroup, Vector2{6.0f, 50.0f});

    void* tab_groups = il2cpp_->UnityEngine_Transform_Find(moduleShopTabGroup, "Viewport/top_tab_groups");
    if (tab_groups != nullptr) {
      il2cpp_->UnityEngine_Transform_SetLocalScale(tab_groups, Vector3{1.0f, 1.0f, 1.0f});
    }
  }

  void* moduleShopDormEntry = il2cpp_->UnityEngine_Transform_Find(transform, "board/moduleShopDormEntry");
  if (moduleShopDormEntry != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(moduleShopDormEntry, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(moduleShopDormEntry, Vector2{286.0f, 192.0f});
  }

  void* moduleShopSumTabGroup = il2cpp_->UnityEngine_Transform_Find(transform, "board/moduleShopSumTabGroup");
  if (moduleShopSumTabGroup != nullptr) {
    il2cpp_->PageShopUI_SetSumTabScale(page, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(moduleShopSumTabGroup, Vector2{-760.0f, 485.0f});
  }

  void* Content = il2cpp_->UnityEngine_Transform_Find(transform, "board/Content");
  if (Content != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(Content, Vector3{1.25f, 1.25f, 1.25f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(Content, Vector2{-300.0f, 0.0f});
  }

  void* SceneRoot = il2cpp_->UnityEngine_Transform_Find(transform, "board/SceneRoot");
  if (SceneRoot != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(SceneRoot);
    position.x += 120.0f;
    position.y += 100.0f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(SceneRoot, position);
  }
}

}  // namespace unideskinput::azur_promilia
