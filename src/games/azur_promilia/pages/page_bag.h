#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageBag : public Page {
 public:
  explicit PageBag(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageBag() override = default;
  PageBag(const PageBag&) = delete;
  PageBag& operator=(const PageBag&) = delete;

  void OnPreOpen(void* page) override;

 private:
  AzurPromiliaIl2CppRuntime* il2cpp_;
};

}  // namespace unideskinput::azur_promilia
