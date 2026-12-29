#include "Layout/CourseClearParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CourseClear.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseClearNrvAppear.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/LastWorldSecondHalf.hpp"
#include "Types.hpp"

void CourseClear::appear()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sCourseClearNrvAppear);
}

void CourseClearNrvAppear::execute(al::NerveKeeper* a1)
{
    ((CourseClear*)a1->mHost)->exeAppear();
}

CourseClear::CourseClear(const al::LayoutInitInfo& info, const CourseId& courseId)
    : al::LayoutActor("\203\122\201\133\203\130\203\116\203\212\203\101" /* コースクリア */)
{
    mAppearEffectName = NULL;
    mIsLastCourse = false;
    al::initLayoutActor(this, info, "HeadCourseClear", NULL);
    if (courseId.mCourseIndex == 7 && isLastWorldSecondHalf(courseId.mWorldIndex)) mIsLastCourse = true;
    initNerve(&sCourseClearNrvAppear, 0);
}
