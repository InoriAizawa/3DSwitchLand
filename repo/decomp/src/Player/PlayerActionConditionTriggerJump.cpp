#include "Player/PlayerActionConditionTriggerJump.hpp"

#include "Player/PlayerInput.hpp"

bool PlayerActionConditionTriggerJump::isMet()
{
    PlayerInput* input = mInput;
    return input->isJumpTriggeredRecently();
}

PlayerActionConditionTriggerJump::PlayerActionConditionTriggerJump(PlayerInput* input)
{
    mInput = input;
}
