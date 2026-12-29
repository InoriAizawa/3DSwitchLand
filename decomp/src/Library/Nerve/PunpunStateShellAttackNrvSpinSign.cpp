#include "Library/Nerve/PunpunStateShellAttackNrvSpinSign.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvJumpStart.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunStateShellAttackNrvSpinSign::execute(al::NerveKeeper* a1)
{
    PunpunStateShellAttack* host = (PunpunStateShellAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mShell, "SpinSign");
        al::hideModel(host->mPunpun);
    }
    if (!al::isActionEnd(host->mShell)) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateShellAttackNrvJumpStart);
}
