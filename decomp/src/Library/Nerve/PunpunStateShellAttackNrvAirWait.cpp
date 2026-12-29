#include "Library/Nerve/PunpunStateShellAttackNrvAirWait.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/PunpunStateShellAttackParam.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvFall.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunStateShellAttackNrvAirWait::execute(al::NerveKeeper* a1)
{
    PunpunStateShellAttack* host = (PunpunStateShellAttack*)a1->mHost;
    if (al::isGreaterEqualStep((al::IUseNerve*)host, *host->mParam->mAirWaitStep)) al::setNerve((al::LiveActor*)host, &sPunpunStateShellAttackNrvFall);
    host->updateSpin();
}
