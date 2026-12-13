#include "games/azur_promilia/pages/page_gacha.h"

#include "utils/log.h"
#include "utils/task_utils.h"

using il2cpp::core::UnityEngine::Vector2;
using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

namespace {

constexpr const char* kCheckBackgroundNodesTask = "check_bg_nodes";

}  // namespace

PageGacha::PageGacha(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageGacha::OnPreOpen(void* page) {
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

  SetupLeftTab(transform);
  SetupGroupBtn(transform);
  SetupModuleGachaPool(transform);
}

void PageGacha::OnClosed() {
  TaskUtils::CancelTask(kCheckBackgroundNodesTask);
  bg_nodes_.clear();
}

void PageGacha::SetupLeftTab(void* transform) {
  void* scroll_LeftTab = il2cpp_->UnityEngine_Transform_Find(transform, "board/groupContent/scroll_LeftTab");
  if (scroll_LeftTab == nullptr) {
    return;
  }

  il2cpp_->UnityEngine_Transform_SetLocalScale(scroll_LeftTab, Vector3{1.0f, 1.0f, 1.0f});

  Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(scroll_LeftTab);
  position.x = -2400.0f / 2.0f;
  position.y *= 1.25f;
  il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(scroll_LeftTab, position);
}

void PageGacha::SetupGroupBtn(void* transform) {
  void* groupBtn = il2cpp_->UnityEngine_Transform_Find(transform, "board/groupContent/groupBtn");
  if (groupBtn == nullptr) {
    return;
  }

  il2cpp_->UnityEngine_Transform_SetLocalScale(groupBtn, Vector3{1.0f, 1.0f, 1.0f});

  Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(groupBtn);
  position.x = -2400.0f / 2.0f;
  il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(groupBtn, position);
}

void PageGacha::SetupModuleGachaPool(void* transform) {
  void* Root = il2cpp_->UnityEngine_Transform_Find(transform, "board/groupContent/moduleGachaPool/Root");
  if (Root == nullptr) {
    return;
  }

  void* FX_RightTopOffset = il2cpp_->UnityEngine_Transform_Find(Root, "FX_RightTopOffset");
  if (FX_RightTopOffset != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(FX_RightTopOffset, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(FX_RightTopOffset, Vector2{0.0f, 0.0f});
  }

  void* FX_RightBottomOffset = il2cpp_->UnityEngine_Transform_Find(Root, "FX_RightBottomOffset");
  if (FX_RightBottomOffset != nullptr) {
    void* btn_selfChoose = il2cpp_->UnityEngine_Transform_Find(FX_RightBottomOffset, "btn_selfChoose");
    if (btn_selfChoose != nullptr) {
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(btn_selfChoose, Vector2{888.0f, 245.0f});
    }

    void* go_upSoulEssence = il2cpp_->UnityEngine_Transform_Find(FX_RightBottomOffset, "go_upSoulEssence");
    if (go_upSoulEssence != nullptr) {
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(go_upSoulEssence, Vector2{890.0f, 470.0f});
    }

    void* contentRoot = il2cpp_->UnityEngine_Transform_Find(FX_RightBottomOffset, "contentRoot");
    if (contentRoot != nullptr) {
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(contentRoot, Vector2{741.0f, 40.0f});

      void* go_chooseUp = il2cpp_->UnityEngine_Transform_Find(contentRoot, "go_chooseUp/go_chooseUp");
      if (go_chooseUp != nullptr) {
        il2cpp_->UnityEngine_Transform_SetLocalScale(go_chooseUp, Vector3{1.0f, 1.0f, 1.0f});
        il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(go_chooseUp, Vector2{46.0f, 108.0f});
      }

      void* go_Tips = il2cpp_->UnityEngine_Transform_Find(contentRoot, "go_chooseUp/go_Tips");
      if (go_Tips != nullptr) {
        il2cpp_->UnityEngine_Transform_SetLocalScale(go_Tips, Vector3{1.0f, 1.0f, 1.0f});
        il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(go_Tips, Vector2{104.9f, 28.10f});
      }

      void* groupBottomBtn = il2cpp_->UnityEngine_Transform_Find(contentRoot, "groupBottomBtn");
      if (groupBottomBtn != nullptr) {
        il2cpp_->UnityEngine_Transform_SetLocalScale(groupBottomBtn, Vector3{1.0f, 1.0f, 1.0f});
      }
    }
  }

  void* FX_LeftBottomOffset = il2cpp_->UnityEngine_Transform_Find(Root, "FX_RightBottomOffset/FX_LeftBottomOffset");
  if (FX_LeftBottomOffset != nullptr) {
    void* btn_activity = il2cpp_->UnityEngine_Transform_Find(FX_LeftBottomOffset, "go_heroPool/btn_activity");
    if (btn_activity != nullptr) {
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(btn_activity, Vector2{-710.0f, 86.0f});
    }

    void* btn_gachaDetail = il2cpp_->UnityEngine_Transform_Find(FX_LeftBottomOffset, "btn_gachaDetail");
    if (btn_gachaDetail != nullptr) {
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(btn_gachaDetail, Vector2{-892.0f, 86.0f});
    }
  }

  void* FX_UpHeroOffset = il2cpp_->UnityEngine_Transform_Find(Root, "FX_UpHeroOffset");
  if (FX_UpHeroOffset != nullptr) {
    void* go_upHero = il2cpp_->UnityEngine_Transform_Find(FX_UpHeroOffset, "go_upHero");
    if (go_upHero != nullptr) {
      il2cpp_->UnityEngine_Transform_SetLocalScale(go_upHero, Vector3{1.0f, 1.0f, 1.0f});
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(go_upHero, Vector2{-552.0f, 282.0f});
    }
  }

  void* bg = il2cpp_->UnityEngine_Transform_Find(transform, "bg");
  if (bg != nullptr) {
    bg_nodes_.clear();
    TaskUtils::RunRepeatedTask(kCheckBackgroundNodesTask, 0.1f, [this, bg]() {
      CheckBackgroundNodes(bg);
    });
  }
}

void PageGacha::CheckBackgroundNodes(void* bg) {
  if (bg == nullptr) {
    return;
  }

  const int bg_node_count = il2cpp_->UnityEngine_Transform_GetChildCount(bg);
  if (bg_node_count == bg_nodes_.size()) {
    return;
  }

  for (int i = 0; i < bg_node_count; i++) {
    void* node = il2cpp_->UnityEngine_Transform_GetChild(bg, i);
    if (node == nullptr) {
      break;
    }
    if (bg_nodes_.contains(node)) {
      continue;
    }
    bg_nodes_.insert(node);

    void* root = il2cpp_->UnityEngine_Transform_Find(node, "moduleGachaBgBase/Root");
    if (root == nullptr) {
      continue;
    }
    void* groupRole = il2cpp_->UnityEngine_Transform_Find(root, "groupRole");
    if (groupRole != nullptr) {
      il2cpp_->UnityEngine_Transform_SetLocalScale(groupRole, Vector3{1.0f, 1.0f, 1.0f});
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(groupRole, Vector2{0.0f, 0.0f});
    }
    void* groupWhite = il2cpp_->UnityEngine_Transform_Find(root, "groupWhite");
    if (groupWhite != nullptr) {
      void* img_White = il2cpp_->UnityEngine_Transform_Find(groupWhite, "animroot/img_White");
      if (img_White != nullptr) {
        il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(img_White, Vector2{200.0f, 0.0f});
      }
      void* ADP_imgDeco1 = il2cpp_->UnityEngine_Transform_Find(groupWhite, "ADP_imgDeco1");
      if (ADP_imgDeco1 != nullptr) {
        il2cpp_->UnityEngine_Transform_SetLocalScale(ADP_imgDeco1, Vector3{1.0f, 1.0f, 1.0f});
        il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(ADP_imgDeco1, Vector2{457.0f, 120.0f});
      }
      void* ADP_imgDeco2 = il2cpp_->UnityEngine_Transform_Find(groupWhite, "ADP_imgDeco2");
      if (ADP_imgDeco2 != nullptr) {
        il2cpp_->UnityEngine_Transform_SetLocalScale(ADP_imgDeco2, Vector3{1.0f, 1.0f, 1.0f});
        il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(ADP_imgDeco2, Vector2{585.0f, -15.0f});
      }
      void* ADP_imgDeco3 = il2cpp_->UnityEngine_Transform_Find(groupWhite, "ADP_imgDeco3");
      if (ADP_imgDeco3 != nullptr) {
        il2cpp_->UnityEngine_Transform_SetLocalScale(ADP_imgDeco3, Vector3{1.0f, 1.0f, 1.0f});
        il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(ADP_imgDeco3, Vector2{350.0f, -160.0f});
      }
    }
    void* img_Black = il2cpp_->UnityEngine_Transform_Find(root, "groupBlack/img_Black");
    if (img_Black != nullptr) {
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(img_Black, Vector2{-330.0f, 0.0f});
    }
  }
}

}  // namespace unideskinput::azur_promilia
