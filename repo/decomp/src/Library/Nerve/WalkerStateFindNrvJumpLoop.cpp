#include "Library/Nerve/WalkerStateFindNrvJumpLoop.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerStateFind.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void WalkerStateFindNrvJumpLoop::execute(al::NerveKeeper* a1)
{
    WalkerStateFind* host = (WalkerStateFind*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "JumpLoop");
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    if (!al::isOnGround(host->mActor, 0)) return;
    al::setNerve((al::LiveActor*)host, &sWalkerStateFindNrvJumpEnd);
}
