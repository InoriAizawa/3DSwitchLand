#include "Library/Nerve/PunpunStateDownNrvInterval.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateDown.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PunpunStateDownNrvInterval::execute(al::NerveKeeper* a1)
{
    PunpunStateDown* host = (PunpunStateDown*)a1->mHost;
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, field<s32>(host->mParam->mInterval, 0x0))) return;
    host->kill();
}
