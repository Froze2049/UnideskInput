#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageStarJourney : public Page {
 public:
  explicit PageStarJourney(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageStarJourney() override = default;
  PageStarJourney(const PageStarJourney&) = delete;
  PageStarJourney& operator=(const PageStarJourney&) = delete;

  void OnPreOpen(void* page) override;

 private:
  void SetupNormalPage(void* transform);
  void SetupSoulEssencePage(void* transform);
  void SetupInfoPage(void* transform);
  void SetupRewardProgress(void* transform);

  AzurPromiliaIl2CppRuntime* il2cpp_;
};

}  // namespace unideskinput::azur_promilia
