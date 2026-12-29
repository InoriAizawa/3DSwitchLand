#include "Player/PlayerActionConditionHoldJump.hpp"

#include "Player/PlayerInput.hpp"

bool PlayerActionConditionHoldJump::isMet()
{
    PlayerInput* input = mInput;
    return input->isHoldJump();
}
