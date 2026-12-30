#include "MapObj/BlockStateCoin10.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/BlockStateCoin10NrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Types.hpp"

void BlockStateCoin10::init()
{
    initNerve(&sBlockStateCoin10NrvWait, 0);
}

void BlockStateCoin10::appear()
{
    mIsDead = false;
    mTimer = 0;
    mCoinNum = 0;
    al::setNerve((al::LiveActor*)this, &sBlockStateCoin10NrvWait);
}

BlockStateCoin10::BlockStateCoin10(al::LiveActor* actor)
{
    mTimer = 0;
    mActor = actor;
    mCoinNum = 0;
    mMaxCoinNum = 0xA;
    mHitInterval = 3;
    mAppearFunctor = NULL;
}

void BlockStateCoin10NrvWait::execute(al::NerveKeeper* a1)
{
    BlockStateCoin10* host = (BlockStateCoin10*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    al::tryStartAction(host->mActor, "Wait");
}
