#include "Library/Collision/CollisionPartsFilterActor.hpp"

#include "Enemy/BombHei.hpp"
#include "Enemy/HitSensor.hpp"
#include "Types.hpp"

bool al::CollisionPartsFilterActor::isInvalidParts(al::CollisionParts* parts)
{
    al::HitSensor* connectedSensor = parts->mConnectedSensor;
    if (connectedSensor) connectedSensor = connectedSensor->mParentActor == mActor ? (al::HitSensor*)1 : NULL;
    return (s32)connectedSensor;
}
