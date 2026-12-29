#include "MapObj/CoinPopUpGatheringObserver.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/CoinPopUpGatheringObserverNrvComplete.hpp"
#include "Library/Nerve/CoinPopUpGatheringObserverNrvDisappearCoin.hpp"
#include "Library/Nerve/CoinPopUpGatheringObserverNrvStandBy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CoinPopUpGatheringObserver::init(const al::ActorInitInfo& info)
{
    al::initExecutorMapObjMovement(this, info);
    al::initNerve(this, &sCoinPopUpGatheringObserverNrvStandBy, 0);
    al::invalidateClipping(this);
    al::initActorSeKeeper(this, sead::SafeString("CoinPopUpGatheringObserver"), 4);
    makeActorDead();
}

CoinPopUpGatheringObserver::CoinPopUpGatheringObserver(s32 coinNum)
    : al::MapObjActor("\203\122\203\103\203\223\212\304\216\213\224\217\216\350" /* コイン監視拍手 */)
{
    mGetCoinNum = 0;
    mCoinNum = coinNum;
    unk6C = 0;
    unk70 = 0;
    unk74 = 0;
}

void CoinPopUpGatheringObserverNrvStandBy::execute(al::NerveKeeper* a1)
{

}

void CoinPopUpGatheringObserverNrvDisappearCoin::execute(al::NerveKeeper* a1)
{

}

void CoinPopUpGatheringObserverNrvComplete::execute(al::NerveKeeper* a1)
{

}
