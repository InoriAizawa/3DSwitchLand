#include "Library/Nerve/VisibleSwitchMapPartsNrvOn.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/VisibleSwitchMapParts.hpp"

void VisibleSwitchMapPartsNrvOn::execute(al::NerveKeeper* a1)
{
    VisibleSwitchMapParts* host = (VisibleSwitchMapParts*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::validateClipping(host);
    al::tryStartActionIfExist(host, "On");
}
