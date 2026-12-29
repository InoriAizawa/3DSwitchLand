#include "Player/PlayerActionConditionJumpInputBack.hpp"

#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

bool PlayerActionConditionJumpInputBack::isMet()
{
    s32 isJump;
    PlayerProperty* property = mProperty;
    if (rp::isPlayerInputBack(mInput, property, property->mFrontVec)) {
        PlayerInput* input = mInput;
        if (input->isJumpTriggeredRecently()) {
            isJump = 1;
            return isJump;
        }
    }
    isJump = 0;
    return isJump;
}

PlayerActionConditionJumpInputBack::PlayerActionConditionJumpInputBack(PlayerInput* input, PlayerProperty* property)
{
    mInput = input;
    mProperty = property;
}
