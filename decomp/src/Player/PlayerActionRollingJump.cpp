#include "Player/PlayerActionRollingJump.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Math/Vector.hpp"
#include "Player/IUsePlayerTailAttack.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionSizeChanger.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerRollingJumpParam.hpp"
#include "Player/PlayerSensorTrigger.hpp"
#include "Player/PlayerSwimVelocity.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionRollingJump::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveInAir();
}

void PlayerActionRollingJump::setup()
{
    s32 b58[16];
    s32 v6;
    PlayerProperty* property = mParts->mProperty;
    f32 x = al::verticalizeVec((sead::Vector3f*)((s32)b58 + 0x28), property->mOppositeGravity, property->mVelocity);
    sead::Vector3f* vector3f = &mParts->mProperty->mFrontVec;
    PlayerRollingJumpParam* param = mParam;
    ((sead::Vector3f*)((s32)b58 + 0x34))->setMul(*vector3f, param->getFrontSpeed(x));
    copy<3>((void*)((s32)b58 + 0x28), (void*)((s32)b58 + 0x34));
    f32 x8 = al::parallelizeVec((sead::Vector3f*)((s32)b58 + 16), property->mOppositeGravity, mParts->mProperty->mVelocity);
    PlayerRollingJumpParam* param2 = mParam;
    f32 upSpeed3 = param2->getUpSpeed();
    sead::Vector3f* vector3f2 = &mParts->mProperty->mVelocity;
    f32 x12 = field<f32>(b58, 0x10) * property->mOppositeGravity.x + field<f32>(b58, 0x14) * property->mOppositeGravity.y + field<f32>(b58, 0x18) * property->mOppositeGravity.z;
    if (x12 < 0.0f) upSpeed3 += x12;
    ((sead::Vector3f*)b58)->setMul(property->mOppositeGravity, upSpeed3);
    copy<3>((void*)((s32)b58 + 0x1C), b58);
    ((sead::Vector3f*)b58)->setAdd(*(sead::Vector3f*)((s32)b58 + 0x1C), *(sead::Vector3f*)((s32)b58 + 0x28));
    copy<3>(vector3f2, b58);
    bool v = mFigureStatus->isRaccoonDog();
    PlayerActionParts* parts = mParts;
    if (!v) {
        IUsePlayerAnimator* animator = parts->mAnimator;
        PlayerRollingJumpParam* param3 = mParam;
        new ((void*)((s32)b58 + 8)) sead::SafeString(param3->getActionName());
        animator->startAnim(*(sead::SafeString*)((s32)b58 + 8));
        mIsTailAttack = false;
    } else {
        IUsePlayerAnimator* animator2 = parts->mAnimator;
        new ((void*)((s32)b58 + 8)) sead::SafeString("TailAttackSquatAir");
        if (!animator2->isAnim(*(sead::SafeString*)((s32)b58 + 8))) {
            v6 = 1;
        } else {
            v6 = 0;
        }
        if (v6 != 0) {
            IUsePlayerAnimator* animator3 = mParts->mAnimator;
            new ((void*)((s32)b58 + 0x38)) sead::SafeString("TailAttackSquatAir");
            animator3->startAnim(*(sead::SafeString*)((s32)b58 + 0x38));
        }
        IUsePlayerTailAttack* tailAttack = mTailAttack;
        tailAttack->validateTailAttackSensor();
        mIsTailAttack = true;
    }
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->startSquat();
}

