#include "Player/PlayerActionConditionTriggerAction.hpp"

#include "Player/PlayerInput.hpp"

bool PlayerActionConditionTriggerAction::isMet()
{
    PlayerInput* input = mInput;
    return input->isActionTriggeredRecently();
}

PlayerActionConditionTriggerAction::PlayerActionConditionTriggerAction(PlayerInput* input)
{
    mInput = input;
}
