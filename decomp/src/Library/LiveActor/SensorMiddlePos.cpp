#include "Library/LiveActor/SensorMiddlePos.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

void al::calcPosBetweenSensors(sead::Vector3f* out, al::HitSensor* sensor1, al::HitSensor* sensor2, f32 offset)
{
    sead::Vector3f dir;
    f32 y;
    f32 z;
    dir = sensor2->mPosition;
    dir.setSub(dir, sensor1->mPosition);
    if (al::isNearZero(dir, 0.001f)) {
        y = sensor1->mPosition.y;
        z = sensor1->mPosition.z;
        out->x = sensor1->mPosition.x;
        out->y = y;
        out->z = z;
        return;
    }
    al::normalize(&dir);
    f32 diffX = sensor1->mPosition.x - sensor2->mPosition.x;
    f32 diffY = sensor1->mPosition.y - sensor2->mPosition.y;
    f32 diffZ = sensor1->mPosition.z - sensor2->mPosition.z;
    f32 otherRadius = sensor2->mRadius;
    f32 selfRadius = sensor1->mRadius;
    *out = dir;
    out->setMul(*out, sensor1->mRadius + ((__builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ) - (selfRadius + otherRadius)) * 0.5f + offset));
    out->setAdd(*out, sensor1->mPosition);
}
