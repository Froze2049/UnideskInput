#pragma once

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput::azur_promilia {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

class PageMusicGame : public Page {
 public:
  explicit PageMusicGame(AzurPromiliaIl2CppRuntime* il2cpp);
  ~PageMusicGame() override = default;
  PageMusicGame(const PageMusicGame&) = delete;
  PageMusicGame& operator=(const PageMusicGame&) = delete;

  void OnPreOpen(void* page) override;

 private:
  AzurPromiliaIl2CppRuntime* il2cpp_;
};

}  // namespace unideskinput::azur_promilia
