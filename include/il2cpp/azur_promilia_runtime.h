#pragma once

#include "il2cpp_runtime.h"

namespace il2cpp::azur_promilia {

enum class EAppPlatform {
  Standalone = 1,
  IOS = 4,
};

enum class EPlatform {
  Standalone = 1,
  IOS = 4,
};

enum class EUIStatus {
  None = 0,
  ReqOpen = 1,
  ReqClose = 2,
  PreOpen = 3,
  Opened = 4,
  Closed = 5,
  Hide = 6,
  Showed = 7,
  FirstOpen = 8,
};

class AzurPromiliaIl2CppRuntime : public il2cpp::core::Il2CppRuntimeBase {
 public:
  using Il2CppRuntimeBase::Il2CppRuntimeBase;

  void* System_String_Replace(void* instance, void* old_value, void* new_value);
  void UnityEngine_Behaviour_SetEnabled(void* instance, bool value);
  void* UnityEngine_Component_GetGameObject(void* instance);
  void* UnityEngine_GameObject_Find_UIRoot();
  void* UnityEngine_GameObject_GetComponent(void* instance, void* type);
  void* UnityEngine_GameObject_GetTransform(void* instance);
  void UnityEngine_GameObject_SetActive(void* instance, bool value);
  void* UnityEngine_InputSystem_GetDevice(const char* name_or_layout);
  void UnityEngine_InputSystem_RemoveDevice(void* device);
  void* UnityEngine_Object_GetName(void* instance);
  bool UnityEngine_Object_OpEquality(void* x, void* y);
  il2cpp::core::UnityEngine::Vector2 UnityEngine_RectTransform_GetAnchoredPosition(void* instance);
  void UnityEngine_RectTransform_SetAnchoredPosition(void* instance, il2cpp::core::UnityEngine::Vector2 value);
  il2cpp::core::UnityEngine::Vector2 UnityEngine_RectTransform_GetSizeDelta(void* instance);
  void UnityEngine_RectTransform_SetSizeDelta(void* instance, il2cpp::core::UnityEngine::Vector2 value);
  void* UnityEngine_Transform_Find(void* instance, const char* name);
  void* UnityEngine_Transform_GetChild(void* instance, int index);
  int UnityEngine_Transform_GetChildCount(void* instance);
  void UnityEngine_Transform_SetLocalScale(void* instance, il2cpp::core::UnityEngine::Vector3 value);
  void* UnityEngine_UI_LayoutGroup_GetType();
  void AOTBehaviorOnPlatform_Execute(void* instance);
  void* AOTBehaviorOnPlatform_GetType();
  void AOTBehaviorOnPlatform_SetPlatform(EPlatform platform);
  void AppConfigManager_SetUIPlatformOverride(EAppPlatform new_value);
  void* InputManager_GetType();
  void* LScrollRect_GetType();
  void LScrollRect_SetNeedRefresh(void* instance, bool value);
  void* PageMainCity_GetTransHero(void* instance);
  void* PageMainCity_GetTransModuleQuickItemBarEntrance(void* instance);
  void* PageMainCity_GetTransScanning(void* instance);
  void PageShopUI_SetSumTabScale(void* instance, il2cpp::core::UnityEngine::Vector3 value);
  void* Page_GetGameObject(void* instance);
  void RuntimeConfigurationManager_SetClientUiPlatformPc();
  void* UIManager_GetPage(void* p_name);
  void UIManager_RegisterEvent(EUIStatus event_type, void* func);
  void* VarList_GetString(void* instance, int index);
  void* GetMethodPointer_UnityEngine_Application_GetIsMobilePlatform();
  void* GetMethodPointer_UnityEngine_Screen_SetResolution();
  void* GetMethodPointer_AppConfigManager_GetIsMobilePlatform();
  void* GetMethodPointer_AppConfigManager_GetIsMobilePlatformForUI();
  void* GetMethodPointer_DeviceQualityValueHandler_HandleTargetFrameRate();
  void* GetMethodPointer_DynamicAtlasManager_Initialize();
  void* GetMethodPointer_FingerCenter_GetAllFingersNoAlloc();
  void* GetMethodPointer_FingerCenter_GetFingerCount();
  void* GetMethodPointer_GOLoader_Spawn();
  void* GetMethodPointer_GOLoader_SpawnAsync();
  void* GetMethodPointer_InputManager_GetIsEnableGamePad();
  void* GetMethodPointer_PageGachaShow_OnPreOpenGacha();
  void* GetMethodPointer_SoulEssenceMovieHelper_SetSoulEssencePrefabPlatformStyle();
  void* GetMethodPointer_StandbyInputDetector_HasRecentInput();
  void* GetMethodPointer_VirtualCameraInputProvider_InitTouch();
};

}  // namespace il2cpp::azur_promilia
