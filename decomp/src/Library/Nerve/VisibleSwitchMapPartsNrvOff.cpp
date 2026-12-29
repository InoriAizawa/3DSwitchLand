#include "Library/Nerve/VisibleSwitchMapPartsNrvOff.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/VisibleSwitchMapParts.hpp"

void VisibleSwitchMapPartsNrvOff::execute(al::NerveKeeper* a1)
{
    VisibleSwitchMapParts* host = (VisibleSwitchMapParts*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::validateClipping(host);
        al::tryStartActionIfExist(host, "Off");
        if (!host->mFlags.mIsHideModel) al::hideModel(host);
    }
}
