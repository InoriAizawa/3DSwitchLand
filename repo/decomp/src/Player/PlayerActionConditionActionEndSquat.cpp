#include "Player/PlayerActionConditionActionEndSquat.hpp"

#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerStandUpChecker.hpp"

PlayerActionConditionActionEndSquat::PlayerActionConditionActionEndSquat(IUsePlayerActionEnd* action, PlayerCollision* collision, PlayerInput* input, PlayerStandUpChecker* standUpChecker)
{
    mAction = action;
    mStandUpChecker = standUpChecker;
    mCollision = collision;
    mInput = input;
}

bool PlayerActionConditionActionEndSquat::isMet()
{
    IUsePlayerActionEnd* action = mAction;
    if (action->isEnd()) {
        PlayerCollision* collision = mCollision;
        if (collision->isOnGround()) {
            PlayerInput* input = mInput;
            if (!input->isHoldSquat()) {
                PlayerStandUpChecker* standUpChecker = mStandUpChecker;
                if (standUpChecker->isEnableStandUp()) return false;
            }
            return true;
        }
    }
    return false;
}
