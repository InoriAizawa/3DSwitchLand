#include "Library/Nerve/PunpunStateShellAttackNrvLand.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/PunpunStateShellAttackParam.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvJumpStart.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvSpinSign.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunStateShellAttackNrvLand::execute(al::NerveKeeper* a1)
{
    PunpunStateShellAttack* host = (PunpunStateShellAttack*)a1->mHost;
    host->updateSpin();
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, *host->mParam->mLandWaitStep)) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateShellAttackNrvJumpStart);
}
