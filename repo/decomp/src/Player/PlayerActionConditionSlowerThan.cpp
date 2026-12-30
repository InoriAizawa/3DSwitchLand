#include "Player/PlayerActionConditionSlowerThan.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

bool PlayerActionConditionSlowerThan::isMet()
{
    sead::Vector3f vector;
    PlayerProperty* property = mProperty;
    al::verticalizeVec(&vector, property->mOppositeGravity, property->mVelocity);
    f32 x5 = vector.x;
    f32 y = vector.y;
    f32 z = vector.z;
    return x5 * x5 + y * y + z * z < mSquaredSpeed ? 1 : 0;
}

PlayerActionConditionSlowerThan::PlayerActionConditionSlowerThan(PlayerProperty* property, f32 speed)
{
    mProperty = property;
    mSquaredSpeed = speed * speed;
}
