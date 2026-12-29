#include "Player/PlayerActionConditionLand.hpp"

#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

bool PlayerActionConditionLand::isMet()
{
    s32 result;
    if (!rp::isPlayerVelocityUp(mProperty)) {
        PlayerCollision* collision = mCollision;
        if (collision->isOnGround()) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}

PlayerActionConditionLand::PlayerActionConditionLand(PlayerCollision* collision, PlayerProperty* property)
{
    mCollision = collision;
    mProperty = property;
}
