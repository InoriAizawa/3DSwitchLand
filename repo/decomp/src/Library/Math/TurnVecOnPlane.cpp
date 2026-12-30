#include "Library/Math/TurnVecOnPlane.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::turnVecToVecCosOnPlane(sead::Vector3f* vec, const sead::Vector3f& target, const sead::Vector3f& planeNormal, f32 cosLimit)
{
    sead::Vector3f targetOnPlane;
    sead::Vector3f vecOnPlane;
    f32 y;
    bool isTurned;
    targetOnPlane.setMulAdd(-(planeNormal.z * target.z + (planeNormal.x * target.x + planeNormal.y * target.y)), planeNormal, target);
    al::normalizeOrZero(&targetOnPlane);
    vecOnPlane.setMulAdd(-(planeNormal.z * vec->z + (planeNormal.x * vec->x + planeNormal.y * vec->y)), planeNormal, *vec);
    al::normalizeOrZero(&vecOnPlane);
    f32 vecX = vecOnPlane.x;
    f32 vecZ = vecOnPlane.z;
    y = vecOnPlane.y;
    if (vecX * vecX + y * y + vecZ * vecZ < 1.0000001e-6f) {
        f32 oppositeX = -targetOnPlane.x;
        f32 oppositeY = -targetOnPlane.y;
        vecOnPlane.z = -targetOnPlane.z;
        vecOnPlane.x = oppositeX;
        vecOnPlane.y = oppositeY;
    }
    f32 targetX = targetOnPlane.x;
    f32 targetY = targetOnPlane.y;
    f32 targetZ = targetOnPlane.z;
    if (targetX * targetX + targetY * targetY + targetZ * targetZ < 1.0000001e-6f) {
        isTurned = false;
    } else {
        if (cosLimit <= -1.0f) {
            vec->x = targetOnPlane.x;
            vec->y = targetY;
            vec->z = targetZ;
            return true;
        }
        isTurned = al::turnVecToVecCos(vec, vecOnPlane, targetOnPlane, planeNormal, cosLimit, 0.02f);
    }
    return isTurned;
}
