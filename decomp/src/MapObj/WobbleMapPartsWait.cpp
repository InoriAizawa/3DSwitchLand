#include "Library/Collision/SphereMoveCheck.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Sound/SeStartWithPitch.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/WobbleMapParts.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void WobbleMapParts::exeWait()
{
    s32 b68[20];
    f32 y;
    f32 z;
    al::calcUpDirByQuat((sead::Vector3f*)((s32)b68 + 0xC), mTiltQuat);
    crossProduct((sead::Vector3f*)((s32)b68 + 0x30), (sead::Vector3f*)((s32)b68 + 0xC), &mTargetUpDir);
    ((sead::Vector3f*)((s32)b68 + 0x24))->setMul(*(sead::Vector3f*)((s32)b68 + 0x30), 0.006f);
    copy<3>(b68, (void*)((s32)b68 + 0x24));
    mAngleVelocity.setAdd(mAngleVelocity, *(sead::Vector3f*)b68);
    mAngleVelocity.setMul(mAngleVelocity, 0.92f);
    al::rotateQuatMoment(&mTiltQuat, mTiltQuat, mAngleVelocity);
    al::calcUpDirByQuat((sead::Vector3f*)((s32)b68 + 0x18), mTiltQuat);
    s32 isAtLimit = al::rotateVecToVec((sead::Vector3f*)((s32)b68 + 0x3C), &mInitUpDir, (sead::Vector3f*)((s32)b68 + 0x18), mAngleMax);
    al::turnQuatUpToDir(al::getQuatPtr(this), mInitQuat, *(sead::Vector3f*)((s32)b68 + 0x3C), 1.0f);
    if (isAtLimit != 0) {
        sead::Quatf* quatf = &al::getQuat(this);
        mTiltQuat.x = quatf->x;
        mTiltQuat.y = quatf->y;
        mTiltQuat.z = quatf->z;
        mTiltQuat.w = quatf->w;
    }
    y = mInitUpDir.y;
    z = mInitUpDir.z;
    mTargetUpDir.x = mInitUpDir.x;
    mTargetUpDir.y = y;
    mTargetUpDir.z = z;
    if (getAudioKeeper()) {
        f32 x43 = mAngleVelocity.x;
        f32 y2 = mAngleVelocity.y;
        f32 z2 = mAngleVelocity.z;
        f32 angleSpeed = __builtin_sqrtf(x43 * x43 + y2 * y2 + z2 * z2);
        f32 x45 = angleSpeed;
        if (!(angleSpeed > 0.0f)) x45 = -x45;
        f32 volume = x45 * 200.0f;
        f32 x47 = angleSpeed;
        if (!(angleSpeed > 0.0f)) x47 = -x47;
        f32 pitch = 0.9f + x47 * 499.99997f;
        if (pitch < 0.7f) {
            pitch = 0.7f;
        } else if (pitch > 1.1f) {
            pitch = 1.1f;
        }
        if (isAtLimit == 0 && mIsAtLimit && angleSpeed >= 0.0006f) al::startSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*this), "SeOjBoomerangMtSeesawEnd", pitch, volume);
        if (volume >= 0.3f) al::holdSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*this), "SeOjLvBoomerangMtSeesawSwing", pitch, volume);
        mIsAtLimit = isAtLimit;
    }
}
