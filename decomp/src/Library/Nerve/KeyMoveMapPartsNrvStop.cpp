#include "Library/Nerve/KeyMoveMapPartsNrvStop.hpp"

#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/KeyMoveMapParts.hpp"

const char* KeyMoveMapPartsNrvStop::getActionName()
{
    return "Stop";
}

void KeyMoveMapPartsNrvStop::execute(al::NerveKeeper* a1)
{
    KeyMoveMapParts* host = (KeyMoveMapParts*)a1->mHost;
    if (!al::isFirstStep(host) || !host->mFlags.mIsInvalidClipping) return;
    al::validateClipping(host);
}
