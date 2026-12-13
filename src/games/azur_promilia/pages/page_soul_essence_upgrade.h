#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageSoulEssenceUpgrade : public Page {
 public:
  explicit PageSoulEssenceUpgrade(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageSoulEssenceUpgrade() override = default;
  PageSoulEssenceUpgrade(const PageSoulEssenceUpgrade&) = delete;
  PageSoulEssenceUpgrade& operator=(const PageSoulEssenceUpgrade&) = delete;

  void OnPreOpen(void* page) override;
  void OnClosed() override;

 private:
  void SetupModuleInfo(void* transform);
  void SetupModuleLevelUp(void* transform);
  void SetupModuleStarUp(void* transform);

  AzurPromiliaIl2CppRuntime* il2cpp_;
};

}  // namespace unideskinput::azur_promilia
