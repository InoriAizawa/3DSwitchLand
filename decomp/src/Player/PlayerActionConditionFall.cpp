#include "Player/PlayerActionConditionFall.hpp"

#include "Player/PlayerProperty.hpp"

bool PlayerActionConditionFall::isMet()
{
    PlayerProperty* property = mProperty;
    return property->mGravity.x * property->mVelocity.x + property->mGravity.y * property->mVelocity.y + property->mGravity.z * property->mVelocity.z > 0.0f ? 1 : 0;
}
