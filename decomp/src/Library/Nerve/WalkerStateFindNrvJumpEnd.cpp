#include "Library/Nerve/WalkerStateFindNrvJumpEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerStateFind.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void WalkerStateFindNrvJumpEnd::execute(al::NerveKeeper* a1)
{
    WalkerStateFind* host = (WalkerStateFind*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "JumpEnd");
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    if (!al::isActionEnd(host->mActor)) return;
    host->kill();
}
