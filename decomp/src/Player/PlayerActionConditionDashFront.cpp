#include "Player/PlayerActionConditionDashFront.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

bool PlayerActionConditionDashFront::isMet()
{
    sead::Vector3f inputDir;
    s32 noDashFrame;
    PlayerInput* input = mInput;
    sead::Vector3f* moveInput = &input->getMoveInput();
    f32 inputX = moveInput->x;
    f32 inputY = moveInput->y;
    inputDir.z = moveInput->z;
    inputDir.x = inputX;
    inputDir.y = inputY;
    al::normalizeOrZero(&inputDir);
    PlayerInput* input2 = mInput;
    bool isMove = input2->isMove();
    if (isMove) {
        PlayerInput* input3 = mInput;
        bool isHoldDash = input3->isHoldDash();
        if (isHoldDash) {
            sead::Vector3f* frontVec = &mProperty->mFrontVec;
            if (inputDir.x * frontVec->x + inputDir.y * frontVec->y + inputDir.z * frontVec->z > 0.70710677f) {
                noDashFrame = 0;
                goto L29;
            }
        }
    }
    noDashFrame = mNoDashFrame + 1;
L29:;
    mNoDashFrame = noDashFrame;
    PlayerConst* playerConst = rp::getPlayerConst();
    s32 dashFrontKeepFrame = playerConst->getDashFrontKeepFrame();
    return (u32)dashFrontKeepFrame >= (u32)mNoDashFrame ? 1 : 0;
}

void PlayerActionConditionDashFront::setup()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    mNoDashFrame = playerConst->getDashFrontKeepFrame() + 1;
}

PlayerActionConditionDashFront::PlayerActionConditionDashFront(PlayerInput* input, PlayerProperty* property)
{
    mInput = input;
    mProperty = property;
    mNoDashFrame = 0;
}
