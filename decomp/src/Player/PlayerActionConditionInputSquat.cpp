#include "Player/PlayerActionConditionInputSquat.hpp"

#include "Player/PlayerInput.hpp"

bool PlayerActionConditionInputSquat::isMet()
{
    PlayerInput* input = mInput;
    return input->isHoldSquat();
}

PlayerActionConditionInputSquat::PlayerActionConditionInputSquat(PlayerInput* input)
{
    mInput = input;
}
