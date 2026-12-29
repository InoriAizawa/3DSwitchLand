#include "Player/PlayerActionConditionTriggerPaddle.hpp"

#include "Player/PlayerInput.hpp"

bool PlayerActionConditionTriggerPaddle::isMet()
{
    PlayerInput* input = mInput;
    return input->isTriggerPaddle();
}
