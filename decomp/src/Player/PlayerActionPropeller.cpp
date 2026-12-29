#include "Player/PlayerActionPropeller.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPropellerFlownFlag.hpp"
#include "Player/PlayerPropellerState.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSound.hpp"
#include "Player/PlayerVerticalLimitSkipFlag.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Scales only the part of the velocity along the direction.
void rp::scaleVelocityDir(sead::Vector3f* velocity, const sead::Vector3f& dir, f32 rate)
{
    sead::Vector3f scaledVelocity;
    sead::Vector3f vector2;
    sead::Vector3f dirVelocity;
    sead::Vector3f vector;
    f32 dirSpeed = velocity->x * dir.x + velocity->y * dir.y + velocity->z * dir.z;
    vector.setMul(dir, dirSpeed);
    dirVelocity = vector;
    velocity->setSub(*velocity, dirVelocity);
    vector2.setMul(dir, dirSpeed * rate);
    scaledVelocity = vector2;
    velocity->setAdd(*velocity, scaledVelocity);
}

f32 rp::getPlayerFigureScale(PlayerFigure* figure)
{
    return *figure == cPlayerFigure_Mini ? 0.25f : 0.5f;
}

bool rp::isPlayerInputBack(const sead::Vector3f& input, const sead::Vector3f& front)
{
    return front.x * input.x + front.y * input.y + front.z * input.z <= -0.17364818f ? 1 : 0;
}

bool rp::isPlayerInputBack(PlayerInput* input, PlayerProperty* property, const sead::Vector3f& front)
{
    sead::Vector3f inputDir;
    sead::Vector3f frontDir;
    s32 isBack;
    sead::Vector3f* moveInput = &input->getMoveInput();
    f32 x = moveInput->x;
    f32 y = moveInput->y;
    f32 z = moveInput->z;
    if (__builtin_sqrtf(x * x + y * y + z * z) >= 0.8f) {
        al::verticalizeVec(&inputDir, property->mUpVec, input->getMoveInput());
        if (!al::normalizeOrZero(&inputDir)) {
            frontDir = front;
            if (!al::normalizeOrZero(&frontDir) && frontDir.x * inputDir.x + frontDir.y * inputDir.y + frontDir.z * inputDir.z <= -0.17364818f) {
                isBack = 1;
                return isBack;
            }
        }
    }
    isBack = 0;
    return isBack;
}

void rp::turnPlayerFrontToInput(PlayerProperty* property, PlayerInput* input)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Quatf quatf;
    sead::Vector3f vector;
    PlayerProperty* playerProperty = (PlayerProperty*)input->isMove();
    if (playerProperty) {
        f32 y = property->mOppositeGravity.y;
        f32 z = property->mOppositeGravity.z;
        property->mUpVec.x = property->mOppositeGravity.x;
        property->mUpVec.y = y;
        property->mUpVec.z = z;
        al::verticalizeVec(&vector, property->mUpVec, input->getMoveInput());
        playerProperty = (PlayerProperty*)al::normalizeOrZero(&vector);
        if (!playerProperty) {
            crossProduct(&vector3, &property->mUpVec, &property->mFrontVec);
            al::normalizeOrZero(&vector3);
            f32 x21 = vector.x;
            f32 y2 = vector.y;
            f32 z2 = vector.z;
            f32 x22 = property->mFrontVec.x * x21 + property->mFrontVec.y * y2 + property->mFrontVec.z * z2;
            f32 x23 = vector3.x * x21 + vector3.y * y2 + vector3.z * z2;
            if (x22 < -1.0f) {
                x22 = -1.0f;
            } else if (x22 > 1.0f) {
                x22 = 1.0f;
            }
            f32 x27 = acosF(x22);
            PlayerConst* playerConst = rp::getPlayerConst();
            f32 x28 = playerConst->getSwimTurnDegree() * 3.1415927f * 0.0055555557f;
            if (x27 > x28) x27 = x28;
            if (x23 < 0.0f) x27 = -x27;
            makeQuat(&quatf, &property->mUpVec, x27);
            f32 x33 = property->mFrontVec.x;
            f32 y3 = property->mFrontVec.y;
            f32 z3 = property->mFrontVec.z;
            vector2.x = x33;
            vector2.y = y3;
            vector2.z = z3;
            f32 y4 = quatf.y;
            f32 z4 = quatf.z;
            f32 x34 = quatf.x;
            f32 w = quatf.w;
            f32 x35 = z4 * x33 - x34 * z3 + w * y3;
            f32 x36 = y4 * z3 - z4 * y3 + w * x33;
            f32 x37 = x34 * y3 - y4 * x33 + w * z3;
            f32 x38 = -(x34 * x33) - y4 * y3 - z4 * z3;
            vector2.x = x36 * w - x35 * z4 + x37 * y4 - x38 * x34;
            vector2.y = x35 * w + x36 * z4 - x37 * x34 - x38 * y4;
            vector2.z = x35 * x34 - x36 * y4 + x37 * w - x38 * z4;
            al::verticalizeVec(&vector2, property->mUpVec, vector2);
            al::normalize(&vector2);
            playerProperty = property;
            playerProperty->setFrontVec(vector2);
        }
    }
}

