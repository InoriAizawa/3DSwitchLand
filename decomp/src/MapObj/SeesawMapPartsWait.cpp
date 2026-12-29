#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Sound/SeHoldWithParam.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/SeesawMapParts.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void SeesawMapParts::exeWait()
{
    f32 newVelocity;
    s32 rideSide = mRideSide;
    s32 ridePower = mRidePower;
    if (rideSide <= 0) {
        if (rideSide >= 0) {
            s32 v2 = ridePower;
            if (v2 < 0) {
                ridePower++;
                if (v2 == 0) goto L14;
            } else {
                if (v2 <= 0) goto L14;
                ridePower--;
            }
        } else {
            ridePower--;
            mRidePower = ridePower;
            if (ridePower <= -0xF) ridePower = -0xF;
        }
    } else {
        ridePower++;
        mRidePower = ridePower;
        if (ridePower > 0xF) ridePower = 0xF;
    }
    mRidePower = ridePower;
L14:;
    s32 v3 = ridePower;
    f32 accel = 0.1f;
    f32 angleVelocity = mAngleVelocity;
    f32 angleDegree = mAngleDegree;
    mRideSide = 0;
    if (v3 <= 0) {
        if (v3 >= 0) {
            accel = 0.05f;
            if (!(0.0f <= angleDegree)) goto L6D;
        }
        newVelocity = angleVelocity - accel;
        goto L22;
    }
L6D:;
    newVelocity = angleVelocity + accel;
L22:;
    mAngleVelocity = newVelocity;
    f32 dampedVelocity = newVelocity * 0.97f;
    mAngleVelocity = dampedVelocity;
    mAngleDegree = angleDegree + dampedVelocity;
    f32 angleAbs = angleDegree + dampedVelocity;
    f32 angleMax = mAngleMax;
    if (!(angleDegree + dampedVelocity > 0.0f)) angleAbs = -angleAbs;
    if (angleAbs > angleMax) {
        if (al::isSameSign(dampedVelocity, angleDegree + dampedVelocity) != 0.0f) mAngleVelocity *= -0.2f;
        f32 angleMax2 = mAngleMax;
        f32 angleDegree2 = mAngleDegree;
        if (angleDegree2 < -angleMax2) {
            angleDegree2 = -angleMax2;
        } else if (angleDegree2 > angleMax2) {
            angleDegree2 = angleMax2;
        }
        mAngleDegree = angleDegree2;
        f32 angleVelocity2 = mAngleVelocity;
        if (!(angleVelocity2 > 0.0f)) angleVelocity2 = -angleVelocity2;
        if (angleVelocity2 > 0.2f) al::startHitReaction(this, "\222\133\223\137\203\161\203\142\203\147" /* 端点ヒット */);
    }
    f32 angleVelocity3 = mAngleVelocity;
    if (!(angleVelocity3 > 0.0f)) angleVelocity3 = -angleVelocity3;
    if (angleVelocity3 > 1.0f) al::tryHoldSeWithParam(&((al::IUseAudioKeeper&)*this), "Swing", 2);
    sead::Quatf* quatf = al::getQuatPtr(this);
    al::rotateQuatRadian(quatf, mInitQuat, mSideDir, mAngleDegree * 0.017453292f);
}
