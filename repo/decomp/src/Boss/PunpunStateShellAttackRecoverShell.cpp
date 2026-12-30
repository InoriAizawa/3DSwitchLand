#include "Boss/PunpunStateShellAttackRecoverShell.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/SphereHitInfo.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvRecoverShell.hpp"

bool PunpunStateShellAttack::isStartRecoverShell()
{
    if (!al::isNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvRecoverShell) || (!al::isFirstStep((al::IUseNerve*)this) && !al::isNewNerve((al::IUseNerve*)this))) return false;
    return true;
}
