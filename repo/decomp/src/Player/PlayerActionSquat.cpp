#include "Player/PlayerActionSquat.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionSizeChanger.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerEffect.hpp"
#include "Player/PlayerGravityAdd.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSound.hpp"
#include "Player/PlayerStandUpChecker.hpp"
#include "Player/PlayerWaterFlowBlend.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* data_003F0F4C;

void PlayerActionSquat::updateTurn()
{
    sead::Vector3f velocityH2;
    sead::Vector3f vector;
    sead::Quatf rotate;
    sead::Vector3f velocityH;
    sead::Vector3f velocityV;
    mTurnFrame = (s32)mTurnFrame + 1;
    PlayerProperty* property = mParts->mProperty;
    al::verticalizeVec(&velocityH, property->mOppositeGravity, property->mVelocity);
    PlayerProperty* property2 = mParts->mProperty;
    al::parallelizeVec(&velocityV, property2->mOppositeGravity, property2->mVelocity);
    velocityH2.x = 0.0f;
    velocityH2.y = 0.0f;
    velocityH2.z = 0.0f;
    sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
    vector.setAdd(velocityH2, velocityV);
    *velocity = vector;
    rp::addPlayerGravity(mParts->mProperty);
    f32 rate = (f32)(u32)(4 - mTurnFrame) * 0.25f;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    makeQuat(&rotate, &mParts->mProperty->mOppositeGravity, mTurnAngle * rate);
    f32 dirX = mTurnDir.x;
    f32 rotateW = rotate.w;
    f32 dirY = mTurnDir.y;
    f32 dirZ = mTurnDir.z;
    f32 rotateX = rotate.x;
    f32 rotateY = rotate.y;
    f32 rotateZ = rotate.z;
    sead::Vector3f* frontVec = &mParts->mProperty->mFrontVec;
    f32 tmpW = -(rotateX * dirX) - rotateY * dirY - rotateZ * dirZ;
    f32 tmpX = rotateY * dirZ - rotateZ * dirY + rotateW * dirX;
    f32 tmpY = rotateZ * dirX - rotateX * dirZ + rotateW * dirY;
    f32 tmpZ = rotateX * dirY - rotateY * dirX + rotateW * dirZ;
    frontVec->x = tmpX * rotateW - tmpY * rotateZ + tmpZ * rotateY - tmpW * rotateX;
    frontVec->y = tmpY * rotateW + tmpX * rotateZ - tmpZ * rotateX - tmpW * rotateY;
    frontVec->z = tmpY * rotateX - tmpX * rotateY + tmpZ * rotateW - tmpW * rotateZ;
    PlayerProperty* property3 = mParts->mProperty;
    f32 upX = property3->mOppositeGravity.x;
    f32 upY = property3->mOppositeGravity.y;
    property3->mUpVec.z = property3->mOppositeGravity.z;
    property3->mUpVec.x = upX;
    property3->mUpVec.y = upY;
}

