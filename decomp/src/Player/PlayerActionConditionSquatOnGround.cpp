#include "Player/PlayerActionConditionSquatOnGround.hpp"

#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

bool PlayerActionConditionSquatOnGround::isMet()
{
    s32 isSquat;
    PlayerInput* input = mInput;
    if (input->isHoldSquat() && !rp::isPlayerVelocityUp(mProperty)) {
        PlayerCollision* collision = mCollision;
        if (collision->isOnGround()) {
            isSquat = 1;
            return isSquat;
        }
    }
    isSquat = 0;
    return isSquat;
}

PlayerActionConditionSquatOnGround::PlayerActionConditionSquatOnGround(PlayerCollision* collision, PlayerProperty* property, PlayerInput* input)
{
    mCollision = collision;
    mProperty = property;
    mInput = input;
}
