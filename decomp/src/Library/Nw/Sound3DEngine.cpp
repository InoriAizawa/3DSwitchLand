#include "Library/Nw/Sound3DEngine.hpp"

#include "Enemy/KuriboTowerChildFollow.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/Sound3DActorSetup.hpp"
#include "Library/Nw/Sound3DEngineTypes.hpp"
#include "Library/Nw/Sound3DManager.hpp"
#include "Library/Nw/SoundAmbientParam.hpp"
#include "Library/Sead/Audio3DMgr.hpp"
#include "Library/Sead/CtrDevice.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

f32 nw::snd::internal::interpolateLinear(f32 x, f32 x0, f32 x1, f32 y0, f32 y1)
{
    return x0 == x1 ? (y0 + y1) * 0.5f : (y0 - y1) * x / (x0 - x1) + (x0 * y1 - x1 * y0) / (x0 - x1);
}

s32 nw::snd::Sound3DEngine::getAmbientPriority(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId)
{
    nw::snd::SoundAmbientParam ambientParam;
    s32 priorityFlag = param->mControlFlags & 2;
    ambientParam.mVolume = 1.0f;
    ambientParam.mPitch = 1.0f;
    ambientParam.mPan = 0.0f;
    ambientParam.mSurroundPan = 0.0f;
    ambientParam.mFxSend = 0.0f;
    ambientParam.mLpfFreq = 0.0f;
    ambientParam.mBiquadFilterValue = 0.0f;
    s32 updateFlags = 0x1000000;
    ambientParam.mBiquadFilterType = 0;
    ambientParam.mPriority = 0;
    ambientParam.mUserData = 0;
    if (priorityFlag != 0) updateFlags = updateFlags | updateFlags >> 0x17;
    calcAmbientParam(manager, param, soundId, updateFlags, &ambientParam);
    return ambientParam.mPriority;
}

void nw::snd::Sound3DEngine::updateAmbientParam(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId, nw::snd::SoundAmbientParam* outParam)
{
    s32 updateFlags = 0;
    u32 controlFlags = param->mControlFlags;
    if ((s32)(controlFlags & 1) != 0) updateFlags = 1;
    if ((s32)(controlFlags & 2) != 0) updateFlags |= 2;
    if ((s32)(controlFlags & 4) != 0) updateFlags |= 4;
    if ((s32)(controlFlags & 8) != 0) updateFlags |= 8;
    u8 dopplerFactor = param->mDopplerFactor;
    if ((s32)(controlFlags & 16) != 0) updateFlags |= 16;
    if (dopplerFactor != 0) updateFlags |= 32;
    calcAmbientParam(manager, param, soundId, updateFlags, outParam);
}

