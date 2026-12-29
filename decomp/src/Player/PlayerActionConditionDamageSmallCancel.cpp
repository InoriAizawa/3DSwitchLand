#include "Player/PlayerActionConditionDamageSmallCancel.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool PlayerActionConditionDamageSmallCancel::isMet()
{
    mFrame = (s32)mFrame + 1;
    PlayerCollision* collision = mCollision;
    bool result = collision->isOnGround();
    if (result) {
        PlayerConst* playerConst = rp::getPlayerConst();
        s32 damageSmallCancelFrame = playerConst->getDamageSmallCancelFrame();
        if (mFrame > (u32)damageSmallCancelFrame) {
            PlayerInput* input = mInput;
            sead::Vector3f* moveInput = &input->getMoveInput();
            f32 inputX = moveInput->x;
            f32 inputY = moveInput->y;
            f32 inputZ = moveInput->z;
            if (__builtin_sqrtf(inputX * inputX + inputY * inputY + inputZ * inputZ) >= 0.1f) {
                result = true;
                return result;
            }
        }
        result = false;
    }
    return result;
}

void PlayerActionConditionDamageSmallCancel::setup()
{
    mFrame = 0;
}

PlayerActionConditionDamageSmallCancel::PlayerActionConditionDamageSmallCancel(PlayerCollision* collision, PlayerInput* input, IUsePlayerActionEnd* action)
{
    mCollision = collision;
    mFrame = 0;
    mInput = input;
    mAction = action;
}
