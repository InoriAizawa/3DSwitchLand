#include "Player/PlayerActionConditionActionCancelMove.hpp"

#include "Player/PlayerCollision.hpp"
#include "Player/PlayerInput.hpp"
#include "Types.hpp"

bool PlayerActionConditionActionCancelMove::isMet()
{
    s32 result;
    IUsePlayerActionCancel* action = mAction;
    if (action->isEnableCancel()) {
        PlayerInput* input = mInput;
        if (input->isMove()) {
            PlayerCollision* collision = mCollision;
            if (collision->isOnGround()) {
                result = 1;
                return result;
            }
        }
    }
    result = 0;
    return result;
}

PlayerActionConditionActionCancelMove::PlayerActionConditionActionCancelMove(PlayerInput* input, PlayerCollision* collision, IUsePlayerActionCancel* action)
{
    mInput = input;
    mCollision = collision;
    mAction = action;
}
