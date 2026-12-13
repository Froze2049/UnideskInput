#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageBattlePassMain : public Page {
 public:
  explicit PageBattlePassMain(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageBattlePassMain() override = default;
  PageBattlePassMain(const PageBattlePassMain&) = delete;
  PageBattlePassMain& operator=(const PageBattlePassMain&) = delete;

  void OnPreOpen(void* page) override;
  void OnClosed() override;

 private:
  void SetupModuleReward(void* transform);
  void SetupModuleTask(void* transform);
  void SetupOthers(void* transform);

  AzurPromiliaIl2CppRuntime* il2cpp_;
};

}  // namespace unideskinput::azur_promilia
