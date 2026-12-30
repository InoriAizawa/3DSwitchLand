#include "Item/ItemAppear.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CoinPopUpGatheringObserverNrvComplete.hpp"
#include "Library/Nerve/CoinPopUpGatheringObserverNrvDisappearCoin.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/CoinPopUpGatheringObserver.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void CoinPopUpGatheringObserver::onDisappearCoin()
{
    al::setNerve(this, &sCoinPopUpGatheringObserverNrvDisappearCoin);
}

void CoinPopUpGatheringObserver::onGetCoin()
{
    s32 getCoinNum = mGetCoinNum + 1;
    s32 coinNum = mCoinNum;
    mGetCoinNum = getCoinNum;
    if (coinNum <= getCoinNum) {
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyRailCoinComplete");
        al::setNerve(this, &sCoinPopUpGatheringObserverNrvComplete);
    }
}
