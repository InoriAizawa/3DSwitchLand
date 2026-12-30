#include "Library/Rail/RailClippingInfo.hpp"

#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Rail/Rail.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::calcRailClippingInfo(sead::Vector3f* center, f32* radius, al::LiveActor* actor, f32 interval, f32 clippingRadius)
{
    sead::Vector3f otherPointPos;
    sead::Vector3f endPos;
    sead::Vector3f startPos;
    sead::Vector3f pointPos;
    f32 railLength = actor->mRailKeeper->mRail->getTotalLength();
    s32 pointNum = toInt(railLength / interval);
    actor->mRailKeeper->mRail->calcPos(&startPos, 0.0f);
    actor->mRailKeeper->mRail->calcPos(&endPos, railLength);
    f32 x9 = startPos.x;
    f32 x10 = endPos.x;
    s32 i = 1;
    f32 minX = x9;
    f32 maxY = startPos.y;
    f32 y2 = endPos.y;
    if (!(x9 < x10)) minX = x10;
    f32 z = endPos.z;
    f32 maxZ = startPos.z;
    f32 minY = maxY < y2 ? maxY : y2;
    f32 minZ = z;
    f32 x14 = x9;
    if (maxZ < z) minZ = maxZ;
    f32 x15 = maxY;
    if (!(x14 > x10)) x9 = x10;
    f32 maxX = x9;
    f32 x17 = maxZ;
    if (!(x15 > y2)) maxY = y2;
    if (!(x17 > z)) maxZ = z;
    if (pointNum > 1) {
        do {
            actor->mRailKeeper->mRail->calcPos(&pointPos, (f32)i * interval);
            f32 x22 = pointPos.x;
            i++;
            f32 y3 = pointPos.y;
            if (minX > x22) minX = x22;
            f32 z3 = pointPos.z;
            if (minY > y3) minY = y3;
            f32 x23 = maxX;
            if (minZ > z3) minZ = z3;
            f32 x24 = maxY;
            if (!(x23 > x22)) maxX = x22;
            f32 x25 = maxZ;
            if (!(x24 > y3)) maxY = y3;
            if (!(x25 > z3)) maxZ = z3;
        } while (i < pointNum);
    }
    s32 j = 0;
    center->z = (minZ + maxZ) * 0.5f;
    center->x = (minX + maxX) * 0.5f;
    center->y = (minY + maxY) * 0.5f;
    *radius = 0.0f;
    if (pointNum > 0) {
        do {
            actor->mRailKeeper->mRail->calcPos(&otherPointPos, (f32)j * interval);
            f32 x30 = otherPointPos.x - center->x;
            f32 x31 = otherPointPos.y - center->y;
            j++;
            f32 x32 = otherPointPos.z - center->z;
            f32 distance = __builtin_sqrtf(x30 * x30 + x31 * x31 + x32 * x32);
            f32 radius2 = *radius;
            if (!(distance > radius2)) distance = radius2;
            *radius = distance;
        } while (j < pointNum);
    }
    f32 x34 = endPos.x - center->x;
    f32 x35 = endPos.y - center->y;
    f32 x36 = endPos.z - center->z;
    f32 endDistance = __builtin_sqrtf(x34 * x34 + x35 * x35 + x36 * x36);
    f32 radius3 = *radius;
    if (!(radius3 < endDistance)) endDistance = radius3;
    *radius = endDistance + clippingRadius;
}
