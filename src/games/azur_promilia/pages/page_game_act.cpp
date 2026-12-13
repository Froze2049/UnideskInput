#include "games/azur_promilia/pages/page_game_act.h"
#include "il2cpp/il2cpp_runtime.h"
#include "utils/task_utils.h"
#include "utils/unity_utils.h"

using il2cpp::core::UnityEngine::Vector2;
using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

namespace {

constexpr const char* kCheckNewNodesTask = "check_new_nodes";

}  // namespace

PageGameAct::PageGameAct(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageGameAct::OnPreOpen(void* page) {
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
  void* board = il2cpp_->UnityEngine_Transform_Find(transform, "board");
  if (board == nullptr) {
    return;
  }

  void* activityList = il2cpp_->UnityEngine_Transform_Find(transform, "board/List/listBg/activityList");
  if (activityList != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(activityList);
    position.y += -54.0f / 2;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(activityList, position);
    Vector2 size_delta = il2cpp_->UnityEngine_RectTransform_GetSizeDelta(activityList);
    size_delta.y += 54.0f;
    il2cpp_->UnityEngine_RectTransform_SetSizeDelta(activityList, size_delta);
  }

  known_nodes_.clear();
  TaskUtils::RunRepeatedTask(kCheckNewNodesTask, 0.1f, [this, board]() {
    const int node_count = il2cpp_->UnityEngine_Transform_GetChildCount(board);
    for (int i = 0; i < node_count; i++) {
      void* node = il2cpp_->UnityEngine_Transform_GetChild(board, i);
      if (node == nullptr || known_nodes_.contains(node)) {
        continue;
      }

      known_nodes_.insert(node);
      OnNodeAdded(node);
    }
  });
}

void PageGameAct::OnClosed() {
  TaskUtils::CancelTask(kCheckNewNodesTask);
  known_nodes_.clear();
}

void PageGameAct::OnNodeAdded(void* transform) {
  void* raw_name = il2cpp_->UnityEngine_Object_GetName(transform);
  const std::string name = UnityUtils::StringToUtf8(il2cpp_, raw_name);
  if (name == "2002") {
    SetupAct2002(transform);
  } else if (name == "7001") {
    SetupAct7001(transform);
  } else if (name == "15001") {
    SetupAct15001(transform);
  } else if (name == "70001") {
    SetupAct70001(transform);
  } else if (name == "220001") {
    SetupAct220001(transform);
  } else if (name == "290001") {
    SetupAct290001(transform);
  }
}

// Star Journal
void PageGameAct::SetupAct2002(void* transform) {
  void* content = il2cpp_->UnityEngine_Transform_Find(transform, "moduleActivityCommon/board/content");
  if (content != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(content, Vector3{1.1f, 1.1f, 1.1f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(content, Vector2{-440.0f, -25.0f});
  }
}

// Kibo Investigator
void PageGameAct::SetupAct7001(void* transform) {
  void* img_title = il2cpp_->UnityEngine_Transform_Find(transform, "board/titleA/title/img_title");
  if (img_title != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(img_title, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(img_title, Vector2{-430.0f, -400.0f});
  }

  void* content = il2cpp_->UnityEngine_Transform_Find(transform, "board/listA/list/content");
  if (content != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(content, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(content, Vector2{0.0f, 670.0f});
  }
}

// Follow Official Accounts
void PageGameAct::SetupAct15001(void* transform) {
  void* Main = il2cpp_->UnityEngine_Transform_Find(transform, "Main");
  if (Main != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(Main, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(Main, Vector2{-90.0f, -10.0f});
  }

  void* content = il2cpp_->UnityEngine_Transform_Find(transform, "board/content");
  if (content != nullptr) {
    void* title = il2cpp_->UnityEngine_Transform_Find(content, "vx_title/title");
    if (title != nullptr) {
      il2cpp_->UnityEngine_Transform_SetLocalScale(title, Vector3{1.0f, 1.0f, 1.0f});
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(title, Vector2{225.0f, 300.0f});
    }

    void* txt_content = il2cpp_->UnityEngine_Transform_Find(content, "vx_txt_content/txt_content");
    if (txt_content != nullptr) {
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(txt_content, Vector2{-582.0f, -488.0f});
    }

    void* list_follow = il2cpp_->UnityEngine_Transform_Find(content, "vx_list_follow/list_follow");
    if (list_follow != nullptr) {
      il2cpp_->UnityEngine_Transform_SetLocalScale(list_follow, Vector3{1.0f, 1.0f, 1.0f});
      il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(list_follow, Vector2{150.0f, -210.0f});
    }
  }
}

// Becoming of a Tiny Hero
void PageGameAct::SetupAct70001(void* transform) {
  void* role = il2cpp_->UnityEngine_Transform_Find(transform, "role");
  if (role != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(role, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(role, Vector2{900.0f, 0.0f});
  }

  void* board = il2cpp_->UnityEngine_Transform_Find(transform, "board");
  if (board != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(board, Vector3{1.2f, 1.2f, 1.2f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(board, Vector2{-80.0f, -6.0f});
  }
}

// Rewards Guide
void PageGameAct::SetupAct220001(void* transform) {
  void* title = il2cpp_->UnityEngine_Transform_Find(transform, "board/title");
  if (title != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(title, Vector2{-306.0f, -150.0f});
  }

  void* Content = il2cpp_->UnityEngine_Transform_Find(transform, "board/Vertical LGridView/Viewport/Content");
  if (Content != nullptr) {
    il2cpp_->UnityEngine_Transform_SetLocalScale(Content, Vector3{1.0f, 1.0f, 1.0f});
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(Content, Vector2{-20.0f, 0.0f});
  }
}

// Levitating Dream
void PageGameAct::SetupAct290001(void* transform) {
  void* board = il2cpp_->UnityEngine_Transform_Find(transform, "moduleActivityCommon/board");
  if (board != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetSizeDelta(board, Vector2{-100.0f, -100.0f});

    void* grid = il2cpp_->UnityEngine_Transform_Find(board, "content/grid_lockCondition");
    if (grid != nullptr) {
      il2cpp_->UnityEngine_Transform_SetLocalScale(grid, Vector3{1.0f, 1.0f, 1.0f});
    }
  }
}

}  // namespace unideskinput::azur_promilia
