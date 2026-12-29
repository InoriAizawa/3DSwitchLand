#include "Library/Nerve/SnowCoverNrvBreak.hpp"

#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/SnowCover.hpp"

void SnowCoverNrvBreak::execute(al::NerveKeeper* a1)
{
    SnowCover* host = (SnowCover*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Break");
    if (!al::isActionEnd(host)) return;
    host->kill();
}
