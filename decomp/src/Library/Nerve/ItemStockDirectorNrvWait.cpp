#include "Library/Nerve/ItemStockDirectorNrvWait.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/CoinCharger.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStock.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStockEnd.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStockEndIntroduce.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStockIntroduce.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PuppetFunction.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void ItemStockDirectorNrvStock::execute(al::NerveKeeper* a1)
{
    ((ItemStockDirector*)a1->mHost)->exeStock();
}

// The item flies to its button on the lower screen.
void ItemStockDirector::exeStock()
{
    f32 rate = al::calcNerveRate((al::IUseNerve*)this, 8);
    f32 rateFromMiddle = rate - 0.5f;
    al::lerpVec(&mStockTrans, mStockTrans, sItemStockTransMiddle, al::easeIn(1.0f + rateFromMiddle * rateFromMiddle * -4.0f));
    al::lerpVec(&mStockTrans, mStockTrans, sItemStockTransEnd, al::easeIn(rate));
    if (al::isStep((al::IUseNerve*)this, 2)) {
        al::IUseAudioKeeper* button = (al::IUseAudioKeeper*)(void*)mButton;
        if (button) button = (al::IUseAudioKeeper*)((u8*)button + 0x4);
        al::startSeByName(button, "SeSyItemStockGotAfter");
    }
    if (al::isStep((al::IUseNerve*)this, 2)) {
        al::IUseAudioKeeper* button2 = (al::IUseAudioKeeper*)(void*)mButton;
        if (button2) button2 = (al::IUseAudioKeeper*)((u8*)button2 + 0x4);
        al::startSeByName(button2, "SeSyItemGoIntoStock");
    }
    CoinCharger* coinCharger = mCoinCharger;
    if (coinCharger) coinCharger->updateNerve();
    if (!al::isStep((al::IUseNerve*)this, 8)) return;
    al::IUseEffectKeeper* button3 = (al::IUseEffectKeeper*)(void*)mButton;
    if (button3) button3 = (al::IUseEffectKeeper*)((u8*)button3 + 0x8);
    al::deleteEffect(button3, "Blur");
    if (!al::isNerve((al::LiveActor*)this, &sItemStockDirectorNrvStockIntroduce)) {
        al::setNerve((al::LiveActor*)this, &sItemStockDirectorNrvStockEnd);
        return;
    }
    al::setNerve((al::LiveActor*)this, &sItemStockDirectorNrvStockEndIntroduce);
}

void ItemStockDirectorNrvStock::executeOnEnd(al::NerveKeeper* a1)
{
    al::IUseEffectKeeper* button = (al::IUseEffectKeeper*)(void*)((ItemStockDirector*)a1->mHost)->mButton;
    if (button) button = (al::IUseEffectKeeper*)((u8*)button + 0x8);
    al::deleteEffect(button, "Blur");
}

void ItemStockDirectorNrvWait::execute(al::NerveKeeper* a1)
{
    CoinCharger* coinCharger = ((ItemStockDirector*)a1->mHost)->mCoinCharger;
    if (!coinCharger) return;
    coinCharger->updateNerve();
}

void ItemStockDirectorNrvStockIntroduce::executeOnEnd(al::NerveKeeper* a1)
{
    al::IUseEffectKeeper* button = (al::IUseEffectKeeper*)(void*)((ItemStockDirector*)a1->mHost)->mButton;
    if (button) button = (al::IUseEffectKeeper*)((u8*)button + 0x8);
    al::deleteEffect(button, "Blur");
}

void ItemStockDirectorNrvStockIntroduce::execute(al::NerveKeeper* a1)
{
    ((ItemStockDirector*)a1->mHost)->exeStock();
}
