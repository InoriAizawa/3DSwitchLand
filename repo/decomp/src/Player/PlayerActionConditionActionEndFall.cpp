#include "Player/PlayerActionConditionActionEndFall.hpp"

#include "Player/PlayerCollision.hpp"
#include "Types.hpp"

PlayerActionConditionActionEndFall::PlayerActionConditionActionEndFall(IUsePlayerActionEnd* action, PlayerCollision* collision)
{
    mAction = action;
    mCollision = collision;
}

bool PlayerActionConditionActionEndFall::isMet()
{
    s32 isConditionMet;
    IUsePlayerActionEnd* action = mAction;
    if (action->isEnd()) {
        PlayerCollision* collision = mCollision;
        if (!collision->isOnGround()) {
            isConditionMet = 1;
            return isConditionMet;
        }
    }
    isConditionMet = 0;
    return isConditionMet;
}
