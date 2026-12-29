#include "MapObj/RopeTryJump.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/SceneCameraUp.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/RopeNrvJump.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/Rope.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerBoomerangCheck.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInput.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

bool Rope::tryJump()
{
    s32 b74[23];
    s32 y;
    if (!rp::isPuppetJumpTriggered(mPuppet)) {
        if (mCanJumpOffAtEnd) {
            sead::Vector3f* inputDir = &rp::getPuppetInputDir(mPuppet);
            al::verticalizeVec((sead::Vector3f*)((s32)b74 + 4), al::getSceneCameraUp(), *inputDir);
            al::normalizeOrZero((sead::Vector3f*)((s32)b74 + 4));
            al::verticalizeVec((sead::Vector3f*)((s32)b74 + 16), al::getSceneCameraUp(), mRopeDir);
            al::normalize((sead::Vector3f*)((s32)b74 + 16));
            f32 inputDot = field<f32>(b74, 0x4) * field<f32>(b74, 0x10) + field<f32>(b74, 0x8) * field<f32>(b74, 0x14) + field<f32>(b74, 0xC) * field<f32>(b74, 0x18);
            al::isNearZero(inputDot, 0.1f);
            if (!al::isNearZero(inputDot, 0.1f)) {
                f32 edgeCoord = al::calcRailCoordToEdge(this);
                f32 railLength = al::getRailTotalLength(this);
                if ((mStartMargin > railLength - edgeCoord && inputDot < 0.0f) || (mEndMargin > edgeCoord && inputDot > 0.0f)) {
                    if (!mIsFaceEnd) {
                        f32 x33 = -mRopeDir.y;
                        f32 x34 = -mRopeDir.z;
                        field<f32>(b74, 0x1C) = -mRopeDir.x;
                        field<f32>(b74, 0x20) = x33;
                        field<f32>(b74, 0x24) = x34;
                    } else {
                        copy<3>((void*)((s32)b74 + 0x1C), &mRopeDir);
                    }
                    sead::Vector3f* gravity = &al::getGravity(this);
                    f32 x39 = -gravity->x;
                    f32 x40 = -gravity->y;
                    field<f32>(b74, 0x48) = -gravity->z;
                    field<f32>(b74, 0x40) = x39;
                    field<f32>(b74, 0x44) = x40;
                    ((sead::Vector3f*)((s32)b74 + 0x4C))->setMul(*(sead::Vector3f*)((s32)b74 + 64), 0.4f);
                    copy<3>((void*)((s32)b74 + 0x34), (void*)((s32)b74 + 0x4C));
                    ((sead::Vector3f*)((s32)b74 + 0x4C))->setMul(*(sead::Vector3f*)((s32)b74 + 0x1C), 1.4f);
                    copy<3>((void*)((s32)b74 + 0x28), (void*)((s32)b74 + 0x4C));
                    endBind(*(sead::Vector3f*)((s32)b74 + 0x28), *(sead::Vector3f*)((s32)b74 + 0x34), true);
                    al::setNerve(this, &sRopeNrvJump);
                    return true;
                }
            }
        }
        return false;
    }
    sead::Vector3f* moveInput = &rp::getPuppetMoveInput(mPuppet);
    s32 x59 = bits(moveInput->x);
    y = bits(moveInput->y);
    field<s32>(b74, 0x20) = bits(moveInput->z);
    field<s32>(b74, 0x18) = x59;
    field<s32>(b74, 0x1C) = y;
    al::startHitReaction(this, "\203\127\203\203\203\223\203\166" /* ジャンプ */);
    al::parallelizeVec((sead::Vector3f*)((s32)b74 + 0x18), mRopeDir, *(sead::Vector3f*)((s32)b74 + 0x18));
    sead::Vector3f* jumpGravity = &al::getGravity(this);
    f32 x72 = -jumpGravity->z;
    f32 x73 = -jumpGravity->y;
    field<f32>(b74, 0x24) = -jumpGravity->x;
    field<f32>(b74, 0x28) = x73;
    field<f32>(b74, 0x2C) = x72;
    endBind(*(sead::Vector3f*)((s32)b74 + 0x18), *(sead::Vector3f*)((s32)b74 + 0x24), false);
    al::setNerve(this, &sRopeNrvJump);
    sead::Vector3f* swayGravity = &al::getGravity(this);
    f32 x86 = -swayGravity->z;
    f32 x87 = -swayGravity->y;
    field<f32>(b74, 0x0) = -swayGravity->x;
    field<f32>(b74, 0x4) = x87;
    field<f32>(b74, 0x8) = x86;
    ((sead::Vector3f*)((s32)b74 + 0xC))->setMul(*(sead::Vector3f*)b74, 10.0f);
    copy<3>(&mSwayVelocity, (void*)((s32)b74 + 0xC));
    mSwayFrame = 6;
    return true;
}
