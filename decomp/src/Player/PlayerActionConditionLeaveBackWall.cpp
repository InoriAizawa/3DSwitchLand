#include "Player/PlayerActionConditionLeaveBackWall.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

bool PlayerActionConditionLeaveBackWall::isMet()
{
    sead::Vector3f inputDir;
    PlayerCollisionHit wallHit;
    PlayerCollision* collision = mCollision;
    if (collision->isTouchBackWall()) {
        mNoWallFrame = 0;
        PlayerInput* input = mInput;
        sead::Vector3f* moveInput = &input->getMoveInput();
        f32 inputX = moveInput->x;
        f32 inputY = moveInput->y;
        f32 inputZ = moveInput->z;
        if (__builtin_sqrtf(inputX * inputX + inputY * inputY + inputZ * inputZ) <= 0.7f) {
            mInputAwayFrame = 0;
        } else {
            PlayerInput* input2 = mInput;
            sead::Vector3f* awayInput = &input2->getMoveInput();
            f32 awayInputX = awayInput->x;
            f32 awayInputY = awayInput->y;
            inputDir.z = awayInput->z;
            inputDir.x = awayInputX;
            inputDir.y = awayInputY;
            al::normalize(&inputDir);
            wallHit.mNormal.x = 0.0f;
            wallHit.mNormal.y = 0.0f;
            wallHit.mNormal.z = 0.0f;
            wallHit.mFloorCode = 0;
            wallHit.mWallCode = 0;
            wallHit.mSoundCode = 0;
            wallHit.mCollisionParts = NULL;
            PlayerCollision* collision2 = mCollision;
            collision2->getBackWallHit(&wallHit);
            if (wallHit.mNormal.x * inputDir.x + wallHit.mNormal.y * inputDir.y + wallHit.mNormal.z * inputDir.z > 0.70710677f) {
                mInputAwayFrame++;
                PlayerConst* playerConst = rp::getPlayerConst();
                f32 endInputFrame = playerConst->getWallSlideEndInputFrame();
                if (endInputFrame < (f32)(u32)mInputAwayFrame) return true;
            }
        }
    } else {
        s32 noWallFrame = mNoWallFrame + 1;
        mNoWallFrame = noWallFrame;
        if ((u32)noWallFrame >= 4) return true;
    }
    return false;
}

void PlayerActionConditionLeaveBackWall::setup()
{
    mInputAwayFrame = 0;
    mNoWallFrame = 0;
}

PlayerActionConditionLeaveBackWall::PlayerActionConditionLeaveBackWall(PlayerInput* input, PlayerCollision* collision)
{
    mInputAwayFrame = 0;
    mInput = input;
    mCollision = collision;
    mNoWallFrame = 0;
}
