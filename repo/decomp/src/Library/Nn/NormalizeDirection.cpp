#include "Library/Nn/NormalizeDirection.hpp"

#include "Library/Nn/Direction.hpp"
#include "Types.hpp"

// Makes the three axes one long and at right angles to each other, again and again until they are nearly so.
void nn::hid::normalizeDirection(nn::hid::Direction* direction, f32 threshold)
{
    f32 lengthY;
    f32 lengthZ;
    f32 lengthX;
    do {
        f32 x = direction->x.x;
        f32 y = direction->x.y;
        f32 z = direction->x.z;
        f32 x2 = 1.0f / __builtin_sqrtf(x * x + y * y + z * z);
        direction->x.x = x * x2;
        direction->x.y = y * x2;
        direction->x.z = z * x2;
        direction->x = direction->x;
        f32 x3 = direction->y.x;
        f32 y2 = direction->y.y;
        f32 z2 = direction->y.z;
        f32 x4 = 1.0f / __builtin_sqrtf(x3 * x3 + y2 * y2 + z2 * z2);
        direction->y.x = x3 * x4;
        direction->y.y = y2 * x4;
        direction->y.z = z2 * x4;
        direction->y = direction->y;
        f32 x5 = direction->z.x;
        f32 y3 = direction->z.y;
        f32 z3 = direction->z.z;
        f32 x6 = 1.0f / __builtin_sqrtf(x5 * x5 + y3 * y3 + z3 * z3);
        direction->z.x = x5 * x6;
        direction->z.y = y3 * x6;
        direction->z.z = z3 * x6;
        direction->z = direction->z;
        f32 z4 = direction->z.z;
        f32 z5 = direction->y.z;
        f32 y4 = direction->z.y;
        f32 x7 = direction->z.x;
        f32 x8 = direction->y.x;
        f32 z6 = direction->x.z;
        f32 y5 = direction->x.y;
        f32 y6 = direction->y.y;
        f32 x9 = direction->x.x;
        f32 x10 = z5 * x7 - x8 * z4;
        f32 x11 = y6 * z4 - z5 * y4;
        f32 x12 = x8 * y4 - y6 * x7;
        f32 x13 = y4 * z6 - z4 * y5;
        f32 x14 = z4 * x9 - x7 * z6;
        f32 x15 = x7 * y5 - y4 * x9;
        f32 x16 = y5 * z5 - z6 * y6;
        f32 x17 = z6 * x8 - x9 * z5;
        f32 x18 = x9 * y6 - y5 * x8;
        lengthX = __builtin_sqrtf(x11 * x11 + x10 * x10 + x12 * x12);
        f32 x20 = 1.0f / lengthX;
        direction->x.x = (x9 + x20 * x11) * 0.5f;
        direction->x.y = (y5 + x20 * x10) * 0.5f;
        direction->x.z = (z6 + x20 * x12) * 0.5f;
        lengthY = __builtin_sqrtf(x13 * x13 + x14 * x14 + x15 * x15);
        f32 x22 = 1.0f / lengthY;
        direction->y.x = (x8 + x22 * x13) * 0.5f;
        direction->y.y = (y6 + x22 * x14) * 0.5f;
        direction->y.z = (z5 + x22 * x15) * 0.5f;
        lengthZ = __builtin_sqrtf(x16 * x16 + x17 * x17 + x18 * x18);
        f32 x24 = 1.0f / lengthZ;
        direction->z.x = (x7 + x24 * x16) * 0.5f;
        direction->z.y = (y4 + x24 * x17) * 0.5f;
        direction->z.z = (z4 + x24 * x18) * 0.5f;
    } while (lengthX + lengthY + lengthZ < threshold);
}
