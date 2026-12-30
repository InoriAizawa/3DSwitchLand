#include "Player/PlayerActionSwimSquat.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSquat.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionSizeChanger.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSwimSquatState.hpp"
#include "Player/PlayerSwimSquatStateType.hpp"
#include "Player/PlayerWaterFlow.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern f32 cSwimSquatAnimRates[3];
extern const char* sSwimSquatAnimNames[3];

void rp::calcPlayerSwimSquatVelocity(PlayerProperty* property, PlayerInput* input, f32 speed, f32 frontRate, f32 brakeRate)
{
    sead::Vector3f sideDir7;
    sead::Vector3f sideDir6;
    sead::Vector3f sideDir5;
    sead::Vector3f sideDir4;
    sead::Vector3f newVelocity;
    sead::Vector3f sideDir3;
    sead::Vector3f newFront;
    sead::Vector3f addVelocity;
    sead::Vector3f sideDir2;
    sead::Vector3f velocityDiff;
    sead::Vector3f inputDir;
    sead::Vector3f frontPart;
    sead::Vector3f sideDir;
    sead::Vector3f inputPart;
    sead::Vector3f targetVelocity;
    sead::Vector3f velocityH;
    sead::Vector3f velocityV;
    f32 x;
    f32 z;
    al::verticalizeVec(&velocityH, property->mOppositeGravity, property->mVelocity);
    al::parallelizeVec(&velocityV, property->mOppositeGravity, property->mVelocity);
    if (!input->isMove()) {
        velocityH.setMul(velocityH, brakeRate);
    } else {
        sead::Vector3f* moveInput = &input->getMoveInput();
        f32 x15 = moveInput->x;
        f32 y = moveInput->y;
        inputDir.z = moveInput->z;
        inputDir.x = x15;
        inputDir.y = y;
        al::normalize(&inputDir);
        if (property->mFrontVec.x * inputDir.x + property->mFrontVec.y * inputDir.y + property->mFrontVec.z * inputDir.z < 0.0f) {
            crossProduct(&sideDir, &property->mUpVec, &property->mFrontVec);
            al::normalize(&sideDir);
            z = sideDir.z;
            f32 x28 = sideDir.x;
            f32 y2 = sideDir.y;
            if (x28 * inputDir.x + y2 * inputDir.y + z * inputDir.z >= 0.0f) {
                inputDir.z = z;
                inputDir.x = x28;
                inputDir.y = y2;
            } else {
                inputDir.z = -z;
                inputDir.x = -x28;
                inputDir.y = -y2;
            }
        }
        sideDir2.setMul(inputDir, 1.0f - frontRate);
        inputPart = sideDir2;
        sideDir3.setMul(property->mFrontVec, frontRate);
        frontPart = sideDir3;
        sideDir4.setAdd(inputPart, frontPart);
        newFront = sideDir4;
        al::normalize(&newFront);
        property->setFrontVec(newFront);
        sideDir5.setMul(newFront, speed);
        targetVelocity = sideDir5;
        sideDir6.setSub(targetVelocity, velocityH);
        velocityDiff = sideDir6;
        sideDir7.setMul(velocityDiff, 0.5f);
        addVelocity = sideDir7;
        velocityH.setAdd(velocityH, addVelocity);
    }
    newVelocity.setAdd(velocityH, velocityV);
    property->mVelocity = newVelocity;
}

void PlayerActionSwimSquat::updateGravity()
{
    sead::Vector3f overVelocity;
    sead::Vector3f gravityVelocity;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerProperty* property = mParts->mProperty;
    vector2.setMul(property->mGravity, playerConst->getSwimGravityAccel());
    gravityVelocity = vector2;
    property->mVelocity.setAdd(property->mVelocity, gravityVelocity);
    PlayerProperty* property2 = mParts->mProperty;
    f32 fallSpeed = property2->mVelocity.x * property2->mGravity.x + property2->mVelocity.y * property2->mGravity.y + property2->mVelocity.z * property2->mGravity.z;
    if (playerConst->getSwimFallSpeedMax() < fallSpeed) {
        PlayerProperty* property3 = mParts->mProperty;
        vector.setMul(property3->mGravity, fallSpeed - playerConst->getSwimFallSpeedMax());
        overVelocity = vector;
        property3->mVelocity.setSub(property3->mVelocity, overVelocity);
    }
}

