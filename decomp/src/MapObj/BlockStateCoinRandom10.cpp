#include "MapObj/BlockStateCoinRandom10.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/BlockStateCoinRandom10NrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void BlockStateCoinRandom10::init()
{
    initNerve(&sBlockStateCoinRandom10NrvWait, 0);
}

void BlockStateCoinRandom10::appear()
{
    mIsDead = false;
    mTimer = 0;
    mCoinNum = 0;
    al::setNerve((al::LiveActor*)this, &sBlockStateCoinRandom10NrvWait);
}

BlockStateCoinRandom10::BlockStateCoinRandom10(al::LiveActor* actor)
{
    mTimer = 0;
    mActor = actor;
    mCoinNum = 0;
    mMaxCoinNum = 0xA;
    mHitInterval = 3;
    unk20 = 0;
}

void BlockStateCoinRandom10NrvWait::execute(al::NerveKeeper* a1)
{
    BlockStateCoinRandom10* host = (BlockStateCoinRandom10*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    al::tryStartAction(host->mActor, "Wait");
}
