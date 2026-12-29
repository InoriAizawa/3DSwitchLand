#include "Library/Rail/RailRiderIsReachedGoal.hpp"

#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Rail/Rail.hpp"
#include "MapObj/BalanceTruckTilt.hpp"

bool al::isRailReachedGoal(al::LiveActor* actor)
{
    return actor->mRailKeeper->mRailRider->isReachedGoal();
}

bool al::RailRider::isReachedGoal()
{
    if (mRail->mIsClosed || !al::isNearZero(mCoord, 0.001f)) {
        al::Rail* rail = mRail;
        if (rail->mIsClosed || !al::isNearZero(mCoord - rail->getTotalLength(), 0.001f)) return false;
    }
    return true;
}