void PlayerActionSquat::updateState()
{
    s32 string[3];
    PlayerInput* input3;
    PlayerCollision* collision3;
    s32 nextState;
    IUsePlayerAnimator* animator;
    PlayerInput* input4;
    PlayerInput* input5;
    PlayerSquatState* state2;
    s32 waitState;
    PlayerInput* input;
    PlayerInput* input2;
    PlayerSquatState* state = (PlayerSquatState*)mState->mState;
    switch ((s32)state) {
    case 0:
        updateMove();
        animator = mParts->mAnimator;
        new (((sead::SafeString*)string)) sead::SafeString("SquatStart");
        if (animator->isAnim((*(sead::SafeString*)string))) {
            IUsePlayerAnimator* animator2 = mParts->mAnimator;
            state = (PlayerSquatState*)animator2->isAnimEnd();
            if (!state) return;
        }
        input = mParts->mInput;
        if (input->isMove()) {
            PlayerCollision* collision = mParts->mCollision;
            if (collision->isOnGround()) {
                state = mState;
                nextState = 3;
                if (state->mState == 3) return;
                goto L36;
            }
        }
        break;
    case 1:
        updateMove();
        updateCharge();
        state = (PlayerSquatState*)tryStartTurn();
        if (state) return;
        input2 = mParts->mInput;
        if (input2->isMove()) {
            PlayerCollision* collision2 = mParts->mCollision;
            if (collision2->isOnGround()) {
                state = mState;
                nextState = 3;
                if (state->mState == 3) return;
                goto L36;
            }
        }
        state = (PlayerSquatState*)bits(mJumpCharge);
        if ((u32)(s32)state != (u32)0x3F800000) return;
        state = mState;
        nextState = 2;
        if (state->mState != 2) goto L36;
        return;
    case 2:
        updateMove();
        updateCharge();
        state = (PlayerSquatState*)tryStartTurn();
        if (state) return;
        input3 = mParts->mInput;
        state = (PlayerSquatState*)input3->isMove();
        if (!state) return;
        collision3 = mParts->mCollision;
        state = (PlayerSquatState*)collision3->isOnGround();
        if (!state) return;
        state = mState;
        nextState = 3;
        if (state->mState == 3) return;
        goto L36;
    case 3:
        updateMove();
        updateCharge();
        state = (PlayerSquatState*)tryStartTurn();
        if (state) return;
        break;
    case 4:
        updateTurn();
        updateCharge();
        if (mState->mState == 4) {
            state = (PlayerSquatState*)mTurnFrame;
            if ((u32)(s32)state < (u32)4) return;
        }
        input4 = mParts->mInput;
        if (input4->isMove()) {
            PlayerCollision* collision4 = mParts->mCollision;
            if (collision4->isOnGround()) {
                state = mState;
                nextState = 3;
                if (state->mState == 3) return;
                goto L36;
            }
        }
        break;
    default:
        return;
    }
    input5 = mParts->mInput;
    if (input5->isMove()) {
        PlayerCollision* collision5 = mParts->mCollision;
        if (collision5->isOnGround()) return;
    }
    state2 = mState;
    if (bits(mJumpCharge) == 0x3F800000) {
        waitState = 2;
        if (state2->mState == 2) goto LD5;
    } else {
        waitState = 1;
        if (state2->mState == 1) goto LD5;
    }
    state2->mState = waitState;
    state2->mIsChanged = true;
LD5:;
    return;
L36:;
    state->mState = nextState;
    state->mIsChanged = true;
}

void PlayerActionSquat::updateChargeEffect()
{
    s32 string2[2];
    s32 string[2];
    s32 jumpCharge = bits(mJumpCharge);
    if (!mIsCharged) {
        if (jumpCharge != 0x3F800000) return;
        mIsCharged = true;
        PlayerEffect* effect = mParts->mEffect;
        effect->emit("JumpBackStart");
    } else {
        if (jumpCharge >= 0x3F800000) goto L14;
        mIsCharged = false;
        PlayerEffect* effect2 = mParts->mEffect;
        effect2->tryDelete("JumpBackStart");
    }
    if (!mIsCharged) return;
L14:;
    PlayerSound* sound = mParts->mSound;
    new (((sead::SafeString*)string)) sead::SafeString("SePvLvSquatCharged");
    sound->holdSe((*(sead::SafeString*)string), 2);
    PlayerSound* sound2 = mParts->mSound;
    new (((sead::SafeString*)string2)) sead::SafeString("SePmLvJumpSquatCharge");
    sound2->holdSe((*(sead::SafeString*)string2), 2);
}

void PlayerActionSquat::setup()
{
    s32 string2[2];
    s32 string[2];
    PlayerSquatState* state;
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->startSquat();
    mJumpCharge = 0.0f;
    mIsCharged = false;
    mTurnFrame = 0;
    if (!rp::tryStartPlayerSquatAnim(mParts->mAnimator)) {
        PlayerInput* input = mParts->mInput;
        if (input->isMove()) {
            PlayerCollision* collision = mParts->mCollision;
            if (collision->isOnGround()) {
                IUsePlayerAnimator* animator2 = mParts->mAnimator;
                new (((sead::SafeString*)string2)) sead::SafeString("SquatWalk");
                animator2->startAnim((*(sead::SafeString*)string2));
                state = mState;
                state->mState = 3;
                goto L2E;
            }
        }
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new (((sead::SafeString*)string)) sead::SafeString("SquatWait");
        animator->startAnim((*(sead::SafeString*)string));
        PlayerSquatState* state2 = mState;
        state2->mState = 1;
        state2->mIsChanged = false;
        goto L3D;
    }
    state = mState;
    state->mState = 0;
L2E:;
    state->mIsChanged = false;
L3D:;
    rp::addPlayerGravity(mParts->mProperty);
}

