#pragma once

#include <unordered_set>

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageGacha : public Page {
 public:
  explicit PageGacha(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageGacha() override = default;
  PageGacha(const PageGacha&) = delete;
  PageGacha& operator=(const PageGacha&) = delete;

  void OnPreOpen(void* page) override;
  void OnClosed() override;

 private:
  void SetupLeftTab(void* transform);
  void SetupGroupBtn(void* transform);
  void SetupModuleGachaPool(void* transform);
  void CheckBackgroundNodes(void* bg);

  AzurPromiliaIl2CppRuntime* il2cpp_;
  std::unordered_set<void*> bg_nodes_;
};

}  // namespace unideskinput::azur_promilia
