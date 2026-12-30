#include "Player/PlayerActionConditionJumpOnGround.hpp"

#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

bool PlayerActionConditionJumpOnGround::isMet()
{
    s32 isJump;
    PlayerInput* input = mInput;
    if (input->isJumpTriggeredRecently() && !rp::isPlayerVelocityUp(mProperty)) {
        PlayerCollision* collision = mCollision;
        if (collision->isOnGround()) {
            isJump = 1;
            return isJump;
        }
    }
    isJump = 0;
    return isJump;
}

PlayerActionConditionJumpOnGround::PlayerActionConditionJumpOnGround(PlayerCollision* collision, PlayerProperty* property, PlayerInput* input)
{
    mCollision = collision;
    mProperty = property;
    mInput = input;
}
