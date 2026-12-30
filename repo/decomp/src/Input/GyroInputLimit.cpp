#include "Input/GyroInput.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVectorX.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void GyroInput::limitDirection(sead::Vector3f* dir, f32 minYaw, f32 maxYaw, f32 minPitch, f32 maxPitch)
{
    s32 b48[7];
    f32 y;
    f32 x = dir->x;
    f32 z = dir->z;
    field<f32>(b48, 0x0) = x;
    field<f32>(b48, 0x4) = 0.0f;
    field<f32>(b48, 0x8) = z;
    f32 x2 = x * sead::Vector3f::ez.x + 0.0f * sead::Vector3f::ez.y + z * sead::Vector3f::ez.z;
    crossProduct((sead::Vector3f*)((s32)b48 + 0xC), (sead::Vector3f*)b48, &sead::Vector3f::ez);
    f32 x7 = field<f32>(b48, 0xC);
    f32 x8 = field<f32>(b48, 0x10);
    f32 x9 = field<f32>(b48, 0x14);
    f32 yaw = atan2F(__builtin_sqrtf(x7 * x7 + x8 * x8 + x9 * x9), x2) * 57.295776f;
    f32 x14 = field<f32>(b48, 0x0);
    if (x14 < 0.0f) yaw = -yaw;
    if (yaw < minYaw) {
        yaw = minYaw;
    } else if (yaw > maxYaw) {
        yaw = maxYaw;
    }
    y = dir->y;
    f32 x15 = x14 * dir->x + field<f32>(b48, 0x4) * y + field<f32>(b48, 0x8) * dir->z;
    crossProduct((sead::Vector3f*)((s32)b48 + 0xC), (sead::Vector3f*)b48, dir);
    f32 x20 = field<f32>(b48, 0xC);
    f32 x21 = field<f32>(b48, 0x10);
    f32 x22 = field<f32>(b48, 0x14);
    f32 pitch = atan2F(__builtin_sqrtf(x20 * x20 + x21 * x21 + x22 * x22), x15) * 57.295776f;
    if (y < 0.0f) pitch = -pitch;
    if (pitch < minPitch) {
        pitch = minPitch;
    } else if (pitch > maxPitch) {
        pitch = maxPitch;
    }
    *dir = *&sead::Vector3f::ez;
    al::rotateVectorDegreeX(dir, -pitch);
    al::rotateVectorDegreeY(dir, yaw);
    al::normalizeOrDirZ(dir);
    setFrontDir(*dir);
}