void rp::blendPlayerFrontToInput(PlayerProperty* property, PlayerInput* input, f32 rate)
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 z;
    rp::getPlayerConst();
    sead::Vector3f* moveInput = &input->getMoveInput();
    f32 x = moveInput->x;
    f32 y = moveInput->y;
    vector5.z = moveInput->z;
    vector5.x = x;
    vector5.y = y;
    al::normalize(&vector5);
    vector = property->mFrontVec;
    al::verticalizeVec(&vector, property->mOppositeGravity, vector);
    if (al::normalizeOrZero(&vector)) vector = vector5;
    property->mFrontVec.x = vector5.x;
    property->mFrontVec.y = vector5.y;
    z = vector5.z;
    property->mFrontVec.z = z;
    if (vector.x * property->mFrontVec.x + vector.y * property->mFrontVec.y + vector.z * z < 6.123032e-17f) {
        crossProduct(&vector4, &property->mOppositeGravity, &vector);
        al::verticalizeVec(&vector4, property->mOppositeGravity, vector4);
        al::normalizeOrZero(&vector4);
        if (vector4.x * vector5.x + vector4.y * vector5.y + vector4.z * vector5.z < 0.0f) vector4.setMul(vector4, -1.0f);
        property->mFrontVec = vector4;
    }
    vector6.setMul(property->mFrontVec, rate);
    f32 y2 = vector6.y;
    f32 z2 = vector6.z;
    vector2.x = vector6.x;
    vector2.y = y2;
    vector2.z = z2;
    vector7.setMul(vector, 1.0f - rate);
    f32 y3 = vector7.y;
    f32 z3 = vector7.z;
    vector3.x = vector7.x;
    vector3.y = y3;
    vector3.z = z3;
    vector8.setAdd(vector2, vector3);
    f32 y4 = vector8.y;
    f32 z4 = vector8.z;
    property->mFrontVec.x = vector8.x;
    property->mFrontVec.y = y4;
    property->mFrontVec.z = z4;
    al::normalize(&property->mFrontVec);
}

void PlayerActionPropeller::holdRiseSe()
{
    s32 string[3];
    PlayerConst* playerConst = rp::getPlayerConst();
    playerConst->getPropellerRiseFrame();
    playerConst->getPropellerRiseEndFrame();
    PlayerConst* playerConst2 = rp::getPlayerConst();
    u32 propellerSoundFrame = playerConst2->getPropellerSoundFrame();
    u32 v = propellerSoundFrame;
    u32 v2 = mSoundFrame;
    PlayerSound* sound = mParts->mSound;
    new (((sead::SafeString*)string)) sead::SafeString("SePmLvPropellerFlyStart");
    sound->holdSe((*(sead::SafeString*)string), v < v2 ? 7 : 2);
    mSoundFrame = (s32)mSoundFrame + 1;
}

// Pushes the player up for as long as the jump button is held, weaker at the end; true when the rise is over.
bool PlayerActionPropeller::updateRise()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    u32 riseFrame2;
    s32 v4;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerConst* playerConst2 = rp::getPlayerConst();
    u32 v = playerConst2->getPropellerRiseFrame();
    s32 v2 = v + playerConst2->getPropellerRiseEndFrame();
    PlayerInput* input = mParts->mInput;
    if (!input->isHoldJump()) mIsHoldJump = false;
    if (!mIsHoldJump) {
        u32 propellerRiseFrameMin = playerConst->getPropellerRiseFrameMin();
        u32 riseFrame = mRiseFrame;
        if (propellerRiseFrameMin <= riseFrame) {
            if ((s32)riseFrame == 0) return false;
            mRiseFrame = v2;
            goto L29;
        }
    }
    riseFrame2 = mRiseFrame;
    if (riseFrame2 < (u32)v2) mRiseFrame = (s32)riseFrame2 + 1;
