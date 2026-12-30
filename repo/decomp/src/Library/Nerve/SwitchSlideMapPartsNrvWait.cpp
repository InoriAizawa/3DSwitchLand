#include "Library/Nerve/SwitchSlideMapPartsNrvWait.hpp"

#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/SwitchSlideMapParts.hpp"

const char* SwitchSlideMapPartsNrvWait::getActionName()
{
    return "Wait";
}

void SwitchSlideMapPartsNrvWait::execute(al::NerveKeeper* nerveKeeper)
{
    SwitchSlideMapParts* host = (SwitchSlideMapParts*)nerveKeeper->mHost;
    if (!al::isFirstStep(host)) return;
    al::validateClipping(host);
}
