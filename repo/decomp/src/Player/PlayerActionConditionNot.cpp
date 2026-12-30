#include "Player/PlayerActionConditionNot.hpp"

#include "Player/PlayerActionCondition.hpp"

bool PlayerActionConditionNot::isMet()
{
    PlayerActionCondition* condition = mCondition;
    return condition->isMet() ^ 1;
}

void PlayerActionConditionNot::setup()
{
    PlayerActionCondition* condition = mCondition;
    condition->setup();
}

PlayerActionConditionNot::PlayerActionConditionNot(PlayerActionCondition* condition)
{
    mCondition = condition;
}
