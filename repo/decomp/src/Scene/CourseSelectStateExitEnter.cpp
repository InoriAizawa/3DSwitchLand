#include "Scene/CourseSelectStateExitEnter.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvEnterCourse.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvEnterDokan.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvEnterMysteryBox.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvRunToWorld.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Scene/CourseSelectStateExit.hpp"

void CourseSelectStateExit::setEnterCourse()
{
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateExitNrvEnterCourse);
}

void CourseSelectStateExit::setEnterMysteryBox()
{
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateExitNrvEnterMysteryBox);
}

void CourseSelectStateExit::setEnterDokan()
{
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateExitNrvEnterDokan);
}

void CourseSelectStateExit::setRunToWorld()
{
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateExitNrvRunToWorld);
}
