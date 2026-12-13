#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PagePetBox : public Page {
 public:
  explicit PagePetBox(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PagePetBox() override = default;
  PagePetBox(const PagePetBox&) = delete;
  PagePetBox& operator=(const PagePetBox&) = delete;

  void OnPreOpen(void* page) override;

 private:
  void SetupBackground(void* transform);
  void SetupPetInfo(void* transform);
  void SetupBoxGroup(void* transform);
  void SetupBoxInfo(void* transform);

  AzurPromiliaIl2CppRuntime* il2cpp_;
};

}  // namespace unideskinput::azur_promilia
