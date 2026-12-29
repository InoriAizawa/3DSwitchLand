#include "Library/Nerve/SnowCoverGrassNrvThaw.hpp"

#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/SnowCoverGrass.hpp"

void SnowCoverGrassNrvThaw::execute(al::NerveKeeper* a1)
{
    SnowCoverGrass* host = (SnowCoverGrass*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Thaw");
    if (!al::isActionEnd(host)) return;
    host->kill();
}
