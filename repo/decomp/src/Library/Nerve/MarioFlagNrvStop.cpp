#include "Library/Nerve/MarioFlagNrvStop.hpp"

#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/MarioFlag.hpp"

void MarioFlagNrvStop::execute(al::NerveKeeper* a1)
{
    MarioFlag* host = (MarioFlag*)a1->mHost;
    if (!al::isActionEnd(host)) return;
    al::tryStartAction(host, "Wait");
}
