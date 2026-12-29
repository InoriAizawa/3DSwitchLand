#include "Player/PlayerInputParts.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerInput.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003C6A04[];

// Pulls the stick's direction toward the nearest of eight.
void PlayerInput::snapStick(sead::Vector2f* stick)
{
    sead::Vector2f stickDir;
    f32 axisRange;
    f32 diagonalRange;
    f32 snappedQuadrantAngle;
    stickDir = *stick;
    bool isZero = al::normalizeOrZero(&stickDir);
    if (!isZero) {
        f32 dirX = 1.0f * stickDir.x + 0.0f * stickDir.y;
        if (dirX < -1.0f) {
            dirX = -1.0f;
        } else if (dirX > 1.0f) {
            dirX = 1.0f;
        }
        f32 angle = acosF(dirX);
        al::LiveActor* actor = mActor;
        s32 quadrant = toUInt(angle / 1.5707964f);
        f32 quadrantAngle = angle - (f32)(u32)quadrant * 1.5707964f;
        if (actor && al::isInAreaObj("PlayerInclinedControlArea", al::getTrans(actor))) {
            axisRange = 0.20420352f;
            diagonalRange = 0.31415927f;
        } else {
            axisRange = 0.31415927f;
            diagonalRange = 0.20420352f;
        }
        f32 nextAxisStart = 1.5707964f - axisRange;
        f32 diagonalEnd = 0.7853982f + diagonalRange;
        if (nextAxisStart < quadrantAngle) {
            snappedQuadrantAngle = 1.5707964f;
        } else if (!(diagonalEnd < quadrantAngle)) {
            snappedQuadrantAngle = 0.7853982f - diagonalRange < quadrantAngle ? 0.7853982f : (!(quadrantAngle > axisRange) ? 0.0f : (quadrantAngle - axisRange) * 0.7853982f / (nextAxisStart - diagonalEnd));
        } else {
            snappedQuadrantAngle = (quadrantAngle - diagonalEnd) * 0.7853982f / (nextAxisStart - diagonalEnd) + 0.7853982f;
        }
        f32 stickY = stick->y;
        f32 snappedAngle = snappedQuadrantAngle + (f32)(u32)quadrant * 1.5707964f;
        f32 stickX = stick->x;
        f32 stickLength = __builtin_sqrtf(stickX * stickX + stickY * stickY);
        f32 cosAngle = cosF(snappedAngle);
        f32 lastStickY = stick->y;
        stick->x = cosAngle * stickLength;
        if (!(lastStickY >= 0.0f)) {
            stick->y = -sinF(snappedAngle) * stickLength;
            return;
        }
        stick->y = sinF(snappedAngle) * stickLength;
    }
}

void PlayerInput::resetTriggerFrames()
{
    mJumpTriggerFrame = 5;
    mActionTriggerFrame = 5;
}

void PlayerInput::clear()
{
    mIsMove = false;
    mMoveInput.x = 0.0f;
    mMoveInput.y = 0.0f;
    mMoveInput.z = 0.0f;
    mRawMoveInput.x = 0.0f;
    mRawMoveInput.y = 0.0f;
    mRawMoveInput.z = 0.0f;
    mStick.x = 0.0f;
    mStick.y = 0.0f;
    mIsHoldJump = false;
    mIsTriggerDash = false;
    mIsHoldDash = false;
    mIsTriggerSquat = false;
    mIsHoldSquat = false;
    mIsTriggerStatue = false;
    mIsHoldStatue = false;
    mIsTriggerThrow = false;
    mIsTriggerTailAttack = false;
    mIsTriggerPaddle = false;
    mIsHoldPaddle = false;
    mIsTriggerLR = false;
    mIsHoldLR = false;
    mIsHoldAction = false;
    mJumpTriggerFrame = 5;
    mActionTriggerFrame = 5;
}

void PlayerInput::correctStick(sead::Vector2f* stick)
{
    sead::Vector2f xSnappedStick;
    al::LiveActor* actor = mActor;
    if (!actor || !al::isInAreaObj("StickSnapOffArea", al::getTrans(actor))) {
        if (!(mAlongWallRate > 0.0f)) {
            al::LiveActor* actor2 = mActor;
            if (actor2 && al::isInAreaObj("PlayerWidenStickXSnapArea", al::getTrans(actor2))) {
                PlayerCollision* collision = mCollision;
                if (!collision->isOnGround()) {
                    snapStickX(stick);
                    return;
                }
            }
            snapStick(stick);
            return;
        }
        xSnappedStick = *stick;
        if (stick->y > 0.0f) snapStickX(&xSnappedStick);
        snapStick(stick);
        f32 alongWallRate = mAlongWallRate;
        f32 stickRate = 1.0f - alongWallRate;
        f32 blendedY = stick->y * stickRate + xSnappedStick.y * alongWallRate;
        stick->x = stick->x * stickRate + xSnappedStick.x * alongWallRate;
        stick->y = blendedY;
    }
}

