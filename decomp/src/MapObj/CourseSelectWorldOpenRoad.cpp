#include "MapObj/CourseSelectWorldOpenRoad.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Nerve/CourseRoadNrvOpen.hpp"
#include "Library/Nerve/CourseRoadNrvWait.hpp"
#include "Library/Nerve/CourseSelectWorldNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/CourseRoad.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseRoad::startOpen()
{
    al::setNerve(this, &sCourseRoadNrvOpen);
}

bool CourseRoad::isWait()
{
    return al::isNerve(this, &sCourseRoadNrvWait);
}

void CourseSelectWorldNrvOpenRoad::execute(al::NerveKeeper* a1)
{
    CourseSelectWorld* host = (CourseSelectWorld*)a1->mHost;
    s32 v = host->mCourseIndex + 1;
    void* p = (u32)host->mRoads.mPtrNum > (u32)v ? host->mRoads.mPtrs[v] : NULL;
    bool v2 = al::isFirstStep(host);
    if (v2) ((CourseRoad*)p)->startOpen();
    for (s32 i = 0; host->mCourses.mPtrNum > i; i++) {
        if ((u32)host->mCourses.mPtrNum > (u32)i) {
            CourseSelectCourse* p2 = host->mCourses.unsafeAt(i);
            if (p2) p2->update();
        }
    }
    bool v8 = ((CourseRoad*)p)->isWait();
    if (!v8) return;
    al::setNerve(host, &sCourseSelectWorldNrvWait);
}
