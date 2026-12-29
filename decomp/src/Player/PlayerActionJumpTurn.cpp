#include "Player/PlayerActionJumpTurn.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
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

void PlayerActionJumpTurn::updateHorizontalVelocity(sead::Vector3f* velocity)
{
    s32 b64[18];
    f32 frontAccel;
    PlayerInput* input = mParts->mInput;
    sead::Vector3f* vector3f = (sead::Vector3f*)input->isMove();
    if (vector3f) {
        PlayerInput* input2 = mParts->mInput;
        sead::Vector3f* moveInput = &input2->getMoveInput();
        s32 x5 = bits(moveInput->x);
        s32 y = bits(moveInput->y);
        field<s32>(b64, 0x34) = bits(moveInput->z);
        field<s32>(b64, 0x2C) = x5;
        field<s32>(b64, 0x30) = y;
        al::verticalizeVec((sead::Vector3f*)((s32)b64 + 0x2C), mParts->mProperty->mUpVec, *(sead::Vector3f*)((s32)b64 + 0x2C));
        vector3f = (sead::Vector3f*)al::normalizeOrZero((sead::Vector3f*)((s32)b64 + 0x2C));
        if (!vector3f) {
            PlayerProperty* property = mParts->mProperty;
            f32 frontInput = property->mFrontVec.x * field<f32>(b64, 0x2C) + property->mFrontVec.y * field<f32>(b64, 0x30) + property->mFrontVec.z * field<f32>(b64, 0x34);
            if (!(frontInput < 0.0f)) {
                PlayerConst* playerConst = rp::getPlayerConst();
                frontAccel = playerConst->getJumpTurnFrontAccel() * frontInput;
            } else {
                PlayerConst* playerConst2 = rp::getPlayerConst();
                frontAccel = playerConst2->getJumpTurnBackAccel() * frontInput;
            }
            PlayerProperty* property2 = mParts->mProperty;
            f32 frontSpeed = property2->mFrontVec.x * velocity->x + property2->mFrontVec.y * velocity->y + property2->mFrontVec.z * velocity->z;
            ((sead::Vector3f*)((s32)b64 + 0x38))->setMul(property2->mFrontVec, frontSpeed);
            copy<3>((void*)((s32)b64 + 0x14), (void*)((s32)b64 + 0x38));
            velocity->setSub(*velocity, *(sead::Vector3f*)((s32)b64 + 0x14));
            f32 newFrontSpeed = frontSpeed + frontAccel;
            if (newFrontSpeed < 0.0f) {
                newFrontSpeed = 0.0f;
            } else {
                PlayerConst* playerConst3 = rp::getPlayerConst();
                if (newFrontSpeed > playerConst3->getJumpTurnFrontSpeed()) {
                    PlayerConst* playerConst4 = rp::getPlayerConst();
                    newFrontSpeed = playerConst4->getJumpTurnFrontSpeed();
                }
            }
            PlayerProperty* property3 = mParts->mProperty;
            crossProduct((sead::Vector3f*)b64, &property3->mUpVec, &property3->mFrontVec);
            al::normalize((sead::Vector3f*)b64);
            PlayerConst* playerConst5 = rp::getPlayerConst();
            f32 sideInput = field<f32>(b64, 0x0) * field<f32>(b64, 0x2C) + field<f32>(b64, 0x4) * field<f32>(b64, 0x30) + field<f32>(b64, 0x8) * field<f32>(b64, 0x34);
            ((sead::Vector3f*)((s32)b64 + 0x38))->setMul(*(sead::Vector3f*)b64, sideInput * playerConst5->getJumpTurnSideAccel());
            copy<3>((void*)((s32)b64 + 0x14), (void*)((s32)b64 + 0x38));
            velocity->setAdd(*velocity, *(sead::Vector3f*)((s32)b64 + 0x14));
            ((sead::Vector3f*)((s32)b64 + 32))->setMul(mParts->mProperty->mFrontVec, newFrontSpeed);
            copy<3>((void*)((s32)b64 + 0x14), (void*)((s32)b64 + 32));
            vector3f = velocity;
            vector3f->setAdd(*velocity, *(sead::Vector3f*)((s32)b64 + 0x14));
        }
    }
}

