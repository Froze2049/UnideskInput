#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageDungeonEntrustEntrance : public Page {
 public:
  explicit PageDungeonEntrustEntrance(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageDungeonEntrustEntrance() override = default;
  PageDungeonEntrustEntrance(const PageDungeonEntrustEntrance&) = delete;
  PageDungeonEntrustEntrance& operator=(const PageDungeonEntrustEntrance&) = delete;

  void OnPreOpen(void* page) override;
  void OnClosed() override;

 private:
  AzurPromiliaIl2CppRuntime* il2cpp_;
};

}  // namespace unideskinput::azur_promilia
