#include "MapObj/WaterFlowChecker.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerWaterFlow.hpp"
#include "Types.hpp"

PlayerWaterFlow::PlayerWaterFlow(WaterFlowChecker* flowChecker)
{
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mFlowChecker = flowChecker;
    mVelocity.z = z;
    mVelocity.x = x;
    mVelocity.y = y;
}

sead::Vector3f& PlayerWaterFlow::getWaterFlow()
{
    return mVelocity;
}
