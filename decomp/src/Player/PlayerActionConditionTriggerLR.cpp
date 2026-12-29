#include "Player/PlayerActionConditionTriggerLR.hpp"

#include "Player/PlayerInput.hpp"

bool PlayerActionConditionTriggerLR::isMet()
{
    PlayerInput* input = mInput;
    return input->isTriggerLR();
}

PlayerActionConditionTriggerLR::PlayerActionConditionTriggerLR(PlayerInput* input)
{
    mInput = input;
}
