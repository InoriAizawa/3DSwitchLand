#include "Library/Area/AreaShape.hpp"

#include "Library/Area/AreaShapeTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::calcMtxLocalTrans(sead::Vector3f* localTrans, const sead::Matrix34f& mtx, const sead::Vector3f& trans)
{
    f32 x = trans.x - mtx.m[0][3];
    f32 x2 = trans.y - mtx.m[1][3];
    f32 x3 = trans.z - mtx.m[2][3];
    localTrans->x = x * mtx.m[0][0] + x2 * mtx.m[1][0] + x3 * mtx.m[2][0];
    localTrans->y = x * mtx.m[0][1] + x2 * mtx.m[1][1] + x3 * mtx.m[2][1];
    localTrans->z = x * mtx.m[0][2] + x2 * mtx.m[1][2] + x3 * mtx.m[2][2];
}

bool al::AreaShape::calcLocalPos(sead::Vector3f* localPos, const sead::Vector3f& worldPos)
{
    if (al::isNearZero(mScale.x, 0.001f) || al::isNearZero(mScale.y, 0.001f) || al::isNearZero(mScale.z, 0.001f)) return false;
    if (!mBaseMtx) *localPos = worldPos;
    al::calcMtxLocalTrans(localPos, *mBaseMtx, worldPos);
    divideComponents(localPos, localPos, &mScale);
    return true;
}

al::AreaShape::AreaShape()
{
    mBaseMtx = NULL;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
}

void divideComponents(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b)
{
    f32 x = a->y / b->y;
    f32 x2 = a->z / b->z;
    out->x = a->x / b->x;
    out->y = x;
    out->z = x2;
}
