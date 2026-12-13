#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageShopUI : public Page {
 public:
  explicit PageShopUI(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageShopUI() override = default;
  PageShopUI(const PageShopUI&) = delete;
  PageShopUI& operator=(const PageShopUI&) = delete;

  void OnPreOpen(void* page) override;

 private:
  AzurPromiliaIl2CppRuntime* il2cpp_;
};

}  // namespace unideskinput::azur_promilia