void PlayerActionJumpTurn::updateVerticalVelocity(sead::Vector3f* velocity)
{
    sead::Vector3f newVelocity;
    sead::Vector3f gravityVelocity;
    sead::Vector3f vector;
    PlayerConst* playerConst = rp::getPlayerConst();
    sead::Vector3f* oppositeGravity = &mParts->mProperty->mOppositeGravity;
    vector.setMul(*oppositeGravity, playerConst->getJumpTurnGravityAccel());
    gravityVelocity = vector;
    newVelocity.setSub(*velocity, gravityVelocity);
    f32 x8 = newVelocity.x;
    f32 y = newVelocity.y;
    f32 z = newVelocity.z;
    velocity->x = x8;
    velocity->y = y;
    velocity->z = z;
    f32 upSpeed = x8 * oppositeGravity->x + y * oppositeGravity->y + z * oppositeGravity->z;
    if (upSpeed < -playerConst->getFallSpeedMax()) {
        f32 fallSpeedMax_ = playerConst->getFallSpeedMax();
        f32 x10 = velocity->x;
        f32 y2 = velocity->y;
        f32 z2 = velocity->z;
        f32 speed = __builtin_sqrtf(x10 * x10 + y2 * y2 + z2 * z2);
        if (speed > 0.0f) {
            f32 scale = fallSpeedMax_ / speed;
            velocity->x = x10 * scale;
            velocity->y = y2 * scale;
            velocity->z = z2 * scale;
        }
    }
}

void PlayerActionJumpTurn::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveInAir();
}

void PlayerActionJumpTurn::setup()
{
    sead::Vector3f frontVelocity;
    sead::Vector3f verticalVelocity;
    sead::Vector3f newVelocity;
    sead::Vector3f jumpVelocity;
    sead::Vector3f vector2;
    s32 animName[2];
    sead::Vector3f vector;
    rp::getPlayerConst();
    PlayerProperty* property = mParts->mProperty;
    property->mFrontVec.x = -property->mFrontVec.x;
    property->mFrontVec.y = -property->mFrontVec.y;
    property->mFrontVec.z = -property->mFrontVec.z;
    PlayerProperty* property2 = mParts->mProperty;
    PlayerConst* playerConst2 = rp::getPlayerConst();
    vector2.setMul(property2->mOppositeGravity, playerConst2->getJumpTurnUpSpeed());
    jumpVelocity = vector2;
    property2->mVelocity.setAdd(property2->mVelocity, jumpVelocity);
    PlayerProperty* property3 = mParts->mProperty;
    f32 x8 = al::parallelizeVec(&verticalVelocity, property3->mOppositeGravity, property3->mVelocity);
    PlayerProperty* property4 = mParts->mProperty;
    PlayerConst* playerConst3 = rp::getPlayerConst();
    vector.setMul(property4->mFrontVec, playerConst3->getJumpTurnFrontSpeed());
    frontVelocity = vector;
    newVelocity.setAdd(verticalVelocity, frontVelocity);
    property4->mVelocity = newVelocity;
    PlayerCollision* collision = mParts->mCollision;
    collision->takeOverGroundVelocity();
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)animName)) sead::SafeString("JumpTurn");
    animator->startAnim((*(sead::SafeString*)animName));
    PlayerAttack* attack = mParts->mAttack;
    attack->validate();
    PlayerAttack* attack2 = mParts->mAttack;
    attack2->setThrowNextAnim("Fall");
    PlayerAttack* attack3 = mParts->mAttack;
    attack3->setTailAttackNextAnim("Fall");
}

void PlayerActionJumpTurn::move()
{
    sead::Vector3f verticalVelocity;
    sead::Vector3f horizontalVelocity;
    sead::Vector3f newVelocity;
    rp::getPlayerConst();
    PlayerProperty* property = mParts->mProperty;
    al::parallelizeVec(&verticalVelocity, property->mOppositeGravity, property->mVelocity);
    al::verticalizeVec(&horizontalVelocity, property->mOppositeGravity, mParts->mProperty->mVelocity);
    updateVerticalVelocity(&verticalVelocity);
    updateHorizontalVelocity(&horizontalVelocity);
    PlayerProperty* property2 = mParts->mProperty;
    newVelocity.setAdd(verticalVelocity, horizontalVelocity);
    property2->mVelocity = newVelocity;
    PlayerActionParts* parts = mParts;
    if (parts->mProperty->mVelocity.y < 0.0f) {
        PlayerCollision* collision = parts->mCollision;
        if (collision->isOnGround()) {
            PlayerInput* input = mParts->mInput;
            if (al::isNearZero(input->getMoveInput(), 0.001f)) {
                PlayerProperty* property3 = mParts->mProperty;
                al::parallelizeVec(&property3->mVelocity, property3->mUpVec, property3->mVelocity);
            }
        }
    }
    IUsePlayerAnimator* animator = mParts->mAnimator;
    if (animator->isAnimEnd()) {
        PlayerAttack* attack = mParts->mAttack;
        attack->setThrowNextAnim(NULL);
        PlayerAttack* attack2 = mParts->mAttack;
        attack2->setTailAttackNextAnim(NULL);
    }
}

void PlayerActionJumpTurn::end()
{
    PlayerAttack* attack = mParts->mAttack;
    attack->invalidate();
    PlayerAttack* attack2 = mParts->mAttack;
    attack2->setThrowNextAnim(NULL);
    PlayerAttack* attack3 = mParts->mAttack;
    attack3->setTailAttackNextAnim(NULL);
}

PlayerActionJumpTurn::PlayerActionJumpTurn(PlayerActionParts* parts)
{
    mParts = parts;
}
