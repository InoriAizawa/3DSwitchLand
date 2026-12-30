#include "Math/Vector.hpp"
#include "Player/PlayerMoveDistance.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

PlayerMoveDistance::PlayerMoveDistance(PlayerProperty* property)
{
    mProperty = property;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mPosition.x = sead::Vector3f::zero.x;
    mPosition.y = y;
    mPosition.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mMoveDistance.x = sead::Vector3f::zero.x;
    mMoveDistance.y = y2;
    mMoveDistance.z = z2;
    mIsReset = true;
}

sead::Vector3f& PlayerMoveDistance::getMoveDistance()
{
    return mMoveDistance;
}
