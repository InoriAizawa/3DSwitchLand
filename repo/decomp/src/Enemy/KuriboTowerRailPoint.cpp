#include "Enemy/KuriboTower.hpp"
#include "Enemy/RailPointList.hpp"
#include "Enemy/RailPointQueue.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

sead::Vector3f* KuriboTower::getRailPoint()
{
    return mRailPoints->getCurrentPoint();
}

sead::Vector3f* RailPointList::getCurrentPoint()
{
    sead::Vector3f* point;
    if (mIsReturn) {
        point = &mReturnPos;
    } else {
        RailPointQueue* points = mQueue;
        s32 pointIndex = mPointIndex;
        if ((u32)points->mNum <= (u32)pointIndex) {
            point = NULL;
        } else {
            s32 capacity = points->mCapacity;
            sead::Vector3f* buffer = points->mPoints;
            s32 bufferIndex = pointIndex + points->mFirst;
            if (capacity <= bufferIndex) bufferIndex -= capacity;
            point = &buffer[bufferIndex];
        }
    }
    return point;
}