L29:;
    u32 riseFrame3 = mRiseFrame;
    if ((s32)riseFrame3 != 0) {
        if ((u32)v2 <= riseFrame3) {
            v4 = 1;
        } else {
            f32 x5 = 1.0f;
            u32 propellerRiseFrame6 = playerConst->getPropellerRiseFrame();
            if (mRiseFrame > propellerRiseFrame6) {
                u32 propellerRiseEndFrame6 = playerConst->getPropellerRiseEndFrame();
                x5 = (f32)(u32)(v2 - mRiseFrame) / (f32)(u32)propellerRiseEndFrame6 * x5;
            }
            PlayerProperty* property = mParts->mProperty;
            vector.setMul(property->mOppositeGravity, playerConst->getPropellerRiseAccel());
            vector2 = vector;
            vector4.setMul(vector2, x5);
            vector3 = vector4;
            property->mVelocity.setAdd(property->mVelocity, vector3);
            v4 = 0;
        }
        return v4;
    }
    return false;
}

void PlayerActionPropeller::setup()
{
    PlayerActionAir::setup();
    mRiseFrame = 0;
    mSoundFrame = 0;
    PlayerVerticalLimitSkipFlag* propeller = mPropeller;
    propeller->on();
    PlayerPropellerFlownFlag* flownFlag = mFlownFlag;
    if (!flownFlag->isFlown()) {
        mState = cPlayerPropellerState_WaitRise;
    } else {
        PlayerConst* playerConst = rp::getPlayerConst();
        u32 v6 = playerConst->getPropellerRiseFrame();
        mRiseFrame = playerConst->getPropellerRiseEndFrame() + v6;
        mState = cPlayerPropellerState_WaitFloat;
    }
    mIsHoldJump = true;
    mIsFlying = true;
}

void PlayerActionPropeller::move()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerInput* input3;
    PlayerSound* sound;
    PlayerInput* input4;
    PlayerProperty* property5;
    f32 x46;
    PlayerConst* playerConst2;
    s32 v12;
    f32 x;
    PlayerProperty* property;
    PlayerInput* input;
    PlayerProperty* property2;
    PlayerInput* input2;
    PlayerConst* playerConst = rp::getPlayerConst();
    mSideSpeedRate = playerConst->getPropellerSideSpeedRate();
    switch (mState) {
    case cPlayerPropellerState_WaitRise:
        mIsBrakeWithoutInput = false;
        property = mParts->mProperty;
        x = property->mVelocity.x * property->mGravity.x + property->mVelocity.y * property->mGravity.y + property->mVelocity.z * property->mGravity.z;
        if (!(playerConst->getPropellerStartFallSpeed() <= x)) goto LA1;
        input = mParts->mInput;
        if (!input->isHoldJump()) goto LA1;
        property2 = mParts->mProperty;
        vector.setMul(property2->mGravity, property2->mGravity.x * property2->mVelocity.x + property2->mGravity.y * property2->mVelocity.y + property2->mGravity.z * property2->mVelocity.z);
        vector3 = vector;
        property2->mVelocity.setSub(property2->mVelocity, vector3);
        mState = cPlayerPropellerState_Rise;
        goto LA1;
    case cPlayerPropellerState_Brake:
        mIsBrakeWithoutInput = false;
        input2 = mParts->mInput;
        if (!input2->isHoldJump()) {
            mState = cPlayerPropellerState_Fall;
        } else {
            f32 propellerBrakeRate3 = playerConst->getPropellerBrakeRate();
            PlayerProperty* property3 = mParts->mProperty;
            rp::scaleVelocityDir(&property3->mVelocity, property3->mGravity, propellerBrakeRate3);
            PlayerProperty* property4 = mParts->mProperty;
            f32 x21 = property4->mVelocity.x * property4->mGravity.x + property4->mVelocity.y * property4->mGravity.y + property4->mVelocity.z * property4->mGravity.z;
            if (x21 < playerConst->getPropellerBrakeEndSpeed()) mState = cPlayerPropellerState_Rise;
        }
        break;
    case cPlayerPropellerState_Rise:
        mIsBrakeWithoutInput = false;
        if (updateRise()) mState = cPlayerPropellerState_Float;
        break;
    case cPlayerPropellerState_Float:
        mIsBrakeWithoutInput = true;
        input3 = mParts->mInput;
        if (!input3->isHoldJump()) goto LA1;
        sound = mParts->mSound;
        sound->holdSe("SePmLvPropellerFlyDownSlow", 2);
        goto LA1;
    case cPlayerPropellerState_Fall:
        mIsBrakeWithoutInput = false;
        goto LA1;
    case cPlayerPropellerState_WaitFloat:
        mIsBrakeWithoutInput = false;
        input4 = mParts->mInput;
        if (!input4->isHoldJump()) goto LA1;
        property5 = mParts->mProperty;
        al::verticalizeVec(&property5->mVelocity, property5->mOppositeGravity, property5->mVelocity);
        mState = cPlayerPropellerState_Float;
        goto LA1;
    default:
        goto LA1;
    }
    holdRiseSe();
