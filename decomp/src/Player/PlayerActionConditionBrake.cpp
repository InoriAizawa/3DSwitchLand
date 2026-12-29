#include "Player/PlayerActionConditionBrake.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionConditionDashSquat.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

bool PlayerActionConditionBrake::isMet()
{
    sead::Vector3f inputDir;
    sead::Vector3f horizontalVelocity;
    sead::Vector3f velocityDir;
    s32 result;
    PlayerInput* input = mInput;
    sead::Vector3f* moveInput = &input->getMoveInput();
    f32 inputX = moveInput->x;
    f32 inputY = moveInput->y;
    f32 inputZ = moveInput->z;
    PlayerInput* input2 = mInput;
    f32 inputLength = __builtin_sqrtf(inputX * inputX + inputY * inputY + inputZ * inputZ);
    sead::Vector3f* newMoveInput = &input2->getMoveInput();
    f32 newInputX = newMoveInput->x;
    f32 newInputY = newMoveInput->y;
    inputDir.z = newMoveInput->z;
    inputDir.x = newInputX;
    inputDir.y = newInputY;
    al::verticalizeVec(&inputDir, mProperty->mUpVec, inputDir);
    al::normalizeOrZero(&inputDir);
    s32 isInputBack = rp::isPlayerInputBack(inputDir, mProperty->mFrontVec);
    if (inputLength > 0.9f && isInputBack == 0 && !al::isNearZero(inputDir, 0.001f)) {
        PlayerProperty* property = mProperty;
        al::verticalizeVec(&horizontalVelocity, property->mUpVec, property->mVelocity);
        velocityDir = horizontalVelocity;
        al::normalizeOrZero(&velocityDir);
        sead::Vector3f* frontVec = &mProperty->mFrontVec;
        PlayerConst* playerConst = rp::getPlayerConst();
        f32 velocityX = horizontalVelocity.x;
        f32 velocityY = horizontalVelocity.y;
        f32 velocityZ = horizontalVelocity.z;
        if (!(__builtin_sqrtf(velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ) < playerConst->getBrakeSpeedMin())) {
            f32 dirX = inputDir.x;
            f32 dirY = inputDir.y;
            f32 dirZ = inputDir.z;
            if (horizontalVelocity.x * dirX + horizontalVelocity.y * dirY + horizontalVelocity.z * dirZ >= 0.70710677f && frontVec->x * dirX + frontVec->y * dirY + frontVec->z * dirZ >= 0.70710677f) {
                PlayerConst* playerConst2 = rp::getPlayerConst();
                mValidFrame = playerConst2->getBrakeValidFrame();
                goto L67;
            }
        }
        mValidFrame = 0;
    }
L67:;
    PlayerActionMove_4* dash = mDash;
    if (!dash->isDash()) mValidFrame = 0;
    s32 validFrame = mValidFrame;
    if (inputLength >= 0.3f && isInputBack == 0) {
        if (validFrame != 0) mValidFrame = validFrame - 1;
    } else if (validFrame != 0) {
        result = 1;
        return result;
    }
    result = 0;
    return result;
}

void PlayerActionConditionBrake::setup()
{
    mValidFrame = 0;
}

PlayerActionConditionBrake::PlayerActionConditionBrake(PlayerProperty* property, PlayerInput* input, PlayerActionMove_4* dash)
{
    mProperty = property;
    mValidFrame = 0;
    mInput = input;
    mDash = dash;
}
