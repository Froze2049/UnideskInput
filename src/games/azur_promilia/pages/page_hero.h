#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageHero : public Page {
 public:
  explicit PageHero(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageHero() override = default;
  PageHero(const PageHero&) = delete;
  PageHero& operator=(const PageHero&) = delete;

  void OnPreOpen(void* page) override;
  void OnClosed() override;

 private:
  void SetupModuleTalent(void* transform);
  void SetupModuleAccessory(void* transform);
  void SetupModuleGrade(void* transform);

  AzurPromiliaIl2CppRuntime* il2cpp_;
  void* last_module_talent_ = nullptr;
  void* last_module_accessory_ = nullptr;
  void* last_module_grade_ = nullptr;
};

}  // namespace unideskinput::azur_promilia
