#include "Library/Nerve/BlockStateCoin10NrvWaitNextHit.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateCoin10.hpp"

void BlockStateCoin10NrvWaitNextHit::execute(al::NerveKeeper* a1)
{
    BlockStateCoin10* host = (BlockStateCoin10*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "Wait");
    host->mTimer++;
}
