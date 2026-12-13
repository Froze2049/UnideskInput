#include "games/azur_promilia/pages/page_main_city.h"

#include <cmath>

#include "utils/log.h"
#include "utils/task_utils.h"

using il2cpp::core::UnityEngine::Vector2;
using il2cpp::core::UnityEngine::Vector3;

namespace unideskinput::azur_promilia {

namespace {

constexpr const char* kCheckPageReadyTask = "check_page_ready";

}  // namespace

PageMainCity::PageMainCity(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
}

void PageMainCity::OnPreOpen(void* page) {
  if (page == nullptr) {
    LogError("azur_promilia: main city page is null");
    return;
  }

  TaskUtils::RunRepeatedTask(kCheckPageReadyTask, 0.1f, [this, page]() {
    if (!IsPageReady(page)) {
      return;
    }

    TaskUtils::CancelTask(kCheckPageReadyTask);

    TaskUtils::RunDelayed(0.5f, [this, page]() {
      SetupHeroList(page);
      SetupQuickItemBtn(page);
      SetupScanningBtn(page);
      SetupTaskBtn(page);
    });
  });
}

void PageMainCity::OnClosed() {
  TaskUtils::CancelTask(kCheckPageReadyTask);
}

bool PageMainCity::IsPageReady(void* page) {
  void* trans_hero = il2cpp_->PageMainCity_GetTransHero(page);
  int child_count = trans_hero != nullptr ? il2cpp_->UnityEngine_Transform_GetChildCount(trans_hero) : 0;
  if (child_count == 0) return false;

  void* trans_quick_item = il2cpp_->PageMainCity_GetTransModuleQuickItemBarEntrance(page);
  child_count = trans_quick_item != nullptr ? il2cpp_->UnityEngine_Transform_GetChildCount(trans_quick_item) : 0;
  if (child_count == 0) return false;

  void* trans_scanning = il2cpp_->PageMainCity_GetTransScanning(page);
  child_count = trans_scanning != nullptr ? il2cpp_->UnityEngine_Transform_GetChildCount(trans_scanning) : 0;
  if (child_count == 0) return false;

  return true;
}

void PageMainCity::SetupHeroList(void* page) {
  void* transform = il2cpp_->PageMainCity_GetTransHero(page);
  if (transform == nullptr) {
    LogError("azur_promilia: PageMainCity.transHero is null");
    return;
  }

  Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(transform);
  position.y += 100.0f;
  il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(transform, position);

  void* nodeBtnFormation =
      il2cpp_->UnityEngine_Transform_Find(transform, "moduleMainPlayer(Clone)/nodeBtnFormation");
  if (nodeBtnFormation == nullptr) {
    return;
  }

  position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(nodeBtnFormation);
  position.y += 150.0f;
  il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(nodeBtnFormation, position);

  void* bg = il2cpp_->UnityEngine_Transform_Find(nodeBtnFormation, "btnFormation/clickArea/bg");
  if (bg == nullptr) {
    return;
  }

  void* bg_go = il2cpp_->UnityEngine_Component_GetGameObject(bg);
  void* type = il2cpp_->UnityEngine_UI_LayoutGroup_GetType();
  void* layout_group = il2cpp_->UnityEngine_GameObject_GetComponent(bg_go, type);
  if (layout_group != nullptr) {
    il2cpp_->UnityEngine_Behaviour_SetEnabled(layout_group, false);
  }

  void* module_key = il2cpp_->UnityEngine_Transform_Find(bg, "module_key");
  if (module_key != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(module_key, Vector2{27.0f, -33.0f});
  }

  void* txt_name = il2cpp_->UnityEngine_Transform_Find(bg, "txt_name");
  if (txt_name != nullptr) {
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(txt_name, Vector2{73.0f, -33.0f});
  }
}

void PageMainCity::SetupQuickItemBtn(void* page) {
  void* transform = il2cpp_->PageMainCity_GetTransModuleQuickItemBarEntrance(page);
  if (transform == nullptr) {
    LogError("azur_promilia: PageMainCity.transModuleQuickItemBarEntrance is null");
    return;
  }

  void* entryBtn =
      il2cpp_->UnityEngine_Transform_Find(transform, "moduleQuickItemBarEntrance(Clone)/entryBtn");
  if (entryBtn != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(entryBtn);
    position.x *= -1.0f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(entryBtn, position);
  }
}

void PageMainCity::SetupScanningBtn(void* page) {
  void* transform = il2cpp_->PageMainCity_GetTransScanning(page);
  if (transform == nullptr) {
    LogError("azur_promilia: PageMainCity.transScanning is null");
    return;
  }

  void* moduleScanningContent = il2cpp_->UnityEngine_Transform_Find(transform, "moduleScanning(Clone)/moduleScanningContent");
  if (moduleScanningContent == nullptr) {
    return;
  }

  il2cpp_->UnityEngine_Transform_SetLocalScale(moduleScanningContent, Vector3{0.85f, 0.85f, 0.85f});

  void* Press = il2cpp_->UnityEngine_Transform_Find(moduleScanningContent, "Press");
  if (Press != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(Press);
    position.x += -6.27f;
    position.y += 25.73f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(Press, position);
  }

  void* toggle_disableScanning = il2cpp_->UnityEngine_Transform_Find(moduleScanningContent, "toggle_disableScanning");
  if (toggle_disableScanning != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(toggle_disableScanning);
    position.x += -6.27f;
    position.y += 25.73f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(toggle_disableScanning, position);
  }
}

void PageMainCity::SetupTaskBtn(void* page) {
  void* game_object = il2cpp_->Page_GetGameObject(page);
  if (game_object == nullptr) {
    return;
  }
  void* transform = il2cpp_->UnityEngine_GameObject_GetTransform(game_object);
  if (transform == nullptr) {
    return;
  }
  void* key_task = il2cpp_->UnityEngine_Transform_Find(transform, "board/module_btnFunc/moduleMainCityBtnFunc(Clone)/content/TopLeft/cellBtnTask/offset/rotation/key_task");
  if (key_task != nullptr) {
    Vector2 position = il2cpp_->UnityEngine_RectTransform_GetAnchoredPosition(key_task);
    position.y = 33.53f;
    il2cpp_->UnityEngine_RectTransform_SetAnchoredPosition(key_task, position);
  }
}

}  // namespace unideskinput::azur_promilia
