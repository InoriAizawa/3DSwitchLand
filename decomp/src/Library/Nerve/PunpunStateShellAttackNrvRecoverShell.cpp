#include "Library/Nerve/PunpunStateShellAttackNrvRecoverShell.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunStateShellAttackNrvRecoverShell::execute(al::NerveKeeper* a1)
{
    PunpunStateShellAttack* host = (PunpunStateShellAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mPunpun, "RecoverShell");
    if (!al::isActionEnd(host->mPunpun)) return;
    host->kill();
}
