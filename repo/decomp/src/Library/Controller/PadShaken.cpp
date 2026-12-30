#include "Library/Controller/PadShaken.hpp"

#include "Library/Input/PadAcceleration.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::isPadShaken(s32 port, f32 threshold)
{
    sead::Vector3f* acceleration = al::getPadAcceleration(port);
    f32 accelX = acceleration->x;
    f32 accelY = acceleration->y;
    f32 accelZ = acceleration->z;
    f32 difference = 1.0f - __builtin_sqrtf(accelX * accelX + accelY * accelY + accelZ * accelZ);
    if (!(difference > 0.0f)) difference = -difference;
    return difference > threshold ? 1 : 0;
}
