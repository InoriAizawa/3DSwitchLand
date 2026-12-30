#include "Library/Collision/CollisionUtil.hpp"

#include "Enemy/BombHei.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"

bool al::getFirstSensorOnArrow(sead::Vector3f* hitPosition, al::HitSensor** sensor, const sead::Vector3f& start, const sead::Vector3f& arrow, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter)
{
    al::Triangle triangle;
    bool isHit = al::getFirstPolyOnArrow(hitPosition, &triangle, start, arrow, partsFilter, triangleFilter);
    if (isHit) {
        *sensor = triangle.mCollisionParts->mConnectedSensor;
        isHit = true;
    }
    return isHit;
}
