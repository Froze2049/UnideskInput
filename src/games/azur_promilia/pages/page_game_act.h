#pragma once

#include <unordered_set>

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageGameAct : public Page {
 public:
  explicit PageGameAct(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageGameAct() override = default;
  PageGameAct(const PageGameAct&) = delete;
  PageGameAct& operator=(const PageGameAct&) = delete;

  void OnPreOpen(void* page) override;
  void OnClosed() override;

 private:
  void OnNodeAdded(void* transform);
  void SetupAct2002(void* transform);
  void SetupAct7001(void* transform);
  void SetupAct15001(void* transform);
  void SetupAct70001(void* transform);
  void SetupAct220001(void* transform);
  void SetupAct290001(void* transform);

  AzurPromiliaIl2CppRuntime* il2cpp_;
  std::unordered_set<void*> known_nodes_;
};

}  // namespace unideskinput::azur_promilia
