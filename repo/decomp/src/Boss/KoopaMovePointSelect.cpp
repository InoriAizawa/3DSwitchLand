#include "Boss/KoopaMovePointSelect.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParabolicPath.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

bool KoopaMovePointKeeper::selectNextPoint(s32 areaId, s32 kind)
{
    sead::PtrArrayImpl* points = mPoints;
    s32 pointIndex = mPointIndex;
    s32 ptrNum = points->mPtrNum;
    for (s32 i = 0; ptrNum - 1 > i; i++) {
        s32 nextIndex = (pointIndex + 1) % ptrNum;
        pointIndex = nextIndex;
        void* point = (u32)ptrNum > (u32)nextIndex ? points->mPtrs[nextIndex] : NULL;
        if (field<u8>(point, 0x70) != 0 && (areaId == -2 || field<s32>(point, 0x60) == areaId) && (kind == -2 || field<s32>(point, 0x64) == kind)) {
            mPointIndex = pointIndex;
            sead::Quatf* hostQuat = &al::getQuat(mHost);
            mStartQuat.x = hostQuat->x;
            mStartQuat.y = hostQuat->y;
            mStartQuat.z = hostQuat->z;
            mStartQuat.w = hostQuat->w;
            sead::Vector3f* hostTrans = &al::getTrans(mHost);
            mStartTrans.x = hostTrans->x;
            mStartTrans.y = hostTrans->y;
            mStartTrans.z = hostTrans->z;
            sead::PtrArrayImpl* points2 = mPoints;
            sead::Quatf* pointQuat = &al::getQuat((u32)points2->mPtrNum > (u32)pointIndex ? (al::LiveActor*)points2->mPtrs[pointIndex] : NULL);
            mEndQuat.x = pointQuat->x;
            mEndQuat.y = pointQuat->y;
            mEndQuat.z = pointQuat->z;
            mEndQuat.w = pointQuat->w;
            sead::PtrArrayImpl* points3 = mPoints;
            sead::Vector3f* pointTrans = &al::getTrans((u32)points3->mPtrNum > (u32)pointIndex ? (al::LiveActor*)points3->mPtrs[pointIndex] : NULL);
            mEndTrans.x = pointTrans->x;
            mEndTrans.y = pointTrans->y;
            mEndTrans.z = pointTrans->z;
            mPath->initFromUpVectorAddHeight(mStartTrans, mEndTrans, sead::Vector3f::ey, 400.0f);
            return true;
        }
    }
    return false;
}

void Koopa::invalidateMovePoint(s32 index)
{
    sead::PtrArrayImpl* points = mMovePointKeeper->mPoints;
    field<u8>((u32)points->mPtrNum > (u32)index ? points->mPtrs[index] : NULL, 0x70) = 0;
}
