#include "Player/PlayerActionConditionJumpAtBackWall.hpp"

#include "Player/PlayerCollision.hpp"
#include "Player/PlayerInput.hpp"
#include "Types.hpp"

bool PlayerActionConditionJumpAtBackWall::isMet()
{
    s32 isJump;
    PlayerInput* input = mInput;
    if (input->isJumpTriggeredRecently()) {
        PlayerCollision* collision = mCollision;
        if (collision->isTouchBackWall()) {
            isJump = 1;
            return isJump;
        }
    }
    isJump = 0;
    return isJump;
}

PlayerActionConditionJumpAtBackWall::PlayerActionConditionJumpAtBackWall(PlayerInput* input, PlayerCollision* collision)
{
    mInput = input;
    mCollision = collision;
}
