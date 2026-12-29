#include "Player/PlayerActionConditionStore.hpp"

#include "Player/PlayerActionCondition.hpp"

bool PlayerActionConditionStore::isMet()
{
    PlayerActionCondition* condition = mCondition;
    bool v = condition->isMet();
    mIsMet = v;
    return v;
}

void PlayerActionConditionStore::setup()
{
    PlayerActionCondition* condition = mCondition;
    condition->setup();
}

PlayerActionConditionStore::PlayerActionConditionStore(PlayerActionCondition* condition)
{
    mIsMet = false;
    mCondition = condition;
}
