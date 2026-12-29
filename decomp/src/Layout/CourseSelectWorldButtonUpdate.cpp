#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectFrame.hpp"
#include "Layout/CourseSelectFrameCourse.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/CourseSelectWorldButton.hpp"
#include "Layout/PaneWorldTextShort.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectFrameNrvEnd.hpp"
#include "Library/Nerve/CourseSelectFrameNrvEndCourseFrame.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Raw.hpp"
#include "Save/CollectCoin.hpp"
#include "Save/CoursePresentUtil.hpp"
#include "Save/CourseStateCalc.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Save/WorldOpen.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseSelectWorldButton::updateWorlds()
{
    s32 work[28];
    field<s32>(work, 0x2C) = mWorldIndex;
    field<s32>(work, 0x30) = 0;
    field<s32>(work, 0x38) = ((CourseId*)((s32)work + 0x2C))->isSpecialWorld();
    for (s32 buttonIndex = 0; buttonIndex < 8; buttonIndex++) {
        s32 worldOffset = field<s32>(work, 0x38);
        if (worldOffset != 0) worldOffset = 9;
        s32 worldIndex = worldOffset + buttonIndex;
        field<s32>(work, 0x3C) = worldIndex;
        field<s32>(work, 0x40) = 0;
        new (work) sead::FormatFixedSafeString<32>("TxtW%d", buttonIndex + 1);
        rp::setPaneWorldTextShort(this, ((sead::SafeString*)work)->cstr(), *(CourseId*)((s32)work + 0x3C));
        if (((CourseId*)((s32)work + 0x2C))->getWorldNumber() != buttonIndex + 1) {
            bool isOpen = isWorldOpen(worldIndex);
            ButtonGroup* buttonGroup = mButtonGroup;
            s32 v9 = buttonIndex;
            if (!isOpen) {
                rp::disableButton(buttonGroup, v9);
            } else {
                rp::enableButton(buttonGroup, v9);
            }
        } else {
            rp::disableButton(mButtonGroup, buttonIndex);
            new ((void*)((s32)work + 0x48)) sead::FormatFixedSafeString<16>("W%d", buttonIndex + 1);
            al::startPaneGroupAnim(this, ((sead::SafeString*)((s32)work + 0x48))->cstr(), "Decide", 0);
        }
        s32 worldState = 0;
        if (!isWorldOpen(worldIndex)) {
            worldState = 4;
        } else {
            CourseList* courseList = rp::getCourseList();
            s32 firstSerial = courseList->calcSerialIndex(worldIndex, 0);
            s32 courseNum = courseList->getCourseNum(worldIndex);
            for (s32 j = 0; j < courseNum; j++) {
                s32 serialIndex = firstSerial + j;
                if (isCourseReachable(serialIndex)) {
                    if (!rp::isExistMysteryBox(serialIndex) && !rp::isExistKinopioHousePresent(serialIndex)) {
                        calcCourseState((CourseState*)((s32)work + 0x4C), serialIndex);
                        s32 courseState = field<s32>(work, 0x4C);
                        if (courseState == 2 || courseState == 3) worldState |= 2;
                    } else {
                        worldState |= 1;
                    }
                }
            }
            if ((worldState & 2) != 0 || !rp::isGetAllCollectCoinInWorld(worldIndex)) worldState |= 4;
        }
        if (worldIndex == 7) {
            s32 secondHalfState = 0;
            if (!isWorldOpen(8)) {
                secondHalfState = 4;
            } else {
                CourseList* secondCourseList = rp::getCourseList();
                s32 secondFirstSerial = secondCourseList->calcSerialIndex(8, 0);
                s32 secondCourseNum = secondCourseList->getCourseNum(8);
                for (s32 k = 0; k < secondCourseNum; k++) {
                    s32 secondSerial = secondFirstSerial + k;
                    if (isCourseReachable(secondSerial)) {
                        if (!rp::isExistMysteryBox(secondSerial) && !rp::isExistKinopioHousePresent(secondSerial)) {
                            calcCourseState((CourseState*)((s32)work + 0x4C), secondSerial);
                            s32 secondCourseState = field<s32>(work, 0x4C);
                            if (secondCourseState == 2 || secondCourseState == 3) secondHalfState |= 2;
                        } else {
                            secondHalfState |= 1;
                        }
                    }
                }
                if ((secondHalfState & 2) != 0 || !rp::isGetAllCollectCoinInWorld(8)) secondHalfState |= 4;
            }
            worldState |= secondHalfState;
        }
        s32 isNoNew = 1 & ~((u32)worldState >> 1);
        s32 isExistBox = worldState & 1;
        s32 medalNumber = buttonIndex + 1;
        if ((s32)(1 & ~((u32)worldState >> 2)) == 0) {
            new ((void*)((s32)work + 0x44)) sead::FormatFixedSafeString<32>("PicMedalW%d", medalNumber);
            al::hidePane(this, ((sead::SafeString*)((s32)work + 0x44))->cstr());
        } else {
            new ((void*)((s32)work + 0x44)) sead::FormatFixedSafeString<32>("PicMedalW%d", medalNumber);
            al::showPane(this, ((sead::SafeString*)((s32)work + 0x44))->cstr());
        }
        s32 newNumber = buttonIndex + 1;
        if (isNoNew == 0) {
            new ((void*)((s32)work + 0x44)) sead::FormatFixedSafeString<32>("PicNewW%d", newNumber);
            al::showPane(this, ((sead::SafeString*)((s32)work + 0x44))->cstr());
        } else {
            new ((void*)((s32)work + 0x44)) sead::FormatFixedSafeString<32>("PicNewW%d", newNumber);
            al::hidePane(this, ((sead::SafeString*)((s32)work + 0x44))->cstr());
        }
        s32 boxNumber = buttonIndex + 1;
        if (isExistBox == 0) {
            new ((void*)((s32)work + 0x44)) sead::FormatFixedSafeString<32>("PicBoxW%d", boxNumber);
            al::hidePane(this, ((sead::SafeString*)((s32)work + 0x44))->cstr());
        } else {
            new ((void*)((s32)work + 0x44)) sead::FormatFixedSafeString<32>("PicBoxW%d", boxNumber);
            al::showPane(this, ((sead::SafeString*)((s32)work + 0x44))->cstr());
        }
    }
}

void CourseSelectLayout::hideFrame(bool isKeepCollectCoin)
{
    mFrame->hide(isKeepCollectCoin);
}

void CourseSelectFrame::hide(bool isKeepCollectCoin)
{
    if (mIsAlive) {
        if (!isKeepCollectCoin) {
            if (!al::isNerve((al::LiveActor*)this, &sCourseSelectFrameNrvEnd)) al::setNerve((al::LiveActor*)this, &sCourseSelectFrameNrvEnd);
        } else if (!al::isNerve((al::LiveActor*)this, &sCourseSelectFrameNrvEndCourseFrame)) {
            al::setNerve((al::LiveActor*)this, &sCourseSelectFrameNrvEndCourseFrame);
        }
    }
}
