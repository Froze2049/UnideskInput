#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageSoulEssencePreview : public Page {
 public:
  explicit PageSoulEssencePreview(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageSoulEssencePreview() override = default;
  PageSoulEssencePreview(const PageSoulEssencePreview&) = delete;
  PageSoulEssencePreview& operator=(const PageSoulEssencePreview&) = delete;

  void OnPreOpen(void* page) override;

 private:
  void SetupModuleInfo(void* transform);

  AzurPromiliaIl2CppRuntime* il2cpp_;
};

}  // namespace unideskinput::azur_promilia
