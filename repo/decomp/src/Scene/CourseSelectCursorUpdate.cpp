#include "Scene/CourseSelectCursorUpdate.hpp"

#include "Input/PadHoldLeft.hpp"
#include "Layout/ButtonLuigiParts.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/DualWipe.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sound/SeStop.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "Save/CoursePresentEmpty.hpp"
#include "Save/CourseStateCalc.hpp"
#include "Save/WorldOpen.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Types.hpp"

bool CourseSelectCursor::isDecided(CourseSelectPlayer* player)
{
    s32 b18[2];
    s32 touchedCourseIndex = mTouchedCourseIndex;
    mTouchedCourseIndex = -1;
    copy<2>(b18, &mCourseId);
    bool v = player->isWait();
    if (v) {
        if ((al::isPadTriggerA(0) || al::isPadTriggerB(0) || player->mCourseIndex == touchedCourseIndex) && !((CourseId*)b18)->isEmpty()) {
            if (((CourseId*)b18)->isDokanClosed() || rp::isCoursePresentEmpty(mStartParam->calcSerialIndex(mCourseId.mWorldIndex, mCourseId.mCourseIndex))) {
                al::IUseAudioKeeper* actor = (al::IUseAudioKeeper*)(void*)player->mActor;
                if (actor) actor = (al::IUseAudioKeeper*)((u8*)actor + 0x8);
                al::stopSeByName(actor, "SeSyCourseCourseInvalid", 0);
                al::IUseAudioKeeper* actor2 = (al::IUseAudioKeeper*)(void*)player->mActor;
                if (actor2) actor2 = (al::IUseAudioKeeper*)((u8*)actor2 + 0x8);
                al::startSeByName(actor2, "SeSyCourseCourseInvalid");
                return false;
            }
            v = true;
        } else {
            v = false;
        }
    }
    return v;
}

bool CourseSelectCursor::updateCourse(CourseSelectPlayer* player)
{
    s32 b4028[2];
    s32 b3028[2];
    s32 b2028[2];
    s32 b1028[2];
    s32 b28[2];
    s32 isStarted;
    s32 v = 0;
    s32 courseIndex = mCourseId.mCourseIndex;
    if (!al::isPadHoldLeftStickLeft(v) && !al::isPadHoldLeft(0)) {
        if (al::isPadHoldLeftStickRight(0) || al::isPadHoldRight(0)) {
            s32 courseNum = mStartParam->getCourseNum(mCourseId.mWorldIndex);
            courseIndex = mCourseId.mCourseIndex;
            s32 worldIndex = mCourseId.mWorldIndex;
            s32 lastIndex = courseNum - 1;
            if (lastIndex > courseIndex) {
                do {
                    courseIndex++;
                    if (courseIndex == lastIndex) break;
                    field<s32>(b28, 0x0) = worldIndex;
                    field<s32>(b28, 0x4) = courseIndex;
                } while (((CourseId*)b28)->isEmpty());
            }
        }
    } else {
        courseIndex = mCourseId.mCourseIndex;
        s32 worldIndex2 = mCourseId.mWorldIndex;
        if (courseIndex > 0) {
            do {
                courseIndex--;
                if (courseIndex == 0) break;
                field<s32>(b1028, 0x0) = worldIndex2;
                field<s32>(b1028, 0x4) = courseIndex;
            } while (((CourseId*)b1028)->isEmpty());
        }
    }
    s32 courseIndex2 = mCourseId.mCourseIndex;
    if (courseIndex2 == courseIndex) {
        s32 targetCourseIndex = mTargetCourseIndex;
        if (targetCourseIndex != -1) {
            if (courseIndex2 <= targetCourseIndex) {
                if (courseIndex2 < targetCourseIndex) {
                    s32 courseNum3 = mStartParam->getCourseNum(mCourseId.mWorldIndex);
                    s32 courseIndex3 = mCourseId.mCourseIndex;
                    s32 worldIndex3 = mCourseId.mWorldIndex;
                    s32 lastIndex2 = courseNum3 - 1;
                    if (courseIndex3 < lastIndex2) {
                        do {
                            courseIndex3++;
                            if (courseIndex3 == lastIndex2) break;
                            field<s32>(b2028, 0x0) = worldIndex3;
                            field<s32>(b2028, 0x4) = courseIndex3;
                        } while (((CourseId*)b2028)->isEmpty());
                    }
                    s32 targetCourseIndex2 = mTargetCourseIndex;
                    v = 1;
                    if (courseIndex3 < targetCourseIndex2) targetCourseIndex2 = courseIndex3;
                    courseIndex = targetCourseIndex2;
                }
            } else {
                s32 worldIndex4 = mCourseId.mWorldIndex;
                courseIndex = courseIndex2;
                if (courseIndex2 > 0) {
                    do {
                        courseIndex--;
                        if (courseIndex == 0) break;
                        field<s32>(b3028, 0x0) = worldIndex4;
                        field<s32>(b3028, 0x4) = courseIndex;
                    } while (((CourseId*)b3028)->isEmpty());
                }
                s32 targetCourseIndex3 = mTargetCourseIndex;
                v = 1;
                if (courseIndex <= targetCourseIndex3) courseIndex = targetCourseIndex3;
            }
        }
    } else {
        field<s32>(b4028, 0x0) = mCourseId.mWorldIndex;
        field<s32>(b4028, 0x4) = courseIndex2;
        if (((CourseId*)b4028)->isEmpty()) {
            mTargetCourseIndex = courseIndex;
        } else {
            mTargetCourseIndex = -1;
        }
    }
    if (player->isRunnable()) {
        s32 v14 = courseIndex;
        if (player->mCourseIndex == mTargetCourseIndex) mTargetCourseIndex = -1;
        s32 serialIndex = mStartParam->calcSerialIndex(mCourseId.mWorldIndex, v14);
        if (mCourseId.mCourseIndex != courseIndex && isCourseReachable(serialIndex) && player->tryRun(courseIndex, v)) {
            isStarted = 1;
            mCourseId.mCourseIndex = courseIndex;
            return isStarted;
        }
    }
    isStarted = 0;
    return isStarted;
}

