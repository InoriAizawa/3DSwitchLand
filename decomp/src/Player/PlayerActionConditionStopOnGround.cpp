#include "Player/PlayerActionConditionStopOnGround.hpp"

#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

bool PlayerActionConditionStopOnGround::isMet()
{
    s32 isStop;
    PlayerCollision* collision = mCollision;
    if (collision->isOnGround() && !rp::isPlayerVelocityUp(mProperty)) {
        PlayerInput* input = mInput;
        if (!input->isMove()) {
            isStop = 1;
            return isStop;
        }
    }
    isStop = 0;
    return isStop;
}

PlayerActionConditionStopOnGround::PlayerActionConditionStopOnGround(PlayerProperty* property, PlayerInput* input, PlayerCollision* collision)
{
    mProperty = property;
    mInput = input;
    mCollision = collision;
}
