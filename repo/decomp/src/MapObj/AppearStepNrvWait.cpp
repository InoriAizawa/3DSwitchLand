#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WooGanSandNrvDeath.hpp"
#include "MapObj/AppearStepNrvWaitTypes.hpp"
#include "MapObj/BalanceTruckTilt.hpp"

void NrvAppearStep::AppearStepNrvWait::execute(al::NerveKeeper* a1)
{
    WooGanSandNrvDeath* host = (WooGanSandNrvDeath*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    al::validateClipping((al::LiveActor*)host);
}
