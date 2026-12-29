#include "Player/PlayerActionConditionActionEndStandUp.hpp"

#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerStandUpChecker.hpp"
#include "Types.hpp"

PlayerActionConditionActionEndStandUp::PlayerActionConditionActionEndStandUp(IUsePlayerActionEnd* action, PlayerCollision* collision, PlayerStandUpChecker* standUpChecker)
{
    mAction = action;
    mCollision = collision;
    mStandUpChecker = standUpChecker;
}

bool PlayerActionConditionActionEndStandUp::isMet()
{
    s32 isConditionMet;
    IUsePlayerActionEnd* action = mAction;
    if (action->isEnd()) {
        PlayerCollision* collision = mCollision;
        if (collision->isOnGround()) {
            PlayerStandUpChecker* standUpChecker = mStandUpChecker;
            if (standUpChecker->isEnableStandUp()) {
                isConditionMet = 1;
                return isConditionMet;
            }
        }
    }
    isConditionMet = 0;
    return isConditionMet;
}
