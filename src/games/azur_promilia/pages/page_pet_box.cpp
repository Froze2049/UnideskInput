#include "games/azur_promilia/pages/page_pet_box.h"

using il2cpp::core::UnityEngine::Vector2;
using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

PagePetBox::PagePetBox(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PagePetBox::OnPreOpen(void* page) {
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

  SetupBackground(transform);
  SetupPetInfo(transform);
  SetupBoxGroup(transform);
  SetupBoxInfo(transform);
}

void PagePetBox::SetupBackground(void* transform) {
  void* CommonBG = il2cpp_->UnityEngine_Transform_Find(transform, "bg/CommonBG");
  if (CommonBG != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(CommonBG);
    position.x += 60.0f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(CommonBG, position);
  }
}

void PagePetBox::SetupPetInfo(void* transform) {
  void* modulePetBoxInfo = il2cpp_->UnityEngine_Transform_Find(transform, "board/modulePet/modulePetBoxInfo");
  if (modulePetBoxInfo == nullptr) {
    return;
  }

  void* modulePetCard = il2cpp_->UnityEngine_Transform_Find(modulePetBoxInfo, "modulePetCard");
  if (modulePetCard != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(modulePetCard, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(modulePetCard, Vector2{20.0f, -78.0f});
  }

  void* root = il2cpp_->UnityEngine_Transform_Find(modulePetBoxInfo, "root");
  if (root != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(root, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(root, Vector2{740.0f, 130.0f});

    void* modulePetBoxAttrInfo = il2cpp_->UnityEngine_Transform_Find(root, "offset_attrInfo/modulePetBoxAttrInfo");
    if (modulePetBoxAttrInfo != nullptr) {
      Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(modulePetBoxAttrInfo);
      position.x -= 30.0f;
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(modulePetBoxAttrInfo, position);
    }

    void* geneSkillList = il2cpp_->UnityEngine_Transform_Find(root, "offset_details/Details/Panel_skill/modulePetGeneSkills/geneSkillList");
    if (geneSkillList != nullptr) {
      Vector2 size_delta = il2cpp_->UnityEngine_RectTransform_GetSizeDelta(geneSkillList);
      size_delta.y = 320.0f;
      il2cpp_->UnityEngine_RectTransform_SetSizeDelta(geneSkillList, size_delta);
    }

    void* Panel_info = il2cpp_->UnityEngine_Transform_Find(root, "offset_details/Details/Panel_info");
    if (Panel_info != nullptr) {
      Vector2 size_delta = il2cpp_->UnityEngine_RectTransform_GetSizeDelta(Panel_info);
      size_delta.y = 350.0f;
      il2cpp_->UnityEngine_RectTransform_SetSizeDelta(Panel_info, size_delta);
      Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(Panel_info);
      position.y = 20.0f;
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(Panel_info, position);
    }
  }

  void* btnRoot = il2cpp_->UnityEngine_Transform_Find(modulePetBoxInfo, "btnRoot");
  if (btnRoot != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(btnRoot, Vector2{680.0f, 105.0f});
  }
}

void PagePetBox::SetupBoxGroup(void* transform) {
  void* boxGroup = il2cpp_->UnityEngine_Transform_Find(transform, "board/offset_boxGroup/boxGroup");
  if (boxGroup == nullptr) {
    return;
  }
  il2cpp_->UnityEngine_Transform_SetLocalScale(boxGroup, Vector3{1.15f, 1.15f, 1.15f});
  il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(boxGroup, Vector2{-1120.0f, 64.0f});

  void* next = il2cpp_->UnityEngine_Transform_Find(boxGroup, "next");
  if (next != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(next);
    position.y += 24.0f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(next, position);
  }
  void* last = il2cpp_->UnityEngine_Transform_Find(boxGroup, "last");
  if (last != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(last);
    position.y += 24.0f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(last, position);
  }
  void* edge_right = il2cpp_->UnityEngine_Transform_Find(boxGroup, "edge_right");
  if (edge_right != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(edge_right);
    position.y += 24.0f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(edge_right, position);
  }
  void* edge_left = il2cpp_->UnityEngine_Transform_Find(boxGroup, "edge_left");
  if (edge_left != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(edge_left);
    position.y += 24.0f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(edge_left, position);
  }
}

void PagePetBox::SetupBoxInfo(void* transform) {
  void* offset_boxInfo = il2cpp_->UnityEngine_Transform_Find(transform, "board/offset_boxInfo");
  if (offset_boxInfo == nullptr) {
    return;
  }

  void* boxInfo = il2cpp_->UnityEngine_Transform_Find(offset_boxInfo, "boxInfo");
  if (boxInfo != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(boxInfo);
    position.x = 604.0f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(boxInfo, position);
  }

  void* cellShortcutGuideD = il2cpp_->UnityEngine_Transform_Find(offset_boxInfo, "cellShortcutGuideD");
  if (cellShortcutGuideD != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(cellShortcutGuideD);
    position.x = -360.0f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(cellShortcutGuideD, position);
  }
}

}  // namespace unideskinput::azur_promilia
