#include "Player/PlayerActionMove.hpp"
#include "Player/PlayerInput.hpp"

bool PlayerActionMove::isDash()
{
    PlayerInput* input = mInput;
    return input->isHoldDash();
}