void PlayerActionSquat::move()
{
    s32 string2[2];
    s32 string[3];
    s32 isOtherAnim;
    updateState();
    PlayerSquatState* state = mState;
    if (state->mIsChanged) {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new (((sead::SafeString*)string2)) sead::SafeString((const char*)((s32*)&data_003F0F4C)[state->mState]);
        if (!animator->isAnim((*(sead::SafeString*)string2))) {
            isOtherAnim = 1;
        } else {
            isOtherAnim = 0;
        }
        if (isOtherAnim != 0) {
            IUsePlayerAnimator* animator2 = mParts->mAnimator;
            new (((sead::SafeString*)string)) sead::SafeString((const char*)((s32*)&data_003F0F4C)[mState->mState]);
            animator2->startAnim((*(sead::SafeString*)string));
        }
    }
    updateChargeEffect();
    mState->mIsChanged = false;
}

void PlayerActionSquat::end()
{
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->endSquat();
    if (!mIsCharged) return;
    PlayerEffect* effect = mParts->mEffect;
    effect->tryDelete("JumpBackStart");
}

PlayerActionSquat::PlayerActionSquat(PlayerActionParts* parts, PlayerStandUpChecker* standUpChecker, PlayerCollisionSizeChanger* collisionSizeChanger)
{
    mParts = parts;
    mCollisionSizeChanger = collisionSizeChanger;
    mJumpCharge = 0.0f;
    mStandUpChecker = standUpChecker;
    void* state = operator new(8);
    if (state) {
        field<u8>(state, 0x4) = 0;
        field<s32>(state, 0x0) = 1;
    } else {
        state = NULL;
    }
    mState = (PlayerSquatState*)state;
    mIsCharged = false;
    mTurnFrame = 0;
}

void PlayerActionSquat::moveCollision()
{
    PlayerActionParts* parts = mParts;
    rp::movePlayerCollision(parts->mCollision, parts->mProperty);
}

void rp::movePlayerCollision(PlayerCollision* collision, PlayerProperty* property)
{
    if (!collision->isOnGround() || !(0.0f > property->mVelocity.y)) {
        collision->moveInAir();
        return;
    }
    collision->moveOnGround();
}

bool PlayerActionSquat::tryStartTurn()
{
    sead::Vector3f frontDir;
    sead::Vector3f inputDir;
    sead::Vector3f sideDir;
    f32 angle;
    PlayerInput* input = mParts->mInput;
    bool isTurn = input->isMove();
    if (isTurn) {
        PlayerInput* input2 = mParts->mInput;
        sead::Vector3f* moveInput = &input2->getMoveInput();
        f32 x5 = moveInput->x;
        f32 y = moveInput->y;
        inputDir.z = moveInput->z;
        inputDir.x = x5;
        inputDir.y = y;
        al::verticalizeVec(&inputDir, mParts->mProperty->mOppositeGravity, inputDir);
        al::normalizeOrZero(&inputDir);
        PlayerProperty* property = mParts->mProperty;
        f32 frontX = property->mFrontVec.x;
        f32 frontY = property->mFrontVec.y;
        frontDir.z = property->mFrontVec.z;
        frontDir.x = frontX;
        frontDir.y = frontY;
        al::verticalizeVec(&frontDir, mParts->mProperty->mOppositeGravity, frontDir);
        al::normalizeOrZero(&frontDir);
        isTurn = rp::isPlayerInputBack(inputDir, frontDir);
        if (isTurn) {
            PlayerSquatState* state = mState;
            if (state->mState != 4) {
                state->mState = 4;
                state->mIsChanged = true;
            }
            mTurnFrame = 0;
            mTurnDir = inputDir;
            crossProduct(&sideDir, &mParts->mProperty->mOppositeGravity, &frontDir);
            f32 turnX = mTurnDir.x;
            f32 turnY = mTurnDir.y;
            f32 turnZ = mTurnDir.z;
            f32 dot = frontDir.x * turnX + frontDir.y * turnY + frontDir.z * turnZ;
            if (!(sideDir.x * turnX + sideDir.y * turnY + sideDir.z * turnZ >= 0.0f)) {
                angle = acosF(dot);
            } else {
                angle = -acosF(dot);
            }
            mTurnAngle = angle;
            isTurn = true;
        }
    }
    return isTurn;
}