void PlayerActionSwimSquat::updateState()
{
    s32 nextType;
    PlayerSwimSquatState* state = mState;
    PlayerSwimSquatStateType type = state->mType;
    if (type == cPlayerSwimSquatStateType_Start) {
        s32 startFrame = mStartFrame;
        if (startFrame == 0) return;
        mStartFrame = startFrame - 1;
        if (startFrame != 1) return;
        nextType = 1;
        if (state->mType == cPlayerSwimSquatStateType_Wait) return;
    } else if (type == cPlayerSwimSquatStateType_Wait) {
        PlayerInput* input = mParts->mInput;
        if (!input->isMove()) return;
        PlayerCollision* collision = mParts->mCollision;
        if (!collision->isOnGround()) return;
        state = mState;
        nextType = 2;
        if (state->mType == cPlayerSwimSquatStateType_Walk) return;
    } else {
        if (type != cPlayerSwimSquatStateType_Walk) return;
        PlayerInput* input2 = mParts->mInput;
        if (input2->isMove()) {
            PlayerCollision* collision2 = mParts->mCollision;
            if (collision2->isOnGround()) return;
        }
        state = mState;
        nextType = 1;
        if (state->mType == cPlayerSwimSquatStateType_Wait) return;
    }
    state->mType = (PlayerSwimSquatStateType)nextType;
    state->mIsChanged = true;
}

// The water carries the player along; walking against it for half a second makes them hold their ground.
void PlayerActionSwimSquat::updateWaterFlow()
{
    s32 b48[12];
    s32 nextFrame;
    PlayerWaterFlow* waterFlow = mWaterFlow;
    sead::Vector3f* flow = &waterFlow->getWaterFlow();
    f32 x = flow->x;
    f32 y = flow->y;
    f32 z = flow->z;
    field<f32>(b48, 0x0) = x;
    field<f32>(b48, 0x4) = y;
    field<f32>(b48, 0x8) = z;
    al::normalizeOrZero((sead::Vector3f*)b48);
    PlayerInput* input = mParts->mInput;
    sead::Vector3f* moveInput = &input->getMoveInput();
    s32 x6 = bits(moveInput->x);
    s32 y2 = bits(moveInput->y);
    s32 z2 = bits(moveInput->z);
    field<s32>(b48, 0x14) = z2;
    field<s32>(b48, 0xC) = x6;
    field<s32>(b48, 0x10) = y2;
    f32 inputAlongFlow = flt(x6) * field<f32>(b48, 0x0) + flt(y2) * field<f32>(b48, 0x4) + flt(z2) * field<f32>(b48, 0x8);
    if (al::normalizeOrZero((sead::Vector3f*)((s32)b48 + 0xC)) || !(inputAlongFlow < 0.0f)) {
        u32 resistFlowFrame = mResistFlowFrame;
        if ((s32)resistFlowFrame == 0) goto L2F;
        nextFrame = (s32)resistFlowFrame - 1;
    } else {
        u32 resistFlowFrame2 = mResistFlowFrame;
        if (resistFlowFrame2 >= 0xF) goto L2F;
        nextFrame = (s32)resistFlowFrame2 + 1;
    }
    mResistFlowFrame = nextFrame;
L2F:;
    f32 flowSpeed = __builtin_sqrtf(x * x + y * y + z * z);
    f32 resistFrame = (f32)(u32)mResistFlowFrame;
    PlayerProperty* property = (PlayerProperty*)bits(flowSpeed);
    if ((s32)property > 0x3F000000) flowSpeed = 0.5f;
    f32 resistRate = resistFrame * 0.06666667f;
    if (resistRate < 0.0f) {
        resistRate = 0.0f;
    } else if (resistRate > 1.0f) {
        resistRate = 1.0f;
    }
    f32 pushSpeed = flowSpeed * (1.0f - resistRate);
    if (pushSpeed > 0.0f) {
        property = mParts->mProperty;
        if (property->mVelocity.x * field<f32>(b48, 0x0) + property->mVelocity.y * field<f32>(b48, 0x4) + property->mVelocity.z * field<f32>(b48, 0x8) < pushSpeed) {
            ((sead::Vector3f*)((s32)b48 + 0x24))->setMul(*(sead::Vector3f*)b48, pushSpeed);
            copy<3>((void*)((s32)b48 + 0x18), (void*)((s32)b48 + 0x24));
            sead::Vector3f* velocity = &property->mVelocity;
            property = (PlayerProperty*)velocity;
            property->mPosition.setAdd(*velocity, *(sead::Vector3f*)((s32)b48 + 0x18));
        }
    }
}

