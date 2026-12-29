#include "Player/PlayerActionConditionInputMove.hpp"

#include "Player/PlayerInput.hpp"

bool PlayerActionConditionInputMove::isMet()
{
    PlayerInput* input = mInput;
    return input->isMove();
}

PlayerActionConditionInputMove::PlayerActionConditionInputMove(PlayerInput* input)
{
    mInput = input;
}
