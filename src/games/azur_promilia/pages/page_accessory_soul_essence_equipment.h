#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageAccessorySoulEssenceEquipment : public Page {
 public:
  explicit PageAccessorySoulEssenceEquipment(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageAccessorySoulEssenceEquipment() override = default;
  PageAccessorySoulEssenceEquipment(const PageAccessorySoulEssenceEquipment&) = delete;
  PageAccessorySoulEssenceEquipment& operator=(const PageAccessorySoulEssenceEquipment&) = delete;

  void OnPreOpen(void* page) override;
  void OnClosed() override;

 private:
  void SetupModuleEquipment(void* transform);

  AzurPromiliaIl2CppRuntime* il2cpp_;
};

}  // namespace unideskinput::azur_promilia
