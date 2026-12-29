#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WooGanSandNrvDeath.hpp"
#include "MapObj/AppearStepNrvEndTypes.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Raw.hpp"

void NrvAppearStep::AppearStepNrvEnd::execute(al::NerveKeeper* a1)
{
    WooGanSandNrvDeath* host = (WooGanSandNrvDeath*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    al::validateClipping((al::LiveActor*)host);
    vcall<void>(host, 0x14);
}
