#include "Library/Input/PadTriggerSelect.hpp"
#include "Library/LiveActor/ActorAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/WheelMapParts.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void WheelMapParts::exeWait()
{
    f32 rotateDegree2;
    al::Se* rollSe;
    f32 volume;
    f32 x9;
    f32 railDegree;
    f32 accelRate = al::normalizeAbs(mPlayerOffset, 50.0f, 100.0f);
    f32 rotateDegree = mRotateDegree;
    f32 nextSpeed = (mRotateSpeed + mAccel * (accelRate * 0.001f)) * 0.97f;
    mRotateSpeed = nextSpeed;
    mRotateDegree = rotateDegree + nextSpeed;
    if (!al::isExistRail(this)) {
        f32 x5 = al::modf(mRotateDegree + 360.0f, 360.0f);
        x9 = 0.0f;
        f32 rotateSpeed = mRotateSpeed;
        mRotateDegree = x5;
        if (!(rotateSpeed > x9)) rotateSpeed = -rotateSpeed;
        if (rotateSpeed <= 0.01f) goto L15F;
        al::holdSeWithParam(&((al::IUseAudioKeeper&)*this), "Roll", 2);
        rollSe = al::tryFindPlayingSe(&((al::IUseAudioKeeper&)*this), "SeOjLvLavaWheelNutRoll");
        if (!rollSe) goto L15F;
        f32 rotateSpeed2 = mRotateSpeed;
        if (!(rotateSpeed2 > x9)) rotateSpeed2 = -rotateSpeed2;
        volume = rotateSpeed2 + 0.28f;
        if (volume < x9) goto LEB;
        if (!(volume > 1.0f)) goto L15D;
    } else {
        x9 = 0.0f;
        s32 isReflect = 0;
        if (!mIsRailForward) {
            railDegree = mRailDegree;
            f32 minDegree = -railDegree;
            if (mRotateDegree < minDegree) {
                f32 rotateSpeed3 = mRotateSpeed;
                mRotateDegree = minDegree;
                if (rotateSpeed3 < x9) {
                    if (!(rotateSpeed3 < mAccel * -0.001f)) {
                        mRotateSpeed = x9;
                    } else {
                        isReflect = 1;
                    }
                }
            }
            if (mRotateDegree > x9) {
                f32 rotateSpeed4 = mRotateSpeed;
                mRotateDegree = x9;
                if (rotateSpeed4 > x9) {
                    if (!(rotateSpeed4 > mAccel * 0.001f)) {
                        mRotateSpeed = x9;
                    } else {
                        isReflect = 1;
                    }
                }
            }
            rotateDegree2 = -mRotateDegree;
        } else {
            if (mRotateDegree < x9) {
                f32 rotateSpeed5 = mRotateSpeed;
                mRotateDegree = x9;
                if (rotateSpeed5 < x9) {
                    if (!(rotateSpeed5 < mAccel * -0.001f)) {
                        mRotateSpeed = x9;
                    } else {
                        isReflect = 1;
                    }
                }
            }
            railDegree = mRailDegree;
            if (mRotateDegree > railDegree) {
                f32 rotateSpeed6 = mRotateSpeed;
                mRotateDegree = railDegree;
                if (rotateSpeed6 > x9) {
                    if (!(rotateSpeed6 > mAccel * 0.001f)) {
                        mRotateSpeed = x9;
                    } else {
                        isReflect = 1;
                    }
                }
            }
            rotateDegree2 = mRotateDegree;
        }
        f32 railRate = rotateDegree2 / railDegree;
        if (isReflect != 0) {
            f32 reflectSpeed = mRotateSpeed * -0.2f;
            mRotateSpeed = reflectSpeed;
            if (!(reflectSpeed > x9)) reflectSpeed = -reflectSpeed;
            if (reflectSpeed > 0.01f) {
                al::startSe(&((al::IUseAudioKeeper&)*this), "Reflect");
                al::Se* hitSe = al::tryFindPlayingSe(&((al::IUseAudioKeeper&)*this), "SeOjLavaWheelStepHit");
                if (!hitSe) {
                    hitSe = al::tryFindPlayingSe(&((al::IUseAudioKeeper&)*this), "SeOjLavaWheelGoalHit");
                    if (!hitSe) {
                        hitSe = al::tryFindPlayingSe(&((al::IUseAudioKeeper&)*this), "SeOjLavaWheelStairHit");
                        if (!hitSe) {
                            hitSe = al::tryFindPlayingSe(&((al::IUseAudioKeeper&)*this), "SeOjLavaWheelNutHitTip");
                            if (!hitSe) goto LAC;
                        }
                    }
                }
                f32 rotateSpeed7 = mRotateSpeed;
                if (!(rotateSpeed7 > x9)) rotateSpeed7 = -rotateSpeed7;
                f32 x42 = x9;
                f32 hitVolume = rotateSpeed7 * 10.0f - 0.05f;
                if (hitVolume < x42) {
                    hitVolume = x42;
                } else if (hitVolume > 1.0f) {
                    hitVolume = 1.0f;
                }
                al::setSeVolume((al::SoundVolumeControl*)hitSe, hitVolume);
            }
        }
    LAC:;
        al::setRailCoordAndTrans(this, al::getRailTotalLength(this) * railRate);
        f32 rotateSpeed8 = mRotateSpeed;
        if (!(rotateSpeed8 > x9)) rotateSpeed8 = -rotateSpeed8;
        if (rotateSpeed8 <= 0.01f) goto L15F;
        al::holdSeWithParam(&((al::IUseAudioKeeper&)*this), "Roll", 2);
        rollSe = al::tryFindPlayingSe(&((al::IUseAudioKeeper&)*this), "SeOjLvLavaWheelStepRoll");
        if (!rollSe) {
            rollSe = al::tryFindPlayingSe(&((al::IUseAudioKeeper&)*this), "SeOjLvLavaWheelGoalRoll");
            if (!rollSe) {
                rollSe = al::tryFindPlayingSe(&((al::IUseAudioKeeper&)*this), "SeOjLvLavaWheelStairRoll");
                if (!rollSe) {
                    rollSe = al::tryFindPlayingSe(&((al::IUseAudioKeeper&)*this), "SeOjLvLavaWheelNutRoll");
                    if (!rollSe) goto L15F;
                }
            }
        }
        f32 rotateSpeed9 = mRotateSpeed;
        if (!(rotateSpeed9 > x9)) rotateSpeed9 = -rotateSpeed9;
        volume = rotateSpeed9 + 0.28f;
        if (volume < x9) goto LEB;
        if (!(volume > 1.0f)) goto L15D;
    }
    volume = 1.0f;
    goto L15D;
LEB:;
    volume = x9;
L15D:;
    al::setSeVolume((al::SoundVolumeControl*)rollSe, volume);
L15F:;
    sead::Quatf* quatf = al::getQuatPtr(this);
    al::rotateQuatRadian(quatf, mStartQuat, mSideDir, al::modf(mRotateDegree + 360.0f, 360.0f) * 0.017453292f);
    mPlayerOffset = 0.0f;
}
