#include "Save/CourseStateCalc.hpp"

#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonTouch.hpp"
#include "Layout/FileInfo.hpp"
#include "MapObj/BlockHelp.hpp"
#include "Save/CourseOpen.hpp"
#include "Save/CoursePresentReceived.hpp"
#include "Save/CourseState.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/MysteryBoxSend.hpp"
#include "Save/MysteryBoxStart.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseState.hpp"
#include "Stage/CourseType.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool CourseId::isDokanClosed()
{
    s32 isClosed;
    if (getCourseType() == (CourseType)9) {
        isClosed = 1;
    } else {
        isClosed = 0;
    }
    return isClosed;
}

void ButtonBase::validateTouch()
{
    mTouch->mIsDisabled = false;
}

bool isNextRoadOpen(s32 courseIndex)
{
    s32 courseId[2];
    new (courseId) CourseId(courseIndex);
    if (!((CourseId*)courseId)->isEmpty()) return getGameDataHolder()->getCurrentFile()->isCourseFlagOn(courseIndex, "\216\237\203\130\203\145\201\133\203\127\202\326\202\314\223\271\203\111\201\133\203\166\203\223" /* 次ステージへの道オープン */);
    s32 isOpen = courseIndex;
    if (courseIndex != 0) isOpen = isNextRoadOpen(courseIndex - 1);
    return isOpen;
}

void ButtonBase::invalidateTouch()
{
    mTouch->mIsDisabled = true;
}

bool isPrevRoadOpen(s32 courseIndex)
{
    s32 courseId[2];
    if (courseIndex == 0) return courseIndex;
    new (courseId) CourseId(courseIndex - 1);
    if (!((CourseId*)courseId)->isEmpty()) return getGameDataHolder()->getCurrentFile()->isCourseFlagOn(courseIndex - 1, "\216\237\203\130\203\145\201\133\203\127\202\326\202\314\223\271\203\111\201\133\203\166\203\223" /* 次ステージへの道オープン */);
    s32 isOpen = courseIndex - 1;
    if (courseIndex - 1 != 0) isOpen = isNextRoadOpen(courseIndex - 2);
    return isOpen;
}

void calcCourseState(CourseState* state, s32 serialIndex)
{
    s32 courseId[2];
    s32 newState;
    new (courseId) CourseId(serialIndex);
    s32 isStageCourse = ((CourseId*)courseId)->isStage();
    if (((CourseId*)courseId)->isEmpty()) {
        newState = 7;
    } else if (rp::isExistCoursePresent(serialIndex)) {
        newState = 5;
    } else {
        if (!rp::isCourseNew(serialIndex)) {
            if (isCourseClosed(serialIndex)) {
                newState = 4;
                goto L13;
            }
            if (rp::isMysteryBoxOrPresentEmpty(serialIndex) || ((CourseId*)courseId)->isDokanClosed()) {
                newState = 6;
                goto L13;
            }
            if (isStageCourse == 0 || isGameDataFlagOn("\203\122\203\223\203\166\203\212\201\133\203\147\203\107\203\223\203\146\203\102\203\223\203\117" /* コンプリートエンディング */) || !rp::isLastCastleCleared() || rp::getLastCourseIndex() != serialIndex) {
                newState = isStageCourse ^ 1;
                goto L13;
            }
        } else if (isStageCourse == 0) {
            newState = 3;
            goto L13;
        }
        newState = 2;
    }
L13:;
    *state = (CourseState)newState;
}
