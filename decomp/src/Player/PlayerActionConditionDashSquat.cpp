#include "Player/PlayerActionConditionDashSquat.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

bool PlayerActionConditionDashSquat::isMet()
{
    s32 result;
    PlayerInput* input = mInput;
    if (input->isTriggerSquat()) {
        PlayerActionMove_4* dash = mDash;
        if (dash->isDash()) {
            PlayerConst* playerConst = rp::getPlayerConst();
            PlayerProperty* property = mProperty;
            f32 velocityX = property->mVelocity.x;
            f32 velocityY = property->mVelocity.y;
            f32 velocityZ = property->mVelocity.z;
            if (__builtin_sqrtf(velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ) > playerConst->getWalkSpeedMax()) {
                result = 1;
                return result;
            }
        }
    }
    result = 0;
    return result;
}

PlayerActionConditionDashSquat::PlayerActionConditionDashSquat(PlayerProperty* property, PlayerActionMove_4* dash, PlayerInput* input)
{
    mProperty = property;
    mDash = dash;
    mInput = input;
}