LA1:;
    PlayerPropellerState state = mState;
    if (state != cPlayerPropellerState_WaitRise) {
        x46 = 0.0f;
        if (state == cPlayerPropellerState_Brake) goto LCB;
        if (state != cPlayerPropellerState_WaitFloat) {
            PlayerProperty* property6 = mParts->mProperty;
            if (!(property6->mVelocity.x * property6->mOppositeGravity.x + property6->mVelocity.y * property6->mOppositeGravity.y + property6->mVelocity.z * property6->mOppositeGravity.z > x46)) {
                PlayerConst* playerConst3 = rp::getPlayerConst();
                u32 v13 = playerConst3->getPropellerRiseFrame();
                u32 propellerRiseEndFrame = playerConst3->getPropellerRiseEndFrame();
                if (propellerRiseEndFrame + v13 <= mRiseFrame) {
                    PlayerInput* input5 = mParts->mInput;
                    if (!input5->isHoldJump()) {
                        playerConst2 = rp::getPlayerConst();
                        v12 = field<s32>(field<s32>(playerConst2, 0x0), 0x10);
                        goto LCA;
                    }
                    playerConst2 = rp::getPlayerConst();
                    v12 = field<s32>(field<s32>(playerConst2, 0x0), 0x3F4);
                    goto LCA;
                }
            }
            playerConst2 = rp::getPlayerConst();
            v12 = field<s32>(field<s32>(playerConst2, 0x0), 0x3F0);
            goto LCA;
        }
    }
    playerConst2 = rp::getPlayerConst();
    v12 = field<s32>(field<s32>(playerConst2, 0x0), 0x3EC);
LCA:;
    x46 = ((f32 (*)(s32))v12)((s32)playerConst2);
LCB:;
    mGravityAccel = x46;
    PlayerActionAir::move();
    PlayerProperty* property7 = mParts->mProperty;
    crossProduct(&vector2, &property7->mUpVec, &property7->mFrontVec);
    if (!al::normalizeOrZero(&vector2)) rp::scaleVelocityDir(&mParts->mProperty->mVelocity, vector2, 0.95f);
}

void PlayerActionPropeller::end()
{
    PlayerVerticalLimitSkipFlag* propeller = mPropeller;
    propeller->off();
    PlayerPropellerFlownFlag* flownFlag = mFlownFlag;
    flownFlag->setFlown();
    mIsFlying = false;
    PlayerActionAir::end();
}

PlayerActionPropeller::PlayerActionPropeller(PlayerActionParts* parts, PlayerActionFlag_4* a2, PlayerVerticalLimitSkipFlag* propeller, PlayerPropellerFlownFlag* flownFlag)
    : PlayerActionAir(parts, a2)
{
    mRiseFrame = 0;
    mState = cPlayerPropellerState_Brake;
    mSoundFrame = 0;
    mGravityAccel = 0.0f;
    mIsHoldJump = false;
    mIsFlying = false;
    mIsTurned = false;
    mPropeller = propeller;
    mFlownFlag = flownFlag;
}

void PlayerActionPropeller::updateFront()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    f32 propellerTurnRate3 = playerConst->getPropellerTurnRate();
    PlayerActionParts* parts = mParts;
    rp::blendPlayerFrontToInput(parts->mProperty, parts->mInput, propellerTurnRate3);
    PlayerActionParts* parts2 = mParts;
    PlayerProperty* property = parts2->mProperty;
    mStartFront = property->mFrontVec;
    crossProduct(&mStartSide, &parts2->mProperty->mUpVec, &mStartFront);
    al::normalize(&mStartSide);
}

void al::normalize(sead::Vector3f* vec)
{
    vec->normalize();
}

f32 PlayerActionPropeller::getGravityAccel()
{
    return mGravityAccel;
}

f32 PlayerActionPropeller::getMaxFallSpeed()
{
    PlayerInput* input = mParts->mInput;
    if (!input->isHoldJump()) {
        PlayerConst* playerConst = rp::getPlayerConst();
        return playerConst->getPropellerFallSpeedMax();
    }
    PlayerConst* playerConst2 = rp::getPlayerConst();
    return playerConst2->getPropellerFloatSpeedMax();
}

f32 PlayerActionPropeller::getBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getPropellerMoveBrakeRate();
}
