#include "Library/Nerve/PunpunBoomerangNrvCatch.hpp"

#include "Boss/PunpunBoomerang.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunBoomerangNrvCatch::execute(al::NerveKeeper* a1)
{
    PunpunBoomerang* host = (PunpunBoomerang*)a1->mHost;
    al::attachToJointAndUpdate(host, host->mHost, "WristR");
}
