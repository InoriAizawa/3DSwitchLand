#include "Player/PlayerActionConditionInWaterFlow.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Player/PlayerWaterFlow.hpp"

bool PlayerActionConditionInWaterFlow::isMet()
{
    PlayerWaterFlow* waterFlow = mWaterFlow;
    return al::isNearZero(waterFlow->getWaterFlow(), 0.001f) ^ 1;
}

PlayerActionConditionInWaterFlow::PlayerActionConditionInWaterFlow(PlayerWaterFlow* waterFlow)
{
    mWaterFlow = waterFlow;
}
