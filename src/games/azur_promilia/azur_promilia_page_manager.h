#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include "games/azur_promilia/pages/page.h"
#include "il2cpp/azur_promilia_runtime.h"

namespace unideskinput {

using il2cpp::azur_promilia::AzurPromiliaIl2CppRuntime;

// Owns the per-page fixes and dispatches the page lifecycle events by name.
//
// The game normally applies per-platform layouts through
// MultiPlatformPrefabConfig, but the mobile build strips those components from
// the prefabs, so the PC layout is never applied and each page has to be fixed
// by hand.
//
// The stripped logic, for reference:
//   m_multiPlatformConfig = go.GetComponent<MultiPlatformPrefabConfig>();
//   if (m_multiPlatformConfig != null) {
//     m_multiPlatformConfig.TryApplyRuntimePlatform();
//   }
class AzurPromiliaPageManager {
 public:
  explicit AzurPromiliaPageManager(AzurPromiliaIl2CppRuntime* il2cpp);
  ~AzurPromiliaPageManager() = default;
  AzurPromiliaPageManager(const AzurPromiliaPageManager&) = delete;
  AzurPromiliaPageManager& operator=(const AzurPromiliaPageManager&) = delete;

  void OnPagePreOpen(const std::string& page_name, void* raw_page_name);
  void OnPageClosed(const std::string& page_name);

 private:
  AzurPromiliaIl2CppRuntime* il2cpp_;
  std::unordered_map<std::string, std::unique_ptr<azur_promilia::Page>> pages_;
};

}  // namespace unideskinput
