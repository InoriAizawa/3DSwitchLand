#include "Player/PlayerActionConditionHoldLR.hpp"

#include "Player/PlayerInput.hpp"

bool PlayerActionConditionHoldLR::isMet()
{
    PlayerInput* input = mInput;
    return input->isHoldLR();
}

PlayerActionConditionHoldLR::PlayerActionConditionHoldLR(PlayerInput* input)
{
    mInput = input;
}
