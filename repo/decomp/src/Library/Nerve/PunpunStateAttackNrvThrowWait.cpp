#include "Library/Nerve/PunpunStateAttackNrvThrowWait.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerWanderAreaTarget.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunStateAttackNrvThrowWait::execute(al::NerveKeeper* a1)
{
    PunpunStateAttack* host = (PunpunStateAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mPunpun, "ThrowWait");
    if (rp::isAnyBoomerangAlive(host->mBoomerangs)) return;
    host->kill();
}