void PlayerActionSwimSquat::moveCollision()
{
    PlayerActionParts* parts = mParts;
    rp::movePlayerCollision(parts->mCollision, parts->mProperty);
}

void PlayerActionSwimSquat::setup()
{
    s32 animName[3];
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->startSquat();
    PlayerSwimSquatState* state = mState;
    state->mType = cPlayerSwimSquatStateType_Start;
    state->mIsChanged = false;
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)animName)) sead::SafeString("SwimSquat");
    animator->startAnim((*(sead::SafeString*)animName));
    mResistFlowFrame = 0;
    mStartFrame = 0xF;
}

void PlayerActionSwimSquat::move()
{
    s32 string[2];
    sead::Vector3f vector;
    sead::Vector3f velocityH;
    sead::Vector3f velocityV;
    PlayerActionParts* parts = mParts;
    PlayerProperty* property = parts->mProperty;
    if (mState->mType == cPlayerSwimSquatStateType_Walk) {
        rp::calcPlayerSwimSquatVelocity(property, parts->mInput, 4.0f, 0.9f, 0.95f);
    } else {
        al::verticalizeVec(&velocityH, property->mOppositeGravity, property->mVelocity);
        PlayerProperty* property2 = mParts->mProperty;
        al::parallelizeVec(&velocityV, property2->mOppositeGravity, property2->mVelocity);
        velocityH.setMul(velocityH, 0.95f);
        sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
        vector.setAdd(velocityH, velocityV);
        *velocity = vector;
    }
    updateWaterFlow();
    updateGravity();
    updateState();
    PlayerSwimSquatState* state = mState;
    if (state->mIsChanged) {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new (((sead::SafeString*)string)) sead::SafeString(sSwimSquatAnimNames[state->mType]);
        animator->startAnim((*(sead::SafeString*)string));
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        animator2->setAnimRate(cSwimSquatAnimRates[mState->mType]);
    }
    mState->mIsChanged = false;
}

PlayerActionSwimSquat::PlayerActionSwimSquat(PlayerActionParts* parts, PlayerCollisionSizeChanger* collisionSizeChanger, PlayerWaterFlow* waterFlow, PlayerCountdown* countdown)
{
    mParts = parts;
    mCollisionSizeChanger = collisionSizeChanger;
    mWaterFlow = waterFlow;
    void* state = operator new(8);
    if (state) {
        field<u8>(state, 0x4) = 0;
        field<s32>(state, 0x0) = 0;
    } else {
        state = NULL;
    }
    mState = (PlayerSwimSquatState*)state;
    mStartFrame = 0;
    mCountdown = countdown;
}

void PlayerActionSwimSquat::end()
{
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->endSquat();
    mCountdown->start();
}
