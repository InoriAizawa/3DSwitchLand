#include "Library/Nerve/ItemStockDirectorNrvStockEndIntroduce.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/CoinCharger.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Item/StockItem.hpp"
#include "Layout/ButtonItemStock.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ItemStockDirectorNrvIntroduceWait.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStockEnd.hpp"
#include "Library/Nerve/ItemStockDirectorNrvWait.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Types.hpp"

void ItemStockDirectorNrvStockEndIntroduce::execute(al::NerveKeeper* a1)
{
    ItemStockDirector* host = (ItemStockDirector*)a1->mHost;
    CoinCharger* coinCharger = host->mCoinCharger;
    if (coinCharger) coinCharger->updateNerve();
    if (al::isStep((al::IUseNerve*)host, 5)) {
        al::IUseAudioKeeper* button = (al::IUseAudioKeeper*)(void*)host->mButton;
        if (button) button = (al::IUseAudioKeeper*)((u8*)button + 0x4);
        al::startSeByName(button, "SeSyItemStockGotEnable");
        StockItem stockItem = rp::getStockItem();
        host->mButton->startGet(stockItem);
        if (!al::isNerve((al::LiveActor*)host, &sItemStockDirectorNrvStockEndIntroduce)) {
            al::setNerve((al::LiveActor*)host, &sItemStockDirectorNrvWait);
            return;
        }
        al::setNerve((al::LiveActor*)host, &sItemStockDirectorNrvIntroduceWait);
    }
}
