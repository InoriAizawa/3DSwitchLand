#include "Enemy/WalkerStateFall.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateFallNrvFall.hpp"
#include "Library/Nerve/WalkerStateFallNrvLand.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void WalkerStateFall::appear()
{
    al::tryStartAction(mActor, "FallLoop");
    al::setNerve((al::LiveActor*)this, &sWalkerStateFallNrvFall);
    mIsDead = false;
}

WalkerStateFall::WalkerStateFall(al::LiveActor* actor, WalkerStateParam* param)
{
    mActor = actor;
    mParam = param;
    initNerve(&sWalkerStateFallNrvFall, 0);
}

void WalkerStateFallNrvFall::execute(al::NerveKeeper* a1)
{
    WalkerStateFall* host = (WalkerStateFall*)a1->mHost;
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    if (!al::isOnGround(host->mActor, 0)) return;
    al::setNerve((al::LiveActor*)host, &sWalkerStateFallNrvLand);
}

void WalkerStateFallNrvLand::execute(al::NerveKeeper* a1)
{
    WalkerStateFall* host = (WalkerStateFall*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "Land");
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    if (!al::isActionEnd(host->mActor)) return;
    host->kill();
}
