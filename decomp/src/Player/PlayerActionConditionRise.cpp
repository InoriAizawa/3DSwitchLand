#include "Player/PlayerActionConditionRise.hpp"

#include "Player/PlayerProperty.hpp"

bool PlayerActionConditionRise::isMet()
{
    PlayerProperty* property = mProperty;
    return property->mOppositeGravity.x * property->mVelocity.x + property->mOppositeGravity.y * property->mVelocity.y + property->mOppositeGravity.z * property->mVelocity.z > 0.0f ? 1 : 0;
}

PlayerActionConditionRise::PlayerActionConditionRise(PlayerProperty* property)
{
    mProperty = property;
}