void nw::snd::Sound3DEngine::calcAmbientParam(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId, u32 updateFlags, nw::snd::SoundAmbientParam* outParam)
{
    s32 secondResult[1];
    f32 firstResult;
    sead::Vector3f direction;
    s32 isEnd;
    u32 flags = updateFlags;
    if ((s32)(flags & 1) != 0) outParam->mVolume = 0.0f;
    if ((s32)(flags & 2) != 0) outParam->mPriority = -manager->mMaxPriorityReduction;
    if ((s32)(flags & 16) != 0) outParam->mBiquadFilterValue = 1.0f;
    nw::ut::internal::LinkListNode* next = manager->mListeners.mNode.mNext;
    if (manager->mListeners.mCount > 1) flags &= ~0x2C;
    s32 isListEnd = next != &manager->mListeners.mNode ? 0 : 1;
    if ((isListEnd ^ 1) != 0) {
        do {
            f32 distance = 0.0f;
            nw::snd::Sound3DListener* listener = (nw::snd::Sound3DListener*)((u8*)next + -0x64);
            if ((s32)(flags & 0x33) != 0) {
                f32 directionX = param->mPosition.x - listener->mPosition.x;
                direction.x = directionX;
                f32 directionY = param->mPosition.y - listener->mPosition.y;
                direction.y = directionY;
                f32 directionZ = param->mPosition.z - listener->mPosition.z;
                direction.z = directionZ;
                distance = __builtin_sqrtf(directionX * directionX + directionY * directionY + directionZ * directionZ);
            }
            if ((s32)(flags & 3) == 0) {
                if ((s32)(flags & 0xC) == 0) goto L5B;
            } else {
                nw::snd::internal::Sound3DCalculator::calcVolumeAndPriority(manager, listener, param, &firstResult, distance, (s32*)secondResult);
                if ((s32)(flags & 1) == 0) {
                    if ((s32)(flags & 2) == 0) {
                        if ((s32)(flags & 0xC) == 0) goto L5B;
                        goto L4D;
                    }
                } else {
                    f32 volume = outParam->mVolume;
                    f32 listenerVolume = firstResult;
                    if (!(listenerVolume < volume)) volume = listenerVolume;
                    outParam->mVolume = volume;
                    if ((s32)(flags & 2) == 0) {
                        if ((s32)(flags & 0xC) == 0) goto L5B;
                        goto L4D;
                    }
                }
                s32 priority = outParam->mPriority;
                s32 listenerPriority = field<s32>(secondResult, 0x0);
                if (listenerPriority >= priority) priority = listenerPriority;
                outParam->mPriority = priority;
                if ((s32)(flags & 0xC) == 0) goto L5B;
            }
        L4D:;
            nw::snd::internal::Sound3DCalculator::calcPan(manager, listener, param, &mPanParam, &firstResult, (f32*)secondResult);
            if ((s32)(flags & 4) != 0) outParam->mPan = firstResult;
            if ((s32)(flags & 8) != 0) outParam->mSurroundPan = field<f32>(secondResult, 0x0);
        L5B:;
            if ((s32)(flags & 32) != 0) {
                nw::snd::internal::Sound3DCalculator::calcPitch(manager, listener, param, &direction, distance, &firstResult);
                outParam->mPitch = firstResult;
            }
            if ((s32)(flags & 16) != 0) {
                nw::snd::internal::Sound3DCalculator::calcBiquadFilterValue(manager, listener, param, &firstResult, distance);
                outParam->mBiquadFilterType = manager->mBiquadFilterType;
                f32 biquadFilterValue = outParam->mBiquadFilterValue;
                f32 listenerFilterValue = firstResult;
                if (!(listenerFilterValue > biquadFilterValue)) biquadFilterValue = listenerFilterValue;
                outParam->mBiquadFilterValue = biquadFilterValue;
            }
            next = next->mNext;
            isEnd = next != &manager->mListeners.mNode ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
}

nw::snd::Sound3DEngine::Sound3DEngine()
{
    mPanParam.mSpeakerAngleStereo = 0.7853982f;
    mPanParam.mFrontSpeakerAngle = 0.5235988f;
    mPanParam.mRearSpeakerAngle = 2.0943952f;
    mPanParam.mInitPan = 0.0f;
}

void nw::snd::Sound3DEngine::vf00()
{

}

void nw::snd::internal::Sound3DCalculator::calcPanFromAngle(sead::Vector3f* position, f32* pan, f32* surroundPan, f32 interiorSize, f32 distance, f32 panRange, f32 frontSpeakerAngle, f32 rearSpeakerAngle, f32 initPan)
{
    f32 distanceRate;
    f32 angle;
    f32 panRate;
    f32 surroundRate;
    nw::snd::internal::Sound3DCalculator::calcAngleAndDistance(position, &angle, &distanceRate, distance, interiorSize);
    f32 angle2 = angle;
    if (!(angle2 < -rearSpeakerAngle)) {
        if (angle2 >= -1.5707964f) {
            if (!(angle2 < -frontSpeakerAngle)) {
                if (!(angle2 < frontSpeakerAngle)) {
                    if (angle2 >= 1.5707964f) {
                        if (!(angle2 < rearSpeakerAngle)) {
                            surroundRate = 1.0f;
                            panRate = nw::snd::internal::interpolateLinear(angle2, rearSpeakerAngle, 3.1415927f, surroundRate, 0.0f);
                        } else {
                            panRate = 1.0f;
                            surroundRate = nw::snd::internal::interpolateLinear(angle2, 1.5707964f, rearSpeakerAngle, 0.0f, 1.0f);
                        }
                    } else {
                        panRate = 1.0f;
                        surroundRate = nw::snd::internal::interpolateLinear(angle2, frontSpeakerAngle, 1.5707964f, -1.0f, 0.0f);
                    }
                } else {
                    surroundRate = -1.0f;
                    panRate = nw::snd::internal::interpolateLinear(angle2, -frontSpeakerAngle, frontSpeakerAngle, surroundRate, 1.0f);
                }
            } else {
                panRate = -1.0f;
                surroundRate = nw::snd::internal::interpolateLinear(angle2, -1.5707964f, -frontSpeakerAngle, 0.0f, -1.0f);
            }
        } else {
            panRate = -1.0f;
            surroundRate = nw::snd::internal::interpolateLinear(angle2, -rearSpeakerAngle, -1.5707964f, 1.0f, 0.0f);
        }
    } else {
        panRate = nw::snd::internal::interpolateLinear(angle2, -3.1415927f, -rearSpeakerAngle, 0.0f, -1.0f);
        surroundRate = 1.0f;
    }
    f32 frontCos = cosF(frontSpeakerAngle);
    f32 centerCos = (frontCos + cosF(rearSpeakerAngle)) * 0.5f;
    f32 centerRate = centerCos / (centerCos - cosF(rearSpeakerAngle));
    *pan = panRate * panRange * distanceRate;
    f32 outerRate = distanceRate;
    *surroundPan = surroundRate * panRange * outerRate + centerRate * (1.0f - outerRate) + 1.0f + initPan;
}

void nw::snd::internal::Sound3DCalculator::calcAngleAndDistance(sead::Vector3f* position, f32* angle, f32* distanceRate, f32 distance, f32 interiorSize)
{
    f32 directionY;
    f32 directionZ;
    f32 directionX = 0.0f;
    if (distance == directionX) {
        directionZ = directionX;
        directionY = directionX;
    } else {
        f32 x4 = position->x;
        directionY = directionX;
        f32 positionZ = position->z;
        f32 positionY = directionY;
        f32 length = __builtin_sqrtf(x4 * x4 + positionY * positionY + positionZ * positionZ);
        if (length > interiorSize) {
            f32 scale = interiorSize / length;
            x4 = scale * x4;
            positionZ = scale * positionZ;
        }
        f32 clampedLength = __builtin_sqrtf(x4 * x4 + positionY * positionY + positionZ * positionZ);
        directionX = position->x * clampedLength / distance;
        directionZ = position->z * clampedLength / distance;
    }
    *angle = atan2F(directionX, -directionZ);
    *distanceRate = __builtin_sqrtf(directionX * directionX + directionY * directionY + directionZ * directionZ) / interiorSize;
}

void nw::snd::internal::Sound3DCalculator::calcBiquadFilterValue(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, f32* biquadFilterValue, f32 distance)
{
    f32 maxVolumeDistance = listener->mMaxVolumeDistance;
    f32 filterValue = 0.0f;
    f32 maxBiquadFilterValue = listener->mMaxBiquadFilterValue;
    if (distance > maxVolumeDistance) {
        filterValue = (distance - maxVolumeDistance) / listener->mUnitDistance * listener->mUnitBiquadFilterValue;
        if (filterValue > maxBiquadFilterValue) filterValue = maxBiquadFilterValue;
    }
    *biquadFilterValue = filterValue;
}

void nw::snd::internal::Sound3DCalculator::calcVolumeAndPriority(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, f32* volume, f32 distance, s32* priority)
{
    f32 maxVolumeDistance = listener->mMaxVolumeDistance;
    f32 decayRatio = param->mDecayRatio;
    f32 volumeRate = 1.0f;
    f32 unitDistance = listener->mUnitDistance;
    u8 decayCurve = param->mDecayCurve;
    s32 maxPriorityReduction = manager->mMaxPriorityReduction;
    if (distance > maxVolumeDistance) {
        if (decayCurve == 1) {
            volumeRate = powF(decayRatio, (distance - maxVolumeDistance) / unitDistance);
        } else if (decayCurve == 2) {
            volumeRate = 1.0f - (distance - maxVolumeDistance) / unitDistance * (1.0f - decayRatio);
            if (volumeRate < 0.0f) volumeRate = 0.0f;
        }
    }
    *volume = volumeRate;
    *priority = -toInt((1.0f - volumeRate) * (f32)maxPriorityReduction);
}

void nw::snd::internal::Sound3DCalculator::calcPan(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, nw::snd::internal::CalcPanParam* panParam, f32* pan, f32* surroundPan)
{
    sead::Vector3f localPosition;
    nn::math::VEC3Transform(&localPosition, &listener->mMatrix, &param->mPosition);
    f32 localX = localPosition.x;
    f32 localY = localPosition.y;
    f32 localZ = localPosition.z;
    nw::snd::internal::Sound3DCalculator::calcPanFromAngle(&localPosition, pan, surroundPan, listener->mInteriorSize, __builtin_sqrtf(localX * localX + localY * localY + localZ * localZ), manager->mPanRange, panParam->mFrontSpeakerAngle, panParam->mRearSpeakerAngle, panParam->mInitPan);
}

void nw::snd::internal::Sound3DCalculator::calcPitch(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, sead::Vector3f* direction, f32 distance, f32* pitch)
{
    f32 listenerSpeed;
    f32 sourceSpeed;
    f32 directionX = direction->x;
    f32 directionY = direction->y;
    f32 x3 = direction->z;
    f32 sonicVelocity = manager->mSonicVelocity;
    f32 pitchRatio = 0.0f;
    if (sonicVelocity == pitchRatio) {
        *pitch = 1.0f;
        return;
    }
    f32 x5 = pitchRatio;
    if (distance > x5) {
        f32 x6 = 1.0f / distance;
        directionX *= x6;
        directionY *= x6;
        x3 *= x6;
    }
    f32 x7 = (f32)(u32)param->mDopplerFactor * 0.03125f;
    if (!(distance > x5)) {
        f32 velocityX = param->mVelocity.x;
        f32 velocityY = param->mVelocity.y;
        f32 velocityZ = param->mVelocity.z;
        f32 listenerVelocityX = listener->mVelocity.x;
        f32 listenerVelocityZ = listener->mVelocity.z;
        f32 listenerVelocityY = listener->mVelocity.y;
        sourceSpeed = -__builtin_sqrtf(velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ);
        listenerSpeed = __builtin_sqrtf(listenerVelocityX * listenerVelocityX + listenerVelocityY * listenerVelocityY + listenerVelocityZ * listenerVelocityZ);
    } else {
        sourceSpeed = -(x3 * param->mVelocity.z + (directionX * param->mVelocity.x + directionY * param->mVelocity.y));
        listenerSpeed = -(directionX * listener->mVelocity.x + directionY * listener->mVelocity.y + x3 * listener->mVelocity.z);
    }
    f32 scaledSourceSpeed = sourceSpeed * x7;
    f32 scaledListenerSpeed = listenerSpeed * x7;
    if (!(scaledListenerSpeed > sonicVelocity)) pitchRatio = scaledSourceSpeed >= sonicVelocity ? 65535.0f : (sonicVelocity - scaledListenerSpeed) / (sonicVelocity - scaledSourceSpeed);
    *pitch = pitchRatio;
}
