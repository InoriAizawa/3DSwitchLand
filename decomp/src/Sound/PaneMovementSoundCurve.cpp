#include "Sound/PaneMovementSoundCurve.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Layout/PaneMovementSoundCurve.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Types.hpp"

f32 PaneMovementSoundCurve::calc(f32 value)
{
    f32 inMin = mInMin;
    f32 outMin = mOutMin;
    f32 outMax = mOutMax;
    f32 inRange = mInMax - inMin;
    f32 absInRange = inRange;
    if (!(inRange > 0.0f)) absInRange = -absInRange;
    if (absInRange < 0.001f) return value <= inMin ? outMin : outMax;
    f32 rate = (value - inMin) / inRange;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    return (1.0f - rate) * outMin + outMax * rate;
}

void al::normalize(sead::Matrix34f* mtx)
{
    sead::Vector3f xDir;
    sead::Vector3f yDir;
    sead::Vector3f zDir;
    f32 xDirY = mtx->m[1][0];
    f32 xDirZ = mtx->m[2][0];
    xDir.x = mtx->m[0][0];
    xDir.y = xDirY;
    xDir.z = xDirZ;
    f32 yDirY = mtx->m[1][1];
    f32 yDirZ = mtx->m[2][1];
    yDir.x = mtx->m[0][1];
    yDir.y = yDirY;
    yDir.z = yDirZ;
    f32 zDirY = mtx->m[1][2];
    f32 zDirZ = mtx->m[2][2];
    zDir.x = mtx->m[0][2];
    zDir.y = zDirY;
    zDir.z = zDirZ;
    xDir.normalize();
    yDir.normalize();
    zDir.normalize();
    mtx->m[0][0] = xDir.x;
    mtx->m[1][0] = xDir.y;
    mtx->m[2][0] = xDir.z;
    mtx->m[0][1] = yDir.x;
    mtx->m[1][1] = yDir.y;
    mtx->m[2][1] = yDir.z;
    mtx->m[0][2] = zDir.x;
    mtx->m[1][2] = zDir.y;
    mtx->m[2][2] = zDir.z;
}