void PlayerActionSquat::updateCharge()
{
    PlayerInput* input = mParts->mInput;
    if (!input->isHoldSquat()) {
        mJumpCharge = 0.0f;
    } else {
        PlayerConst* playerConst = rp::getPlayerConst();
        u32 chargeFrame = playerConst->getSquatJumpChargeFrame();
        f32 jumpCharge = 1.0f / (f32)(u32)chargeFrame + mJumpCharge;
        mJumpCharge = jumpCharge;
        if (jumpCharge > 1.0f) jumpCharge = 1.0f;
        mJumpCharge = jumpCharge;
    }
}

void PlayerActionSquat::updateMove()
{
    sead::Vector3f vector4;
    sead::Vector3f inputDir2;
    sead::Vector3f vector3;
    sead::Vector3f moveDir;
    sead::Vector3f moveVelocity;
    sead::Vector3f vector2;
    sead::Vector3f inputDir;
    sead::Vector3f sideDir;
    sead::Vector3f frontPart;
    sead::Vector3f inputPart;
    sead::Vector3f velocityH;
    sead::Vector3f velocityV;
    sead::Vector3f vector;
    PlayerProperty* property = mParts->mProperty;
    al::verticalizeVec(&velocityH, property->mOppositeGravity, property->mVelocity);
    PlayerProperty* property2 = mParts->mProperty;
    f32 x5 = al::parallelizeVec(&velocityV, property2->mOppositeGravity, property2->mVelocity);
    PlayerInput* input = mParts->mInput;
    if (!input->isMove()) {
        moveVelocity.x = 0.0f;
        moveVelocity.y = 0.0f;
        moveVelocity.z = 0.0f;
    } else {
        PlayerInput* input2 = mParts->mInput;
        sead::Vector3f* moveInput = &input2->getMoveInput();
        f32 inputX = moveInput->x;
        f32 inputY = moveInput->y;
        inputDir.z = moveInput->z;
        inputDir.x = inputX;
        inputDir.y = inputY;
        al::normalize(&inputDir);
        PlayerProperty* property3 = mParts->mProperty;
        if (property3->mFrontVec.x * inputDir.x + property3->mFrontVec.y * inputDir.y + property3->mFrontVec.z * inputDir.z < 0.0f) {
            crossProduct(&sideDir, &property3->mUpVec, &property3->mFrontVec);
            al::normalize(&sideDir);
            f32 sideX = sideDir.x;
            f32 sideY = sideDir.y;
            f32 sideZ = sideDir.z;
            if (sideX * inputDir.x + sideY * inputDir.y + sideZ * inputDir.z >= 0.0f) {
                inputDir.x = sideX;
                inputDir.y = sideY;
            } else {
                sideZ = -sideZ;
                inputDir.x = -sideX;
                inputDir.y = -sideY;
            }
            inputDir.z = sideZ;
        }
        PlayerConst* playerConst = rp::getPlayerConst();
        f32 inputRate = 1.0f - playerConst->getSquatWalkFrontKeepRate();
        vector.setMul(inputDir, inputRate);
        inputPart = vector;
        sead::Vector3f* frontVec = &mParts->mProperty->mFrontVec;
        vector2.setMul(*frontVec, playerConst->getSquatWalkFrontKeepRate());
        frontPart = vector2;
        vector3.setAdd(inputPart, frontPart);
        moveDir = vector3;
        al::normalize(&moveDir);
        mParts->mProperty->setFrontVec(moveDir);
        vector4.setMul(moveDir, playerConst->getSquatWalkSpeed());
        f32 moveX = vector4.x;
        f32 moveY = vector4.y;
        f32 moveZ = vector4.z;
        frontPart.x = moveX;
        frontPart.y = moveY;
        frontPart.z = moveZ;
        moveVelocity.x = moveX;
        moveVelocity.y = moveY;
        moveVelocity.z = moveZ;
    }
    PlayerProperty* property4 = mParts->mProperty;
    inputDir2.setAdd(moveVelocity, velocityV);
    property4->mVelocity = inputDir2;
    rp::addPlayerGravity(mParts->mProperty);
}
