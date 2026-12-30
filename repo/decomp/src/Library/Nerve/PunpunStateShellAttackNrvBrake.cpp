#include "Library/Nerve/PunpunStateShellAttackNrvBrake.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/PunpunStateShellAttackParam.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvRecoverShellStart.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/PuppetMoveInAir.hpp"

void PunpunStateShellAttackNrvBrake::execute(al::NerveKeeper* a1)
{
    PunpunStateShellAttack* host = (PunpunStateShellAttack*)a1->mHost;
    host->updateSpin();
    if (!al::isGreaterStep((al::IUseNerve*)host, *host->mParam->mBrakeStep)) return;
    al::showModel(host->mPunpun);
    al::setNerve((al::LiveActor*)host, &sPunpunStateShellAttackNrvRecoverShellStart);
}
