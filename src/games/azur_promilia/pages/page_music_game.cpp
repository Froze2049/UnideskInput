#include "games/azur_promilia/pages/page_music_game.h"

namespace unideskinput::azur_promilia {

PageMusicGame::PageMusicGame(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageMusicGame::OnPreOpen(void* page) {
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

  void* btn_root = il2cpp_->UnityEngine_Transform_Find(transform, "board/boardanim/gameMain/Bottom/BtnRoot/AnimRoot");
  if (btn_root != nullptr) {
    void* btn_left_key = il2cpp_->UnityEngine_Transform_Find(btn_root, "btn_left/shortKey");
    if (btn_left_key != nullptr) {
      void* game_object = il2cpp_->UnityEngine_Component_GetGameObject(btn_left_key);
      il2cpp_->UnityEngine_GameObject_SetActive(game_object, true);
    }
    void* btn_right_key = il2cpp_->UnityEngine_Transform_Find(btn_root, "btn_right/shortKey");
    if (btn_right_key != nullptr) {
      void* game_object = il2cpp_->UnityEngine_Component_GetGameObject(btn_right_key);
      il2cpp_->UnityEngine_GameObject_SetActive(game_object, true);
    }
  }

  void* tip = il2cpp_->UnityEngine_Transform_Find(transform, "board/boardanim/gameMain/hideBeforeStart/tip");
  if (tip != nullptr) {
    void* game_object = il2cpp_->UnityEngine_Component_GetGameObject(tip);
    il2cpp_->UnityEngine_GameObject_SetActive(game_object, true);
  }
}

}  // namespace unideskinput::azur_promilia
