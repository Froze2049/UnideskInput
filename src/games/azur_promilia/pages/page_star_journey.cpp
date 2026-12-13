#include "games/azur_promilia/pages/page_star_journey.h"

using il2cpp::core::UnityEngine::Vector2;
using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

PageStarJourney::PageStarJourney(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageStarJourney::OnPreOpen(void* page) {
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

  SetupNormalPage(transform);
  SetupSoulEssencePage(transform);
  SetupInfoPage(transform);
  SetupRewardProgress(transform);
}

void PageStarJourney::SetupNormalPage(void* transform) {
  void* normal_page = il2cpp_->UnityEngine_Transform_Find(transform, "board/safeContent/normalPage");
  if (normal_page == nullptr) {
    return;
  }

  void* ADP_leftTabGroups = il2cpp_->UnityEngine_Transform_Find(normal_page, "ADP_leftTabGroups");
  if (ADP_leftTabGroups != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(ADP_leftTabGroups, Vector3{1.0f, 1.0f, 1.0f});
  }

  void* ADP_middle = il2cpp_->UnityEngine_Transform_Find(normal_page, "ADP_middle");
  if (ADP_middle == nullptr) {
    return;
  }

  il2cpp_->UnityEngine_Transform_SetLocalScale(ADP_middle, Vector3{1.0f, 1.0f, 1.0f});
  Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(ADP_middle);
  position.y *= 1.25f;
  il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(ADP_middle, position);

  void* ADP_list = il2cpp_->UnityEngine_Transform_Find(ADP_middle, "ADP_list");
  if (ADP_list == nullptr) {
    return;
  }

  Vector2 old_size_delta = il2cpp_->UnityEngine_RectTransform_GetSizeDelta(ADP_list);
  Vector2 old_position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(ADP_list);
  Vector2 new_size_delta = old_size_delta;
  new_size_delta.y *= 2.25f;
  il2cpp_->UnityEngine_RectTransform_SetSizeDelta(ADP_list, new_size_delta);
  Vector2 new_position = old_position;
  new_position.y = -new_size_delta.y / 2.0f - (-old_size_delta.y / 2.0f - old_position.y);
  il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(ADP_list, new_position);

  void* ADP_lock = il2cpp_->UnityEngine_Transform_Find(ADP_middle, "ADP_lock");
  if (ADP_lock != nullptr) {
    Vector2 lock_position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(ADP_lock);
    lock_position.y += -(new_size_delta.y - old_size_delta.y);
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(ADP_lock, lock_position);
  }
}

void PageStarJourney::SetupSoulEssencePage(void* transform) {
  void* ADP_soulssence = il2cpp_->UnityEngine_Transform_Find(transform, "board/safeContent/SoulessencePage/board/ADP_soulssence");
  if (ADP_soulssence == nullptr) {
    return;
  }

  il2cpp_->UnityEngine_Transform_SetLocalScale(ADP_soulssence, Vector3{1.0f, 1.0f, 1.0f});

  void* ADP_imgBg = il2cpp_->UnityEngine_Transform_Find(ADP_soulssence, "ADP_imgBg");
  if (ADP_imgBg != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(ADP_imgBg, Vector2{0.0f, 0.0f});
  }

  void* ADP_moduleSoul = il2cpp_->UnityEngine_Transform_Find(ADP_soulssence, "ADP_moduleSoul");
  if (ADP_moduleSoul != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(ADP_moduleSoul, Vector2{0.0f, 0.0f});

    void* moduleSoulEssenceTriFold = il2cpp_->UnityEngine_Transform_Find(ADP_moduleSoul, "moduleSoulEssenceTriFold");
    if (moduleSoulEssenceTriFold != nullptr) {
      il2cpp_->UnityEngine_Transform_SetLocalScale(moduleSoulEssenceTriFold, Vector3{0.64f, 0.64f, 0.64f});
    }
  }

  void* ADP_soulssenceBtns = il2cpp_->UnityEngine_Transform_Find(ADP_soulssence, "ADP_soulssenceBtns");
  if (ADP_soulssenceBtns != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(ADP_soulssenceBtns, Vector2{0.0f, 0.0f});
  }
}

void PageStarJourney::SetupInfoPage(void* transform) {
  void* ADP_infosScale = il2cpp_->UnityEngine_Transform_Find(transform, "board/safeContent/InfoPage/ADP_infosScale");
  if (ADP_infosScale == nullptr) {
    return;
  }

  il2cpp_->UnityEngine_Transform_SetLocalScale(ADP_infosScale, Vector3{1.0f, 1.0f, 1.0f});

  void* ADP_infos = il2cpp_->UnityEngine_Transform_Find(ADP_infosScale, "ADP_infos");
  if (ADP_infos != nullptr) {
    Vector2 size_delta = il2cpp_->UnityEngine_RectTransform_GetSizeDelta(ADP_infos);
    size_delta.y *= 2.25f;
    il2cpp_->UnityEngine_RectTransform_SetSizeDelta(ADP_infos, size_delta);

    void* imgBg = il2cpp_->UnityEngine_Transform_Find(ADP_infos, "ADP_imgBg/imgBg");
    if (imgBg != nullptr) {
      Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(imgBg);
      position.y = 80.0f;
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(imgBg, position);
    }

    void* infoBtns = il2cpp_->UnityEngine_Transform_Find(ADP_infos, "infoBtns");
    if (infoBtns != nullptr) {
      Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(infoBtns);
      position.y = 135.0f;
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(infoBtns, position);
    }

    void* complete = il2cpp_->UnityEngine_Transform_Find(ADP_infos, "complete");
    if (complete != nullptr) {
      Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(complete);
      position.y = 135.0f;
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(complete, position);
    }
  }
}

void PageStarJourney::SetupRewardProgress(void* transform) {
  void* content = il2cpp_->UnityEngine_Transform_Find(transform, "board/safeContent/moduleJourneyRewardProgress/board/ADP_content/content");
  if (content == nullptr) {
    return;
  }

  void* ADP_score = il2cpp_->UnityEngine_Transform_Find(content, "ADP_score");
  if (ADP_score != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(ADP_score, Vector2{0.0f, 0.0f});
  }

  void* ADP_list = il2cpp_->UnityEngine_Transform_Find(content, "ADP_list");
  if (ADP_list != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(ADP_list, Vector2{0.0f, 0.0f});
  }
}

}  // namespace unideskinput::azur_promilia
