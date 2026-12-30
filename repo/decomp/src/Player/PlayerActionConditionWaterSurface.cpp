#include "Player/PlayerActionConditionWaterSurface.hpp"

#include "Player/PlayerProperty.hpp"
#include "Player/PlayerWaterHeightChecker.hpp"

bool PlayerActionConditionWaterSurface::isMet()
{
    PlayerProperty* property = mProperty;
    if (property->mVelocity.x * property->mOppositeGravity.x + property->mVelocity.y * property->mOppositeGravity.y + property->mVelocity.z * property->mOppositeGravity.z >= 0.0f) mIsRisen = true;
    PlayerWaterHeightChecker* waterHeightChecker = mWaterHeightChecker;
    bool v = waterHeightChecker->isFoundSurface();
    if (v) {
        PlayerWaterHeightChecker* waterHeightChecker2 = mWaterHeightChecker;
        if (waterHeightChecker2->getHeight() <= 200.0f && mIsRisen) {
            v = true;
        } else {
            v = false;
        }
    }
    return v;
}

void PlayerActionConditionWaterSurface::setup()
{
    mIsRisen = false;
}

PlayerActionConditionWaterSurface::PlayerActionConditionWaterSurface(PlayerWaterHeightChecker* waterHeightChecker, PlayerProperty* property)
{
    mIsRisen = false;
    mWaterHeightChecker = waterHeightChecker;
    mProperty = property;
}
