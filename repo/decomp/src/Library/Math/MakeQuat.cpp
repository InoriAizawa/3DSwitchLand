#include "Library/Math/MakeQuat.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Effect/EffectKeeperFind.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

void al::EffectKeeper::startClipped()
{
    for (s32 i = 0; mEffectNum > i; i++) {
        mEffects[i]->setClipped(true);
    }
}

void al::HitSensorKeeper::invalidateBySystem()
{
    for (s32 i = 0; mSensorNum > i; i++) {
        mSensors[i]->invalidateBySystem();
    }
}

void makeQuat(sead::Quatf* out, sead::Matrix34f* matrix)
{
    f32 quatW;
    f32 quatX;
    f32 quatY;
    f32 quatZ;
    f32 m00 = matrix->m[0][0];
    f32 m11 = matrix->m[1][1];
    f32 m22 = matrix->m[2][2];
    f32 m21 = matrix->m[2][1];
    f32 m12 = matrix->m[1][2];
    f32 m02 = matrix->m[0][2];
    f32 m20 = matrix->m[2][0];
    f32 m10 = matrix->m[1][0];
    f32 m01 = matrix->m[0][1];
    f32 trace = m00 + m11 + m22;
    if (!(trace > 0.0f)) {
        if (!(m11 > m00)) {
            if (!(m22 > m00)) {
                f32 rootX = __builtin_sqrtf(m00 - (m11 + m22) + 1.0f);
                quatX = rootX * 0.5f;
                if (rootX != 0.0f) rootX = 0.5f / rootX;
                quatW = (m21 - m12) * rootX;
                quatY = (m01 + m10) * rootX;
                quatZ = (m02 + m20) * rootX;
                goto L56;
            }
        } else if (!(m22 > m11)) {
            f32 rootY = __builtin_sqrtf(m11 - (m22 + m00) + 1.0f);
            quatY = rootY * 0.5f;
            if (rootY != 0.0f) rootY = 0.5f / rootY;
            quatZ = (m12 + m21) * rootY;
            quatW = (m02 - m20) * rootY;
            quatX = (m10 + m01) * rootY;
            goto L56;
        }
        f32 rootZ = __builtin_sqrtf(m22 - (m00 + m11) + 1.0f);
        quatZ = rootZ * 0.5f;
        if (rootZ != 0.0f) rootZ = 0.5f / rootZ;
        quatW = (m10 - m01) * rootZ;
        quatX = (m20 + m02) * rootZ;
        quatY = (m21 + m12) * rootZ;
    } else {
        f32 rootW = __builtin_sqrtf(trace + 1.0f);
        f32 halfInvRoot = 0.5f / rootW;
        quatW = rootW * 0.5f;
        quatX = (m21 - m12) * halfInvRoot;
        quatY = (m02 - m20) * halfInvRoot;
        quatZ = (m10 - m01) * halfInvRoot;
    }
L56:;
    out->w = quatW;
    out->x = quatX;
    out->y = quatY;
    out->z = quatZ;
}
