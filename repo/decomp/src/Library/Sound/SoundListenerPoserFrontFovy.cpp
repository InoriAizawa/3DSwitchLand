#include "Library/Sound/SoundListenerPoserFrontFovy.hpp"

#include "Library/Sound/SoundListenerFovyRate.hpp"
#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "Library/Sound/SoundListenerPoserFront.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern al::SoundListenerFovyRate sSoundListenerFovyRates[3];

void al::SoundListenerPoserFrontFovy::calcPose(sead::Matrix34f* matrix, sead::Vector3f* center, al::SoundListenerTarget* target)
{
    al::SoundListenerFovyRate* upperRate;
    f32 distanceRate;
    f32 fovy = target->getCameraFovyDegree();
    if (mFovyDegree != fovy) {
        al::SoundListenerFovyRate* lowerRate = NULL;
        if (fovy <= 20.0f) {
            upperRate = &sSoundListenerFovyRates[0];
        } else {
            lowerRate = &sSoundListenerFovyRates[0];
            al::SoundListenerFovyRate* rates = lowerRate;
            if (fovy <= 30.0f) {
                upperRate = (al::SoundListenerFovyRate*)((u8*)rates + 0x8);
            } else {
                lowerRate = (al::SoundListenerFovyRate*)((u8*)rates + 0x8);
                if (fovy > 45.0f) {
                    lowerRate = (al::SoundListenerFovyRate*)((u8*)rates + 0x10);
                    goto L3C;
                }
                upperRate = (al::SoundListenerFovyRate*)((u8*)rates + 0x10);
            }
        }
        if (upperRate) {
            if (!lowerRate) {
                distanceRate = upperRate->mDistanceRate;
                goto L32;
            }
            f32 fovyDegree = lowerRate->mFovyDegree;
            f32 lowerDistanceRate = lowerRate->mDistanceRate;
            distanceRate = lowerDistanceRate + (fovy - fovyDegree) / (upperRate->mFovyDegree - fovyDegree) * (upperRate->mDistanceRate - lowerDistanceRate);
            goto L32;
        }
    L3C:;
        distanceRate = lowerRate->mDistanceRate;
    L32:;
        mDistanceRate = distanceRate;
        mFovyDegree = fovy;
    }
    al::SoundListenerPoserFront::calcPose(matrix, center, target);
}

al::SoundListenerPoserFrontFovy::SoundListenerPoserFrontFovy(const sead::SafeString& name)
    : al::SoundListenerPoserFront(name)
{
    mFovyDegree = 0.0f;
}
