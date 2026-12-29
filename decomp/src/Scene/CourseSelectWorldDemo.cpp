#include "Item/ItemAppear.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "MapObj/CourseSelectWorldOpenRoad.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseSelectWorld::startStretchPath()
{
    s32 v = mCourseIndex + 1;
    if ((u32)mRoads.mPtrNum <= (u32)v || !mRoads.mPtrs[v]) return;
    al::setNerve(this, &sCourseSelectWorldNrvOpenRoad);
}
