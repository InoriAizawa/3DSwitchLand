#include "Library/Nerve/BlockStateCoinRandom10NrvWaitNextHit.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateCoinRandom10.hpp"

void BlockStateCoinRandom10NrvWaitNextHit::execute(al::NerveKeeper* a1)
{
    BlockStateCoinRandom10* host = (BlockStateCoinRandom10*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "Wait");
    host->mTimer++;
}
