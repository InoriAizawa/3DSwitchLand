#include "Player/PlayerActionConditionActionCancel.hpp"

#include "Player/PlayerActionConditionActionCancelMove.hpp"

bool PlayerActionConditionActionCancel::isMet()
{
    IUsePlayerActionCancel* action = mAction;
    return action->isEnableCancel();
}

PlayerActionConditionActionCancel::PlayerActionConditionActionCancel(IUsePlayerActionCancel* action)
{
    mAction = action;
}
