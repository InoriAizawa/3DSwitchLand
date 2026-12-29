#include "Layout/CourseSelectFrameCourse.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CounterWorld.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectFrame.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/PaneCollectCoin.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectFrameNrvAppear.hpp"
#include "Library/Nerve/CourseSelectFrameNrvAppearCourseFrame.hpp"
#include "Library/Nerve/CourseSelectFrameNrvEnd.hpp"
#include "Library/Nerve/CourseSelectFrameNrvEndCourseFrame.hpp"
#include "Library/Nerve/CourseSelectFrameNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Save/ClearLuigi.hpp"
#include "Save/CourseState.hpp"
#include "Save/GameDataFileClear.hpp"
#include "Save/KinopioHousePresentGet.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseSelectFrame::setStageCourse(const CourseId& courseId, s32 serialIndex)
{
    s32 b18[2];
    new (b18) CourseId(serialIndex);
    al::showPane(this, "TxtWorld");
    al::showPane(this, "TxtCCoin");
    rp::setWorldCourseText(this, "TxtWorld", courseId);
    if (!((CourseId*)b18)->isChampionship()) {
        rp::setPaneCollectCoin(this, "TxtCCoin", serialIndex);
    } else {
        al::hidePane(this, "TxtCCoin");
    }
    if (!rp::isGoalTop(serialIndex)) {
        al::hidePane(this, "Flag");
    } else {
        al::showPane(this, "Flag");
    }
    if (mStarNum >= 3) {
        if (!rp::isClearMario(serialIndex)) {
            al::hidePane(this, "PicMario");
        } else {
            al::showPane(this, "PicMario");
        }
        if (!rp::isClearLuigi(serialIndex)) {
            al::hidePane(this, "PicLuigi");
        } else {
            al::showPane(this, "PicLuigi");
        }
    }
    if (!mIsAlive) {
        al::setNerve((al::LiveActor*)this, &sCourseSelectFrameNrvAppear);
        appear();
        return;
    }
    if (!al::isNerve((al::LiveActor*)this, &sCourseSelectFrameNrvEnd)) {
        if (al::isNerve((al::LiveActor*)this, &sCourseSelectFrameNrvEndCourseFrame)) al::setNerve((al::LiveActor*)this, &sCourseSelectFrameNrvAppearCourseFrame);
    } else {
        al::setNerve((al::LiveActor*)this, &sCourseSelectFrameNrvAppear);
    }
}

void CourseSelectFrame::skipAnim()
{
    if (mIsAlive) {
        if (al::isNerve((al::LiveActor*)this, &sCourseSelectFrameNrvAppear)) {
            al::setNerve((al::LiveActor*)this, &sCourseSelectFrameNrvWait);
            return;
        }
        if (al::isNerve((al::LiveActor*)this, &sCourseSelectFrameNrvEnd)) kill();
    }
}

void CourseSelectFrame::startCollectCoinScale(bool isCourseClosed)
{
    if (mIsCourseClosed != isCourseClosed) {
        if (!isCourseClosed) {
            al::startPaneGroupAnim(this, "CCoinTotal", "CCoinTScaleDown", 0);
        } else {
            al::startPaneGroupAnim(this, "CCoinTotal", "CCoinTScaleUp", 0);
        }
        mIsCourseClosed = isCourseClosed;
    }
}

void CourseSelectLayout::resetFrame()
{
    s32 b18[2];
    s32 serialIndex = mSerialIndex;
    new (b18) CourseId(serialIndex);
    if (!((CourseId*)b18)->isStage()) {
        bool v2 = ((CourseId*)b18)->isEmpty();
        CourseSelectFrame* frame = mFrame;
        if (!v2) {
            frame->setOtherCourse(*(CourseId*)b18);
        } else {
            frame->hide(false);
        }
    } else {
        mFrame->setStageCourse(*(CourseId*)b18, serialIndex);
    }
    mFrame->skipAnim();
    bool v12 = isCourseClosed(mSerialIndex);
    mFrame->setCollectCoinScale(v12);
}
