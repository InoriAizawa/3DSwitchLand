#include "Layout/CourseSelectFrameOtherCourse.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CounterWorld.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectFrame.hpp"
#include "Layout/CourseSelectFrameCourse.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectFrameNrvAppear.hpp"
#include "Library/Nerve/CourseSelectFrameNrvAppearCourseFrame.hpp"
#include "Library/Nerve/CourseSelectFrameNrvEnd.hpp"
#include "Library/Nerve/CourseSelectFrameNrvEndCourseFrame.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void CourseSelectFrame::setOtherCourse(const CourseId& courseId)
{
    al::showPane(this, "TxtWorld");
    al::hidePane(this, "TxtCCoin");
    rp::setWorldCourseText(this, "TxtWorld", courseId);
    al::hidePane(this, "Flag");
    al::hidePane(this, "PicMario");
    al::hidePane(this, "PicLuigi");
    if (!mIsAlive) {
        al::setNerve((al::LiveActor*)this, &sCourseSelectFrameNrvAppear);
        appear();
        return;
    }
    if (al::isNerve((al::LiveActor*)this, &sCourseSelectFrameNrvEnd)) {
        al::setNerve((al::LiveActor*)this, &sCourseSelectFrameNrvAppear);
        return;
    }
    if (!al::isNerve((al::LiveActor*)this, &sCourseSelectFrameNrvEndCourseFrame)) return;
    al::setNerve((al::LiveActor*)this, &sCourseSelectFrameNrvAppearCourseFrame);
}
