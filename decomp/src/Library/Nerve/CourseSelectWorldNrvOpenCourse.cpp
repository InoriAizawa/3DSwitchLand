#include "Library/Nerve/CourseSelectWorldNrvOpenCourse.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectCourseNrvBoardEnd.hpp"
#include "Library/Nerve/CourseSelectCourseNrvOpen.hpp"
#include "Library/Nerve/CourseSelectCourseNrvWait.hpp"
#include "Library/Nerve/CourseSelectWorldNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseSelectCourse::startOpen()
{
    if (!mCollectCoinBoard) return;
    al::setNerve((al::LiveActor*)this, &sCourseSelectCourseNrvOpen);
}

bool CourseSelectCourse::isWait()
{
    return al::isNerve((al::LiveActor*)this, &sCourseSelectCourseNrvWait);
}

void CourseSelectWorldNrvOpenCourse::execute(al::NerveKeeper* a1)
{
    CourseSelectWorld* host = (CourseSelectWorld*)a1->mHost;
    bool v = al::isFirstStep(host);
    if (v) {
        s32 courseIndex = host->mCourseIndex;
        (host->mCourses.at(courseIndex))->startOpen();
    }
    for (s32 i = 0; host->mCourses.mPtrNum > i; i++) {
        if ((u32)host->mCourses.mPtrNum > (u32)i) {
            CourseSelectCourse* p = host->mCourses.unsafeAt(i);
            if (p) p->update();
        }
    }
    s32 courseIndex2 = host->mCourseIndex;
    bool v7 = (host->mCourses.at(courseIndex2))->isWait();
    if (!v7) return;
    al::setNerve(host, &sCourseSelectWorldNrvWait);
}
