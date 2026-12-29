#include "Player/PlayerActionConditionStop.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

bool PlayerActionConditionStop::isMet()
{
    sead::Vector3f horizontalVelocity;
    PlayerProperty* property = mProperty;
    al::verticalizeVec(&horizontalVelocity, property->mOppositeGravity, property->mVelocity);
    f32 velocityX = horizontalVelocity.x;
    f32 velocityY = horizontalVelocity.y;
    f32 velocityZ = horizontalVelocity.z;
    return __builtin_sqrtf(velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ) <= 0.1f ? 1 : 0;
}

PlayerActionConditionStop::PlayerActionConditionStop(PlayerProperty* property)
{
    mProperty = property;
}
