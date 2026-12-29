#include "Library/LiveActor/ActorHitReactionStart.hpp"

#include "Enemy/HitSensor.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/LiveActor/AlHitReactionInfo.hpp"
#include "Library/LiveActor/HitReactionStopScene.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/SensorMiddlePos.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RandomVector.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Types.hpp"

void al::BgmLine::changeVolume(s32 frames, f32 volume)
{
    mPlayer->setVolumeRate(frames, volume);
}

// False if the two directions are parallel.
bool al::calcRotationAxisAngle(sead::Vector3f* axis, f32* angle, const sead::Vector3f& from, const sead::Vector3f& to)
{
    sead::Vector3f cross;
    crossProduct(&cross, (sead::Vector3f*)&from, (sead::Vector3f*)&to);
    if (!al::normalizeOrZero(&cross)) {
        f32 dot = from.x * to.x + from.y * to.y + from.z * to.z;
        if (dot < -1.0f) {
            dot = -1.0f;
        } else if (dot > 1.0f) {
            dot = 1.0f;
        }
        f32 rotateAngle = acosF(dot);
        f32 absAngle = rotateAngle;
        if (!(rotateAngle > 0.0f)) absAngle = -absAngle;
        if (!(absAngle < 0.001f)) {
            *angle = rotateAngle;
            *axis = cross;
            return true;
        }
    }
    *angle = 0.0f;
    *axis = *&sead::Vector3f::ey;
    return false;
}

// The vector keeps its length.
void al::turnRandomVector(sead::Vector3f* out, const sead::Vector3f& vec, f32 range)
{
    f32 x = vec.x;
    f32 y = vec.y;
    f32 z = vec.z;
    al::addRandomVector(out, vec, range);
    f32 newX = out->x;
    f32 newY = out->y;
    f32 newZ = out->z;
    f32 newSqLength = newX * newX + newY * newY + newZ * newZ;
    if (newSqLength < 1.0000001e-6f) {
        *out = vec;
    } else if (__builtin_sqrtf(newSqLength) > 0.0f) {
        f32 scale = __builtin_sqrtf(x * x + y * y + z * z) / __builtin_sqrtf(newSqLength);
        out->x = newX * scale;
        out->y = newY * scale;
        out->z = newZ * scale;
    }
}

void al::ActorHitReactionCtrl::startReaction(const char* reactionName, sead::Vector3f* pos, al::HitSensor* sensor, al::HitSensor* otherSensor)
{
    sead::Vector3f betweenPos;
    al::HitReactionInfo* info;
    al::IUseEffectKeeper* actor;
    sead::Vector3f* effectPos;
    s32 i = 0;
    if (mInfoNum > 0) {
        for (;;) {
            info = &mInfos[i];
            if (al::isEqualString(info->mReactionName, reactionName)) break;
            i++;
            if (mInfoNum <= i) return;
        }
        const char* effectName = info->mEffectName;
        if (effectName) {
            if (!pos) {
                if (!sensor || !otherSensor) {
                    actor = (al::IUseEffectKeeper*)(void*)mActor;
                    effectPos = NULL;
                    if (actor) actor = (al::IUseEffectKeeper*)((u8*)actor + 0x4);
                } else {
                    al::calcPosBetweenSensors(&betweenPos, sensor, otherSensor, info->mEffectPosOffsetBetweenSensors);
                    actor = (al::IUseEffectKeeper*)(void*)mActor;
                    effectName = info->mEffectName;
                    effectPos = &betweenPos;
                    if (actor) actor = (al::IUseEffectKeeper*)((u8*)actor + 0x4);
                }
                al::emitEffect(actor, effectName, effectPos);
            } else {
                al::IUseEffectKeeper* effectUser = (al::IUseEffectKeeper*)(void*)mActor;
                if (effectUser) effectUser = (al::IUseEffectKeeper*)((u8*)effectUser + 0x4);
                al::emitEffect(effectUser, effectName, pos);
            }
        }
        const char* soundName = info->mSoundName;
        if (soundName) {
            al::IUseAudioKeeper* audioUser = (al::IUseAudioKeeper*)(void*)mActor;
            if (audioUser) audioUser = (al::IUseAudioKeeper*)((u8*)audioUser + 0x8);
            al::startSeByName(audioUser, soundName);
        }
        const char* cameraShakeName = info->mCameraShakeName;
        if (cameraShakeName) al::startCameraShakeByName(cameraShakeName);
        s32 stopSceneFrame = info->mStopSceneFrame;
        if (stopSceneFrame > 0) al::requestStopScene(stopSceneFrame);
    }
}

void sead::normalizeQuat(sead::Quatf* quat)
{
    f32 x = quat->x;
    f32 y = quat->y;
    f32 z = quat->z;
    f32 w = quat->w;
    f32 length = __builtin_sqrtf(w * w + x * x + y * y + z * z);
    if (length > 0.0f) {
        f32 invLength = 1.0f / length;
        quat->w = w * invLength;
        quat->z = z * invLength;
        quat->x = x * invLength;
        quat->y = y * invLength;
    }
}
