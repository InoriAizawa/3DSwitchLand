#include "Library/Math/ParallelDirection.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::isMsgKillerAttack(u32 msg)
{
    return (s32)msg == 0x26 ? 1 : 0;
}

bool al::isSensorEnemyBody(al::HitSensor* sensor)
{
    return sensor->mType == cHitSensorType_EnemyBody ? 1 : 0;
}

bool al::isParallelDirection(const sead::Vector3f& dirA, const sead::Vector3f& dirB, f32 tolerance)
{
    s32 isParallel;
    f32 y = dirA.y;
    f32 z = dirB.z;
    f32 z2 = dirA.z;
    f32 y2 = dirB.y;
    f32 crossX = y * z - z2 * y2;
    if (!(crossX > 0.0f)) crossX = -crossX;
    if (!(crossX > tolerance)) {
        f32 x2 = dirB.x;
        f32 x3 = dirA.x;
        f32 crossY = z2 * x2 - x3 * z;
        if (!(crossY > 0.0f)) crossY = -crossY;
        if (!(crossY > tolerance)) {
            f32 crossZ = x3 * y2 - y * x2;
            if (!(crossZ > 0.0f)) crossZ = -crossZ;
            if (!(crossZ > tolerance)) {
                isParallel = 1;
                return isParallel;
            }
        }
    }
    isParallel = 0;
    return isParallel;
}
