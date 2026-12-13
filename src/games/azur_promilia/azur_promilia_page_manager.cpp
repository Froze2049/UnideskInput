#include "games/azur_promilia/azur_promilia_page_manager.h"

#include "games/azur_promilia/pages/page_accessory_soul_essence_equipment.h"
#include "games/azur_promilia/pages/page_bag.h"
#include "games/azur_promilia/pages/page_battle_pass_main.h"
#include "games/azur_promilia/pages/page_battle_pass_soul_essencel_preview.h"
#include "games/azur_promilia/pages/page_dungeon_entrust_entrance.h"
#include "games/azur_promilia/pages/page_formation_main.h"
#include "games/azur_promilia/pages/page_gacha.h"
#include "games/azur_promilia/pages/page_game_act.h"
#include "games/azur_promilia/pages/page_hero.h"
#include "games/azur_promilia/pages/page_main_city.h"
#include "games/azur_promilia/pages/page_music_game.h"
#include "games/azur_promilia/pages/page_pet_box.h"
#include "games/azur_promilia/pages/page_shop_ui.h"
#include "games/azur_promilia/pages/page_soul_essence_preview.h"
#include "games/azur_promilia/pages/page_soul_essence_upgrade.h"
#include "games/azur_promilia/pages/page_star_journey.h"

namespace unideskinput {

AzurPromiliaPageManager::AzurPromiliaPageManager(AzurPromiliaIl2CppRuntime* il2cpp)
    : il2cpp_(il2cpp) {
  pages_["pageAccessorySoulEssenceEquipment"] =
      std::make_unique<azur_promilia::PageAccessorySoulEssenceEquipment>(il2cpp_);
  pages_["pageBag"] = std::make_unique<azur_promilia::PageBag>(il2cpp_);
  pages_["pageBattlePassMain"] =
      std::make_unique<azur_promilia::PageBattlePassMain>(il2cpp_);
  pages_["pageBattlePassSoulEssencelPreview"] =
      std::make_unique<azur_promilia::PageBattlePassSoulEssencelPreview>(il2cpp_);
  pages_["pageDungeonEntrustEntrance"] =
      std::make_unique<azur_promilia::PageDungeonEntrustEntrance>(il2cpp_);
  pages_["pageFormationMain"] =
      std::make_unique<azur_promilia::PageFormationMain>(il2cpp_);
  pages_["pageGacha"] = std::make_unique<azur_promilia::PageGacha>(il2cpp_);
  pages_["pageGameAct"] = std::make_unique<azur_promilia::PageGameAct>(il2cpp_);
  pages_["pageHero"] = std::make_unique<azur_promilia::PageHero>(il2cpp_);
  pages_["pageMainCity"] = std::make_unique<azur_promilia::PageMainCity>(il2cpp_);
  pages_["pageMusicGame"] = std::make_unique<azur_promilia::PageMusicGame>(il2cpp_);
  pages_["pagePetBox"] = std::make_unique<azur_promilia::PagePetBox>(il2cpp_);
  pages_["PageShopUI"] = std::make_unique<azur_promilia::PageShopUI>(il2cpp_);
  pages_["pageSoulEssencePreview"] =
      std::make_unique<azur_promilia::PageSoulEssencePreview>(il2cpp_);
  pages_["pageSoulEssenceUpgrade"] =
      std::make_unique<azur_promilia::PageSoulEssenceUpgrade>(il2cpp_);
  pages_["pageStarJourney"] = std::make_unique<azur_promilia::PageStarJourney>(il2cpp_);
}

void AzurPromiliaPageManager::OnPagePreOpen(const std::string& page_name, void* raw_page_name) {
  const auto page_entry = pages_.find(page_name);
  if (page_entry != pages_.end()) {
    void* page = il2cpp_->UIManager_GetPage(raw_page_name);
    page_entry->second->OnPreOpen(page);
  }
}

void AzurPromiliaPageManager::OnPageClosed(const std::string& page_name) {
  const auto page_entry = pages_.find(page_name);
  if (page_entry != pages_.end()) {
    page_entry->second->OnClosed();
  }
}

}  // namespace unideskinput
