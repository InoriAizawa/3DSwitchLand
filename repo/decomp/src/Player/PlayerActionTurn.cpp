#include "Player/PlayerActionTurn.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerGroundSpeedAverage.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionTurn::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveOnGround();
}

void PlayerActionTurn::setup()
{
    s32 string[3];
    f32 y;
    mFrame = 0;
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string)) sead::SafeString("TurnPoint");
    animator->startAnim((*(sead::SafeString*)string));
    PlayerAttack* attack = mParts->mAttack;
    attack->validate();
    PlayerProperty* property = mParts->mProperty;
    property->mVelocity.x = 0.0f;
    property->mVelocity.y = 0.0f;
    property->mVelocity.z = 0.0f;
    PlayerInput* input = mParts->mInput;
    sead::Vector3f* moveInput = &input->getMoveInput();
    f32 x9 = moveInput->x;
    y = moveInput->y;
    mTargetFront.z = moveInput->z;
    mTargetFront.x = x9;
    mTargetFront.y = y;
    al::verticalizeVec(&mTargetFront, mParts->mProperty->mOppositeGravity, mTargetFront);
    al::normalizeOrZero(&mTargetFront);
}

void PlayerActionTurn::move()
{
    s32 b68[19];
    f32 z;
    mFrame++;
    PlayerConst* playerConst = rp::getPlayerConst();
    s32 turnFrame = playerConst->getTurnFrame();
    f32 rate = (f32)(u32)mFrame / (f32)(u32)turnFrame;
    PlayerActionParts* parts = mParts;
    if (rate > 1.0f) rate = 1.0f;
    PlayerProperty* property = parts->mProperty;
    copy<3>(b68, &property->mFrontVec);
    al::verticalizeVec((sead::Vector3f*)b68, property->mOppositeGravity, *(sead::Vector3f*)b68);
    sead::Vector3f* vector3f = (sead::Vector3f*)al::normalizeOrZero((sead::Vector3f*)b68);
    if (!vector3f) {
        PlayerInput* input = mParts->mInput;
        sead::Vector3f* moveInput = &input->getMoveInput();
        s32 x10 = bits(moveInput->x);
        s32 y = bits(moveInput->y);
        field<s32>(b68, 0x1C) = bits(moveInput->z);
        field<s32>(b68, 0x14) = x10;
        field<s32>(b68, 0x18) = y;
        al::verticalizeVec((sead::Vector3f*)((s32)b68 + 0x14), property->mOppositeGravity, *(sead::Vector3f*)((s32)b68 + 0x14));
        vector3f = (sead::Vector3f*)al::normalizeOrZero((sead::Vector3f*)((s32)b68 + 0x14));
        if (!vector3f) {
            copy<3>(&mTargetFront, (void*)((s32)b68 + 0x14));
        } else {
            f32 x19 = mTargetFront.x;
            f32 y2 = mTargetFront.y;
            z = mTargetFront.z;
            if (x19 * x19 + y2 * y2 + z * z == 0.0f) return;
            field<s32>(b68, 0x14) = bits(mTargetFront.x);
            field<f32>(b68, 0x18) = y2;
            field<f32>(b68, 0x1C) = z;
        }
        f32 dot = field<f32>(b68, 0x0) * field<f32>(b68, 0x14) + field<f32>(b68, 0x4) * field<f32>(b68, 0x18) + field<f32>(b68, 0x8) * field<f32>(b68, 0x1C);
        crossProduct((sead::Vector3f*)((s32)b68 + 0x2C), (sead::Vector3f*)b68, (sead::Vector3f*)((s32)b68 + 0x14));
        f32 x25 = field<f32>(b68, 0x2C);
        f32 x26 = field<f32>(b68, 0x30);
        f32 x27 = field<f32>(b68, 0x34);
        f32 angle = atan2F(__builtin_sqrtf(x25 * x25 + x26 * x26 + x27 * x27), dot);
        crossProduct((sead::Vector3f*)((s32)b68 + 32), (sead::Vector3f*)b68, (sead::Vector3f*)((s32)b68 + 0x14));
        makeQuat((sead::Quatf*)((s32)b68 + 0x38), &property->mOppositeGravity, field<f32>(b68, 0x20) * property->mOppositeGravity.x + field<f32>(b68, 0x24) * property->mOppositeGravity.y + field<f32>(b68, 0x28) * property->mOppositeGravity.z >= 0.0f ? angle * rate : -(angle * rate));
        f32 z2 = property->mFrontVec.z;
        f32 x40 = field<f32>(b68, 0x3C);
        f32 x41 = property->mFrontVec.x;
        f32 x42 = field<f32>(b68, 0x38);
        f32 y3 = property->mFrontVec.y;
        f32 x43 = field<f32>(b68, 0x40);
        f32 x44 = field<f32>(b68, 0x44);
        f32 x45 = x40 * z2 - x43 * y3 + x44 * x41;
        f32 x46 = -(x42 * x41) - x40 * y3 - x43 * z2;
        f32 x47 = x42 * y3 - x40 * x41 + x44 * z2;
        f32 x48 = x43 * x41 - x42 * z2 + x44 * y3;
        property->mFrontVec.x = x45 * x44 - x48 * x43 + x47 * x40 - x46 * x42;
        f32 x49 = field<f32>(b68, 0x38);
        property->mFrontVec.y = x48 * field<f32>(b68, 0x44) + x45 * field<f32>(b68, 0x40) - x47 * x49 - x46 * field<f32>(b68, 0x3C);
        vector3f = &property->mFrontVec;
        property->mFrontVec.z = x48 * x49 - x45 * field<f32>(b68, 0x3C) + x47 * field<f32>(b68, 0x44) - x46 * field<f32>(b68, 0x40);
        al::normalize(vector3f);
    }
}

void PlayerActionTurn::end()
{
    PlayerAttack* attack = mParts->mAttack;
    attack->invalidate();
    PlayerGroundSpeedAverage* groundSpeedAverage = mGroundSpeedAverage;
    groundSpeedAverage->reset();
}

PlayerActionTurn::PlayerActionTurn(PlayerActionParts* parts, PlayerGroundSpeedAverage* groundSpeedAverage)
{
    mParts = parts;
    mGroundSpeedAverage = groundSpeedAverage;
    mFrame = 0;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mTargetFront.z = sead::Vector3f::zero.z;
    mTargetFront.x = x;
    mTargetFront.y = y;
}