void PlayerActionRollingJump::move()
{
    s32 b5c[15];
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerProperty* property = mParts->mProperty;
    f32 x = al::verticalizeVec((sead::Vector3f*)((s32)b5c + 0x24), property->mOppositeGravity, property->mVelocity);
    PlayerConst* playerConst2 = rp::getPlayerConst();
    f32 x5 = playerConst2->getRollingJumpBrakeRate();
    f32 x6 = playerConst2->getRollingJumpAccel();
    f32 rollingJumpSpeedMax3 = playerConst2->getRollingJumpSpeedMax();
    PlayerActionParts* parts = mParts;
    rp::updatePlayerVelocityByInput((sead::Vector3f*)((s32)b5c + 0x24), parts->mProperty, parts->mInput, rollingJumpSpeedMax3, x6, x5);
    bool v3 = mTrigger->isOn(cPlayerSensorTrigger_Trample);
    PlayerActionParts* parts2 = mParts;
    if (!v3) {
        f32 x11 = al::parallelizeVec((sead::Vector3f*)((s32)b5c + 0x18), property->mOppositeGravity, parts2->mProperty->mVelocity);
        PlayerRollingJumpParam* param = mParam;
        ((sead::Vector3f*)((s32)b5c + 0x30))->setMul(property->mOppositeGravity, param->getGravityAccel(x11));
        copy<3>((void*)((s32)b5c + 8), (void*)((s32)b5c + 0x30));
        ((sead::Vector3f*)((s32)b5c + 0x30))->setSub(*(sead::Vector3f*)((s32)b5c + 0x18), *(sead::Vector3f*)((s32)b5c + 8));
        f32 x22 = field<f32>(b5c, 0x30);
        f32 x23 = field<f32>(b5c, 0x34);
        f32 x24 = field<f32>(b5c, 0x38);
        field<f32>(b5c, 0x18) = x22;
        field<f32>(b5c, 0x1C) = x23;
        field<f32>(b5c, 0x20) = x24;
        f32 x25 = x22 * property->mOppositeGravity.x + x23 * property->mOppositeGravity.y + x24 * property->mOppositeGravity.z;
        if (x25 < -playerConst->getFallSpeedMax()) {
            f32 fallSpeedMax8 = playerConst->getFallSpeedMax();
            f32 x26 = field<f32>(b5c, 0x18);
            f32 x27 = field<f32>(b5c, 0x1C);
            f32 x28 = field<f32>(b5c, 0x20);
            f32 x29 = __builtin_sqrtf(x26 * x26 + x27 * x27 + x28 * x28);
            if (x29 > 0.0f) {
                f32 x30 = fallSpeedMax8 / x29;
                field<f32>(b5c, 0x18) = x26 * x30;
                field<f32>(b5c, 0x1C) = x27 * x30;
                field<f32>(b5c, 0x20) = x28 * x30;
            }
        }
    } else {
        IUsePlayerAnimator* animator = parts2->mAnimator;
        new ((void*)((s32)b5c + 0xC)) sead::SafeString("TrampleRollingAir");
        animator->startAnim(*(sead::SafeString*)((s32)b5c + 0xC));
        PlayerRollingJumpParam* param2 = mParam;
        ((sead::Vector3f*)b5c)->setMul(property->mOppositeGravity, param2->getUpSpeed());
        copy<3>((void*)((s32)b5c + 0x18), b5c);
    }
    sead::Vector3f* vector3f = &mParts->mProperty->mVelocity;
    ((sead::Vector3f*)b5c)->setAdd(*(sead::Vector3f*)((s32)b5c + 0x18), *(sead::Vector3f*)((s32)b5c + 0x24));
    copy<3>(vector3f, b5c);
    if (mIsTailAttack && !mFigureStatus->isRaccoonDog()) {
        IUsePlayerTailAttack* tailAttack = mTailAttack;
        tailAttack->invalidateTailAttackSensor();
    }
}

void PlayerActionRollingJump::end()
{
    if (mIsTailAttack) {
        IUsePlayerTailAttack* tailAttack = mTailAttack;
        tailAttack->invalidateTailAttackSensor();
    }
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->endSquat();
}

PlayerActionRollingJump::PlayerActionRollingJump(PlayerActionParts* parts, PlayerCollisionSizeChanger* collisionSizeChanger, PlayerTrigger* trigger, PlayerRollingJumpParam* param, PlayerFigureStatus* figureStatus, IUsePlayerTailAttack* tailAttack)
{
    mIsTailAttack = false;
    mParts = parts;
    mCollisionSizeChanger = collisionSizeChanger;
    mParam = param;
    mTrigger = trigger;
    mFigureStatus = figureStatus;
    mTailAttack = tailAttack;
}