bool CourseSelectCursor::updateWorld(CourseSelectPlayer* player, CourseSelectLayout* layout)
{
    bool v2;
    s32 worldIndex = mCourseId.mWorldIndex;
    s32 touchedWorld = layout->getTouchedWorld();
    if (touchedWorld >= 0) worldIndex = touchedWorld;
    if (mCourseId.mWorldIndex != worldIndex && isWorldOpen(worldIndex)) {
        mCourseId.mWorldIndex = worldIndex;
    } else {
        v2 = player->isWait();
        if (!v2) return v2;
        s32 courseIndex = mCourseId.mCourseIndex;
        s32 v4 = courseIndex;
        s32 v6 = mStartParam->calcSerialIndex(mCourseId.mWorldIndex, courseIndex);
        if (!al::isPadTriggerLeftStickLeft(0) && !al::isPadTriggerLeft(0)) {
            if (al::isPadTriggerLeftStickRight(0) || al::isPadTriggerRight(0)) {
                s32 courseNum = mStartParam->getCourseNum(mCourseId.mWorldIndex);
                if (courseNum - 1 == mCourseId.mCourseIndex && isNextRoadOpen(v6)) {
                    worldIndex++;
                    v4++;
                    v6++;
                }
            }
        } else if (mCourseId.mCourseIndex == 0 && isPrevRoadOpen(v6)) {
            worldIndex--;
            v4--;
        }
        if (mCourseId.mCourseIndex == v4 || !isCourseReachable(v6) || !player->tryRunToWorld(v4)) return false;
        mCourseId.mWorldIndex = worldIndex;
        mCourseId.mCourseIndex = v4;
    }
    v2 = true;
    return v2;
}

void CourseSelectCursor::setTouchedCourse(s32 courseIndex)
{
    mTargetCourseIndex = courseIndex;
    mTouchedCourseIndex = courseIndex;
}
