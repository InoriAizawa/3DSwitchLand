#include "Library/Nerve/FloaterMapPartsNrvWait.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/FloaterMapParts.hpp"

const char* FloaterMapPartsNrvWait::getActionName()
{
    return "Wait";
}

void FloaterMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    FloaterMapParts* host = (FloaterMapParts*)a1->mHost;
    host->updateRide();
    if (host->mIsAlwaysInvalidClipping) return;
    if (!al::isNearZero(host->mSpeed, 0.001f) && !al::isNearZero(host->mCoord, 0.001f) && !al::isNearZero(host->mCoord - host->mMoveDistance, 0.001f)) {
        al::invalidateClipping(host);
        return;
    }
    al::validateClipping(host);
}