// Widens the ranges in which the stick counts as pushed straight to a side or straight up or down.
void PlayerInput::snapStickX(sead::Vector2f* stick)
{
    sead::Vector2f stickDir;
    f32 snappedAngle;
    stickDir = *stick;
    if (!al::normalizeOrZero(&stickDir)) {
        f32 dirX = 1.0f * stickDir.x + 0.0f * stickDir.y;
        if (dirX < -1.0f) {
            dirX = -1.0f;
        } else if (dirX > 1.0f) {
            dirX = 1.0f;
        }
        f32 angle = acosF(dirX);
        if (angle <= 0.87266463f) {
            snappedAngle = 0.0f;
        } else {
            snappedAngle = 1.5707964f;
            if (angle >= 1.3962635f) {
                if (angle > 1.7453293f) {
                    if (angle >= 2.268928f) {
                        snappedAngle = 3.1415927f;
                    } else {
                        f32 backAngle = (angle - 1.7453293f) * 3.1415927f * 0.5f * 1.9098593f;
                        if (backAngle < 0.0f) {
                            backAngle = 0.0f;
                        } else if (backAngle > snappedAngle) {
                            backAngle = snappedAngle;
                        }
                        snappedAngle = backAngle + snappedAngle;
                    }
                }
            } else {
                f32 frontAngle = (angle - 0.87266463f) * 3.1415927f * 0.5f * 1.9098591f;
                if (frontAngle < 0.0f) {
                    frontAngle = 0.0f;
                } else if (frontAngle > snappedAngle) {
                    frontAngle = snappedAngle;
                }
                snappedAngle = frontAngle;
            }
        }
        f32 stickX = stick->x;
        f32 stickY = stick->y;
        f32 stickLength = __builtin_sqrtf(stickX * stickX + stickY * stickY);
        f32 cosAngle = cosF(snappedAngle);
        f32 lastStickY = stick->y;
        stick->x = cosAngle * stickLength;
        f32 finalAngle = snappedAngle;
        if (!(lastStickY >= 0.0f)) {
            stick->y = -sinF(finalAngle) * stickLength;
            return;
        }
        stick->y = sinF(finalAngle) * stickLength;
    }
}

PlayerInput::PlayerInput()
{
    field<s32>(this, 0x8) = (s32)data_003C6A04; // the table of its third part, which has no functions in the game
    mIsMove = false;
    mMoveInput.x = 0.0f;
    mMoveInput.y = 0.0f;
    mMoveInput.z = 0.0f;
    mRawMoveInput.x = 0.0f;
    mRawMoveInput.y = 0.0f;
    mRawMoveInput.z = 0.0f;
    mIsHoldJump = false;
    mJumpTriggerFrame = 5;
    mIsValidJump = true;
    mIsTriggerDash = false;
    mIsHoldDash = false;
    mIsTriggerSquat = false;
    mIsHoldSquat = false;
    mIsTriggerStatue = false;
    mIsHoldStatue = false;
    mIsTriggerThrow = false;
    mIsTriggerTailAttack = false;
    mIsTriggerLR = false;
    mIsHoldLR = false;
    mIsHoldAction = false;
    mActionTriggerFrame = 5;
    unk4C = 0.0f;
    unk50 = 0.0f;
    mInvalidFrame = 0;
    mActor = NULL;
    mCollision = NULL;
    mAlongWallRate = 0.0f;
    mAlongWallFrame = 0;
    mIsInvalidUntilOnGround = true;
}

sead::Vector3f& PlayerInput::getMoveInput()
{
    return mMoveInput;
}

bool PlayerInput::isTriggerDash()
{
    return mIsTriggerDash;
}

bool PlayerInput::isJumpTriggeredRecently()
{
    return mJumpTriggerFrame < 5 ? 1 : 0;
}

bool PlayerInput::isTriggerSquat()
{
    return mIsTriggerSquat;
}

bool PlayerInput::isHoldDash()
{
    return mIsHoldDash;
}

bool PlayerInput::isHoldJump()
{
    return mIsHoldJump;
}

bool PlayerInput::isTriggerStatue()
{
    return mIsTriggerStatue;
}

bool PlayerInput::isActionTriggeredRecently()
{
    return mActionTriggerFrame < 5 ? 1 : 0;
}

bool PlayerInput::isHoldSquat()
{
    return mIsHoldSquat;
}

bool PlayerInput::isTriggerThrow()
{
    return mIsTriggerThrow;
}

bool PlayerInput::isHoldStatue()
{
    return mIsHoldStatue;
}

bool PlayerInput::isTriggerPaddle()
{
    return mIsTriggerPaddle;
}

bool PlayerInput::isTriggerTailAttack()
{
    return mIsTriggerTailAttack;
}

sead::Vector3f& PlayerInput::getRawMoveInput()
{
    return mRawMoveInput;
}

bool PlayerInput::isTriggerLR()
{
    return mIsTriggerLR;
}

bool PlayerInput::isHoldPaddle()
{
    return mIsHoldPaddle;
}

bool PlayerInput::isHoldLR()
{
    return mIsHoldLR;
}

f32 PlayerInput::getStickX()
{
    return mStick.x;
}

f32 PlayerInput::getStickY()
{
    return mStick.y;
}

bool PlayerInput::isMove()
{
    return mIsMove;
}
