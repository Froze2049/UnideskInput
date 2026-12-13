#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageFormationMain : public Page {
 public:
  explicit PageFormationMain(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageFormationMain() override = default;
  PageFormationMain(const PageFormationMain&) = delete;
  PageFormationMain& operator=(const PageFormationMain&) = delete;

  void OnPreOpen(void* page) override;
  void OnClosed() override;

 private:
  void SetupModulePetFilter(void* transform);

  AzurPromiliaIl2CppRuntime* il2cpp_;
  void* last_module_pet_filter_ = nullptr;
  void* blur_background_ = nullptr;
};

}  // namespace unideskinput::azur_promilia
