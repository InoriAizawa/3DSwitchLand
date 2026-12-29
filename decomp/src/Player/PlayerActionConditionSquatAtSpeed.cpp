#include "Player/PlayerActionConditionSquatAtSpeed.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

bool PlayerActionConditionSquatAtSpeed::isMet()
{
    s32 result;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerInput* input = mInput;
    if (input->isTriggerSquat()) {
        PlayerProperty* property = mProperty;
        f32 velocityX = property->mVelocity.x;
        f32 velocityY = property->mVelocity.y;
        f32 velocityZ = property->mVelocity.z;
        f32 walkRate = playerConst->getSquatSpeedWalkRate();
        if (__builtin_sqrtf(velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ) > walkRate * playerConst->getWalkSpeedMax()) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}

PlayerActionConditionSquatAtSpeed::PlayerActionConditionSquatAtSpeed(PlayerProperty* property, PlayerInput* input)
{
    mProperty = property;
    mInput = input;
}
