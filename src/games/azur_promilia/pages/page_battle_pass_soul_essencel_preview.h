#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageBattlePassSoulEssencelPreview : public Page {
 public:
  explicit PageBattlePassSoulEssencelPreview(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageBattlePassSoulEssencelPreview() override = default;
  PageBattlePassSoulEssencelPreview(const PageBattlePassSoulEssencelPreview&) = delete;
  PageBattlePassSoulEssencelPreview& operator=(const PageBattlePassSoulEssencelPreview&) = delete;

  void OnPreOpen(void* page) override;

 private:
  void SetupModuleInfo(void* transform);

  AzurPromiliaIl2CppRuntime* il2cpp_;
};

}  // namespace unideskinput::azur_promilia
