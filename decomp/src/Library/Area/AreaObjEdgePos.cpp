#include "Library/Area/AreaObjEdgePos.hpp"

#include "Enemy/GamaguchiKun.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Model/AnimEnd.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::calcNearestAreaObjEdgePos(sead::Vector3f* out, al::AreaObj* areaObj, const sead::Vector3f& pos)
{
    sead::Vector3f edgePos;
    sead::Vector3f relativePos;
    sead::Vector3f offsetSum;
    sead::Vector3f sideUpOffset2;
    sead::Vector3f centerOffset;
    sead::Vector3f centerOffset2;
    sead::Vector3f sideUpOffset;
    sead::Vector3f frontOffset;
    sead::Vector3f sideOffset;
    sead::Vector3f halfUp2;
    sead::Vector3f upOffset;
    sead::Vector3f scale;
    sead::Vector3f halfUp;
    sead::Vector3f center;
    sead::Vector3f edgeOffset;
    sead::Vector3f* nearestOffset;
    s32 isOutside = 0;
    al::tryGetScale(&scale, *areaObj->mPlacementInfo);
    al::tryGetTrans(&center, *areaObj->mPlacementInfo);
    sideOffset.x = areaObj->mBaseMtx.m[0][0];
    sideOffset.y = areaObj->mBaseMtx.m[1][0];
    sideOffset.z = areaObj->mBaseMtx.m[2][0];
    upOffset.x = areaObj->mBaseMtx.m[0][1];
    upOffset.y = areaObj->mBaseMtx.m[1][1];
    upOffset.z = areaObj->mBaseMtx.m[2][1];
    frontOffset.x = areaObj->mBaseMtx.m[0][2];
    frontOffset.y = areaObj->mBaseMtx.m[1][2];
    frontOffset.z = areaObj->mBaseMtx.m[2][2];
    halfUp.setMul(upOffset, 500.0f);
    halfUp2 = halfUp;
    centerOffset.setMul(halfUp2, scale.y);
    centerOffset2 = centerOffset;
    center.setAdd(center, centerOffset2);
    relativePos.setSub(pos, center);
    f32 relativeX = relativePos.x;
    f32 relativeY = relativePos.y;
    f32 relativeZ = relativePos.z;
    f32 sideDot = sideOffset.x * relativeX + sideOffset.y * relativeY + sideOffset.z * relativeZ;
    f32 sideDistance = sideDot;
    sideOffset.setMul(sideOffset, sideDot);
    f32 absSide = sideDistance > 0.0f ? sideDistance : -sideDistance;
    f32 sideLimit = scale.x * 500.0f;
    if (absSide > sideLimit) {
        al::setVecLength(&sideOffset, sideLimit);
        isOutside = 1;
    }
    f32 upDot = upOffset.x * relativeX + upOffset.y * relativeY + upOffset.z * relativeZ;
    f32 upDistance = upDot;
    upOffset.setMul(upOffset, upDot);
    f32 absUp = upDistance > 0.0f ? upDistance : -upDistance;
    f32 upLimit = scale.y * 500.0f;
    if (absUp > upLimit) {
        al::setVecLength(&upOffset, upLimit);
        isOutside = 1;
    }
    f32 frontDot = frontOffset.x * relativeX + frontOffset.y * relativeY + frontOffset.z * relativeZ;
    f32 frontDistance = frontDot;
    frontOffset.setMul(frontOffset, frontDot);
    f32 absFront = frontDistance > 0.0f ? frontDistance : -frontDistance;
    f32 edgeLength = scale.z * 500.0f;
    if (!(absFront > edgeLength)) {
        if (isOutside != 0) goto L9F;
        f32 x45 = upDistance;
        if (!(sideDistance > 0.0f)) sideDistance = -sideDistance;
        f32 x46 = frontDistance;
        if (!(x45 > 0.0f)) upDistance = -upDistance;
        f32 x47 = sideDistance;
        f32 x48 = upDistance;
        if (!(x46 > 0.0f)) frontDistance = -frontDistance;
        if (!(x47 > x48)) {
            if (upDistance > frontDistance) {
                nearestOffset = &upOffset;
                edgeLength = scale.y * 500.0f;
                goto L9E;
            }
        } else if (sideDistance > frontDistance) {
            al::setVecLength(&sideOffset, scale.x * 500.0f);
            goto L9F;
        }
    }
    nearestOffset = &frontOffset;
L9E:;
    al::setVecLength(nearestOffset, edgeLength);
L9F:;
    sideUpOffset.setAdd(sideOffset, upOffset);
    f32 y2 = sideUpOffset.y;
    f32 z2 = sideUpOffset.z;
    sideUpOffset2.x = sideUpOffset.x;
    sideUpOffset2.y = y2;
    sideUpOffset2.z = z2;
    offsetSum.setAdd(sideUpOffset2, frontOffset);
    f32 y3 = offsetSum.y;
    f32 z3 = offsetSum.z;
    edgeOffset.x = offsetSum.x;
    edgeOffset.y = y3;
    edgeOffset.z = z3;
    edgePos.setAdd(edgeOffset, center);
    f32 edgeY = edgePos.y;
    f32 edgeZ = edgePos.z;
    out->x = edgePos.x;
    out->y = edgeY;
    out->z = edgeZ;
}
