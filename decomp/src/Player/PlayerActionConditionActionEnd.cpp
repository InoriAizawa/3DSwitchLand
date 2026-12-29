#include "Player/PlayerActionConditionActionEnd.hpp"

#include "Player/PlayerActionConditionActionEndFall.hpp"

bool PlayerActionConditionActionEnd::isMet()
{
    IUsePlayerActionEnd* action = mAction;
    return action->isEnd();
}

PlayerActionConditionActionEnd::PlayerActionConditionActionEnd(IUsePlayerActionEnd* action)
{
    mAction = action;
}
