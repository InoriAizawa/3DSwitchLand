#include "Layout/CourseSelectFrame.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Scene/Scene.hpp"
#include "Save/CourseState.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void CourseSelectLayout::updateFrame(CourseSelectPlayer* player, s32 worldIndex)
{
    s32 b20;
    f32 rate;
    s32 courseId[2];
    s32 playerLeftNum = rp::getCurrentPlayerLeftNum();
    setPlayerLeftText(mFrame, "TxtMario", playerLeftNum, -1);
    b20 = -1;
    rate = 0.0f;
    player->calcNearestCourse(&b20, &rate);
    s32 courseNum = mStartParam->getCourseNum(worldIndex);
    s32 v6 = b20;
    if (v6 < 0) {
        v6 = 0;
        b20 = v6;
    }
    if (v6 >= courseNum) b20 = courseNum - 1;
    s32 serialIndex = mStartParam->calcSerialIndex(worldIndex, b20);
    new (courseId) CourseId(serialIndex);
    if (!((CourseId*)courseId)->isStage()) {
        bool isEmpty = ((CourseId*)courseId)->isEmpty();
        CourseSelectFrame* frame = mFrame;
        if (!isEmpty) {
            frame->setOtherCourse(*(CourseId*)courseId);
        } else {
            frame->hide(false);
        }
    } else {
        mFrame->setStageCourse(*(CourseId*)courseId, serialIndex);
    }
    bool isClosed = isCourseClosed(serialIndex);
    mFrame->startCollectCoinScale(isClosed);
}
