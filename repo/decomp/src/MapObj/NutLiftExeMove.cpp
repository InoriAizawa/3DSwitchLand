#include "Library/Math/VectorCalc.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/NutLift.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void NutLift::exeMove()
{
    sead::Vector3f cross;
    sead::Vector3f touchPosH;
    sead::Vector3f touchMoveH;
    sead::Vector3f touchMove;
    f32 y;
    if (mIsPlayerOn == 1 && mIsPlayerOnPrev == 1) {
        touchMove.setSub(mTouchPos, mPrevTouchPos);
        f32 accel = 0.0f;
        f32 touchMoveZ = touchMove.z;
        touchMoveH.x = touchMove.x;
        touchMoveH.z = touchMoveZ;
        touchMoveH.y = accel;
        touchPosH = mTouchPos;
        touchPosH.y = accel;
        crossProduct(&cross, &touchPosH, &touchMoveH);
        y = cross.y;
        f32 rotateSpeed = mRotateSpeed;
        if (y > 2000.0f) accel = 0.2f;
        if (y < -2000.0f) accel = -0.2f;
        mRotateSpeed = rotateSpeed + accel;
    }
    if (getAudioKeeper() && mRotateDegree != mMaxRotateDegree) {
        f32 rotateSpeed2 = mRotateSpeed;
        f32 rotateSpeedAbs = rotateSpeed2;
        if (!(rotateSpeed2 > 0.0f)) rotateSpeedAbs = -rotateSpeedAbs;
        if (rotateSpeedAbs >= 0.1f) {
            f32 pitchSpeed = rotateSpeed2;
            if (!(rotateSpeed2 > 0.0f)) {
                rotateSpeed2 = -rotateSpeed2;
                pitchSpeed = -pitchSpeed;
            }
            f32 pitch = 0.2f + rotateSpeed2 * 0.5f;
            f32 volume = pitchSpeed * 0.5f;
            if (volume > 0.2f) {
                al::Se* se = al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeOjLvLavaWheelNutRoll", 2);
                al::setSeVolume((al::SoundVolumeControl*)se, volume);
                se->mTempoRatio = pitch;
            }
        }
    }
}
