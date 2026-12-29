#include "Player/PlayerActionConditionHoldSquat.hpp"

#include "Player/PlayerInput.hpp"

bool PlayerActionConditionHoldSquat::isMet()
{
    PlayerInput* input = mInput;
    return input->isHoldSquat();
}

PlayerActionConditionHoldSquat::PlayerActionConditionHoldSquat(PlayerInput* input)
{
    mInput = input;
}
