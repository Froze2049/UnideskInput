#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageMainCity : public Page {
 public:
  explicit PageMainCity(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageMainCity() override = default;
  PageMainCity(const PageMainCity&) = delete;
  PageMainCity& operator=(const PageMainCity&) = delete;

  void OnPreOpen(void* page) override;
  void OnClosed() override;

 private:
  bool IsPageReady(void* page);
  void SetupHeroList(void* page);
  void SetupQuickItemBtn(void* page);
  void SetupScanningBtn(void* page);
  void SetupTaskBtn(void* page);

  AzurPromiliaIl2CppRuntime* il2cpp_;
};

}  // namespace unideskinput::azur_promilia
