#include "Library/Math/QuatLocalAxis.hpp"

#include "Math/Vector.hpp"
#include "Types.hpp"

void al::calcQuatLocalAxis(sead::Vector3f* dir, const sead::Quatf& quat, s32 axis)
{
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    if (axis == 0) {
        x = quat.x;
        y = quat.y;
        z = quat.z;
        w = quat.w;
        dir->x = 1.0f - 2.0f * (y * y) - 2.0f * (z * z);
        dir->y = x * y * 2.0f + 2.0f * (w * z);
        dir->z = x * z * 2.0f - 2.0f * (w * y);
        return;
    }
    if (axis == 1) {
        f32 x2 = quat.x;
        f32 y2 = quat.y;
        f32 z2 = quat.z;
        f32 w2 = quat.w;
        dir->x = x2 * y2 * 2.0f - 2.0f * (w2 * z2);
        dir->y = 1.0f - 2.0f * (x2 * x2) - 2.0f * (z2 * z2);
        dir->z = y2 * z2 * 2.0f + 2.0f * (w2 * x2);
        return;
    }
    if (axis == 2) {
        f32 x3 = quat.x;
        f32 z3 = quat.z;
        f32 y3 = quat.y;
        f32 w3 = quat.w;
        dir->x = x3 * z3 * 2.0f + 2.0f * (w3 * y3);
        dir->y = y3 * z3 * 2.0f - 2.0f * (w3 * x3);
        dir->z = 1.0f - 2.0f * (x3 * x3) - 2.0f * (y3 * y3);
    }
}
