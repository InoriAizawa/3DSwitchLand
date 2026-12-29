#include "Layout/FileInfo.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorGet.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonCursor.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/ButtonGroupValidate.hpp"
#include "Layout/ButtonInvalidate.hpp"
#include "Layout/ButtonLuigiParts.hpp"
#include "Layout/CameraMenu.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/CounterWorld.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/FileInfoSelect.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/MiiIconDrawerDefault.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonGroupNrvActive.hpp"
#include "Library/Nerve/FileInfoNrvAppear.hpp"
#include "Library/Nerve/FileInfoNrvDecideMii.hpp"
#include "Library/Nerve/FileInfoNrvEnd.hpp"
#include "Library/Nerve/FileInfoNrvResetButton.hpp"
#include "Library/Nerve/FileInfoNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/CalendarTime.hpp"
#include "Library/Sead/MessageQueue.hpp"
#include "Math/Vector.hpp"
#include "Message/MessageTagReplacer.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "Save/CollectCoinNum.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern s32 data_003A2804[];
extern s32 data_003A2808;
extern u8 data_003B96BC[];
extern u8 data_003DA020[];
extern u8 data_003DA300[];

void FileInfo::updateStarEffect(bool isOn)
{
    if (!isOn || mFile->calcStarNum() < 1 || !mFile->isAssistBlockUnused()) {
        if (mIsStarEffectOn) {
            mIsStarEffectOn = false;
            sead::FormatFixedSafeString<32> effectName("%s", ((s32*)&sFileInfoNrvResetButton)[mStarNum]);
            al::deleteEffect(&((al::IUseEffectKeeper&)*this), effectName.cstr());
        }
    } else if (!mIsStarEffectOn) {
        mIsStarEffectOn = true;
        sead::FormatFixedSafeString<32> effectName2("%s", ((s32*)&sFileInfoNrvResetButton)[mStarNum]);
        al::emitEffect(&((al::IUseEffectKeeper&)*this), effectName2.cstr(), NULL);
    }
}

void FileInfo::updateText()
{
    s32 bac[34];
    s32 v7;
    s32 starNum = mFile->calcStarNum();
    field<s32>(bac, 0x3C) = 6;
    field<u16>(bac, 0x4A) = 0;
    field<u16>(bac, 0x40) = 0;
    field<s32>(bac, 0x38) = (s32)bac + 64;
    field<s32>(bac, 0x34) = (s32)data_003DA020;
    mStarNum = starNum;
    field<s32>(bac, 0x4C) = (s32)data_003D9C60;
    field<s32>(bac, 0x50) = 0x137564;
    s32 v3 = ((sead::WSafeString*)((s32)bac + 0x4C))->calcLength();
    s32 v4 = 0;
    s32 v5 = starNum - 1;
    if (starNum > 0) {
        do {
            s32 v6 = v3;
            v6 = ((sead::WBufferedSafeString*)((s32)bac + 0x34))->copyAt(v4, *(sead::WSafeString*)((s32)bac + 0x4C), v3);
            v7 = v5;
            v5--;
            v4 += v6;
        } while (v7 > 0);
    }
    updateStarEffect(true);
    bool isFound = mFile->findWorldAndCourse((s32*)((s32)bac + 0x68), (s32*)((s32)bac + 0x6C));
    if (!isFound) {
        field<s32>(bac, 0x68) = 0;
        field<s32>(bac, 0x6C) = 0;
    }
    copy<3>((void*)((s32)bac + 0x5C), (void*)data_003B96BC);
    s32 missNum = mFile->calcTotalMissNum();
    al::setPaneString(this, sead::SafeString("TxtFileName"), (const char16*)((s32)bac + (mFileIndex << 2) + 0x5C), 0);
    al::setPaneString(this, sead::SafeString("TxtStar"), (const char16*)((sead::SafeString*)((s32)bac + 0x34))->cstr(), 0);
    rp::setPaneStringDateTime(this, "TxtDate", mFile->mSaveTime);
    new ((void*)((s32)bac + 0x7C)) CourseId(mFile->mCourseIndex);
    rp::setWorldCourseText(this, "TxtWorld", *(CourseId*)((s32)bac + 0x7C));
    new (bac) sead::WFormatFixedSafeString<16>(L"C@%d", rp::getCollectCoinNum(mFile));
    al::setPaneString(this, sead::SafeString("TxtCCoinTotal"), (const char16*)((sead::SafeString*)bac)->cstr(), 0);
    s32 playerIcon = mFile->mIsLuigi ? 0x54 : 0x53;
    setPlayerLeftText(this, "TxtMario", rp::getPlayerLeftNum(mFile), playerIcon);
    new (bac) sead::WFormatFixedSafeString<16>(L"%d", missNum);
    al::setPaneString(this, sead::SafeString("TxtEffortNum"), (const char16*)((sead::SafeString*)bac)->cstr(), 0);
    S_0027B924* s_0027B924 = mFileSelectMenu->getMiiTexture(mFileIndex);
    al::setPaneMiiTexture(this, "PicMii", s_0027B924);
    al::setPaneMiiTexture(this, "ShaMii", s_0027B924);
}

void FileInfo::kill()
{
    mButtonGroup->kill();
    al::LayoutActor::kill();
}

void FileInfo::appear()
{
    const char* animName;
    mSelect = cFileInfoSelect_None;
    al::LayoutActor::appear();
    GameDataFile* gameDataFile = rp::getGameDataFile(mFileIndex);
    s32 fileIndex = mFileIndex;
    mFile = gameDataFile;
    if (fileIndex == 0) {
        animName = "Appear1";
    } else if (fileIndex == 1) {
        animName = "Appear2";
    } else {
        if (fileIndex != 2) goto L19;
        animName = "Appear3";
    }
    if (animName) al::startPaneGroupAnim(this, "InOut", animName, 0);
L19:;
    al::setNerve((al::LiveActor*)this, &sFileInfoNrvAppear);
    updateText();
}

FileInfo::FileInfo(const al::LayoutInitInfo& info, FileSelectMenu* menu)
    : al::LayoutActor("\203\164\203\100\203\103\203\213\217\356\225\361" /* ファイル情報 */)
{
    s32 copyButtonIds[5];
    s32 miiButtonIds[5];
    s32 deleteButtonIds[5];
    mButtonGroup = NULL;
    mFileIndex = -1;
    mStarNum = 0;
    mIsStarEffectOn = false;
    mFile = NULL;
    mSelect = cFileInfoSelect_None;
    mFileSelectMenu = menu;
    initNerve(&sFileInfoNrvAppear, 0);
    al::initLayoutActor(this, info, "FileInfo", NULL);
    ((ButtonIdSet*)copyButtonIds)->set(0, -1, -1, 2, 1);
    ((ButtonIdSet*)miiButtonIds)->set(1, -1, -1, 0, 2);
    ((ButtonIdSet*)deleteButtonIds)->set(2, -1, -1, 1, 0);
    al::createPaneGroup(this, "InOut", 1);
    ButtonGroup* buttonGroup = rp::createButtonGroup((al::LayoutInitInfo*)&info);
    mButtonGroup = buttonGroup;
    rp::addButton(buttonGroup, this, "Button1", "\203\173\203\136\203\223:\203\122\203\163\201\133" /* ボタン:コピー */, (ButtonIdSet*)copyButtonIds, "FileInfoMenuButton");
    rp::addButton(mButtonGroup, this, "Button2", "\203\173\203\136\203\223:Mii" /* ボタン:Mii */, (ButtonIdSet*)miiButtonIds, "FileInfoMenuButton");
    rp::addButton(mButtonGroup, this, "Button3", "\203\173\203\136\203\223:\217\301\202\267" /* ボタン:消す */, (ButtonIdSet*)deleteButtonIds, "FileInfoMenuButton");
}

S_0027B924* FileSelectMenu::getMiiTexture(s32 fileIndex)
{
    return (S_0027B924*)mFiles[fileIndex]->mMiiTexture->mBuffer;
}

void ButtonInitInfo::set(const char* paneName, const char* name, ButtonIdSet* idSet, const char* seName)
{
    mIdSet = idSet;
    mSeMax = 4;
    mSeName = seName;
    mPaneName = paneName;
    mName = name;
}

bool GameDataFile::findWorldAndCourse(s32* world, s32* course)
{
    return mCourseList->findWorldAndCourse(world, course, mCourseIndex);
}

void rp::addButton(ButtonGroup* buttonGroup, al::LayoutActor* actor, const char* paneName, const char* name, ButtonIdSet* idSet, const char* seName)
{
    ButtonInitInfo buttonInitInfo;
    buttonInitInfo.mPaneName = NULL;
    buttonInitInfo.mName = NULL;
    buttonInitInfo.mId = -1;
    buttonInitInfo.mIsNoTouch = false;
    buttonInitInfo.mIsStartAppear = false;
    buttonInitInfo.mIdSet = NULL;
    buttonInitInfo.mSeName = NULL;
    buttonInitInfo.mSeMax = 0;
    buttonInitInfo.set(paneName, name, idSet, seName);
    buttonGroup->addButton(actor, buttonInitInfo);
}

void ButtonIdSet::set(s32 id, s32 up, s32 down, s32 left, s32 right)
{
    mId = id;
    mUpId = up;
    mDownId = down;
    mLeftId = left;
    mRightId = right;
}

void ButtonGroup::kill()
{
    ButtonCursor* cursor = mCursor;
    if (cursor) rp::tryKill(cursor);
    mIsCursorDisabled = true;
    ButtonGroupEntry** p = mEntries.ptrs();
    while (p != &mEntries.ptrs()[mEntries.mPtrNum]) {
        ((*p)->mButton)->invalidateTouch();
        p = &p[1];
    }
    ButtonCursor* cursor2 = mCursor;
    if (!cursor2) return;
    rp::tryKill(cursor2);
}

s32 rp::getPlayerLeftNum(GameDataFile* file)
{
    s32 playerLeft = file->mPlayerLeft;
    if (playerLeft < 0) {
        playerLeft = 0;
    } else if (0x456 < playerLeft) {
        playerLeft = 0x456;
    }
    return playerLeft;
}

s32 rp::getCollectCoinNum(GameDataFile* file)
{
    s32 collectCoinNum = file->mCollectCoinNum;
    if (collectCoinNum < 0) {
        collectCoinNum = 0;
    } else if (0x3E7 < collectCoinNum) {
        collectCoinNum = 0x3E7;
    }
    return collectCoinNum;
}

void rp::makeDateTimeText(const char16* buffer, s32 bufferSize, const sead::DateTime& dateTime)
{
    s32 calendarTime[7];
    MessageTagReplacer text;
    new (calendarTime) sead::CalendarTime(&sDefaultYear, &sDefaultMonth, &sDefaultDay, &sDefaultHour, &sDefaultMinute, &sDefaultSecond);
    ((sead::DateTime&)dateTime).getCalendarTime((sead::CalendarTime*)calendarTime);
    s32 v2 = field<s32>(calendarTime, 0x0);
    s32 v3 = field<s32>(calendarTime, 0x4);
    s32 v4 = field<s32>(calendarTime, 0x8);
    s32 v5 = field<s32>(calendarTime, 0x10);
    s32 v6 = field<s32>(calendarTime, 0x14);
    field<s32>(&text, 0x0) = (s32)data_003D1184;
    replaceMessageTags(&text, buffer, bufferSize, rp::getSystemMessageText("NumberFormat", "DateTime"), v2, v3, v4, v5, v6);
}

void rp::setPaneStringStar(al::LayoutActor* actor, const char* paneName, s32 starNum, bool isEmitEffect)
{
    s32 b50[13];
    const char* effectName;
    al::IUseEffectKeeper* iUseEffectKeeper;
    sead::Vector3f* vector3f;
    if (starNum <= 0) return;
    field<s32>(b50, 0x24) = 0x2CDCC4;
    field<s32>(b50, 0x20) = (s32)data_003D9C60;
    field<s32>(b50, 0x4) = (s32)b50 + 0xC;
    field<s32>(b50, 0x8) = 6;
    field<u16>(b50, 0x16) = 0;
    field<s32>(b50, 0x0) = (s32)data_003DA300;
    if ((s32)b50 != (s32)b50 + 32) {
        field<u16>(b50, 0xC) = 0;
        copyStringAt((sead::WBufferedSafeString*)b50, 0, *(sead::WSafeString*)((s32)b50 + 32), -1);
    }
    s32 i = 0;
    field<s32>(b50, 0x0) = (s32)data_003DA020;
    do {
        field<s32>(b50, 0x1C) = 0x2CDCD4;
        field<s32>(b50, 0x18) = (s32)data_003D9C60;
        copyStringAt((sead::WBufferedSafeString*)b50, -1, *(sead::WSafeString*)((s32)b50 + 0x18), -1);
        i++;
    } while (i < starNum);
    al::setPaneString(actor, sead::SafeString(paneName), (const char16*)((sead::SafeString*)b50)->cstr(), 0);
    if (isEmitEffect) {
        if (starNum != 1) {
            if (starNum == 2) {
                effectName = "Double";
                iUseEffectKeeper = actor ? &((al::IUseEffectKeeper&)*actor) : NULL;
                vector3f = NULL;
            } else if (starNum == 3) {
                effectName = "Triple";
                iUseEffectKeeper = actor ? &((al::IUseEffectKeeper&)*actor) : NULL;
                vector3f = NULL;
            } else if (starNum == 4) {
                effectName = "Quadruple";
                iUseEffectKeeper = actor ? &((al::IUseEffectKeeper&)*actor) : NULL;
                vector3f = NULL;
            } else {
                if (starNum != 5) return;
                effectName = "Complete";
                iUseEffectKeeper = actor ? &((al::IUseEffectKeeper&)*actor) : NULL;
                vector3f = NULL;
            }
            al::emitEffect(iUseEffectKeeper, effectName, vector3f);
            return;
        }
        al::emitEffect(actor ? &((al::IUseEffectKeeper&)*actor) : NULL, "Single", NULL);
    }
}

void rp::setPaneStringDateTime(al::LayoutActor* actor, const char* paneName, const sead::DateTime& dateTime)
{
    s32 b218[131];
    rp::makeDateTimeText((const char16*)b218, 0x100, dateTime);
    al::setPaneString(actor, sead::SafeString(paneName), (const char16*)b218, 0);
}

sead::CalendarTime::CalendarTime(s32* year, s32* month, s32* day, s32* hour, s32* minute, s32* second)
    : mDate(year, month, day), mTimeOfDay(hour, minute, second)
{

}

// All misses in stages and Mystery Boxes, before and after the checkpoints, at most 99999.
s32 GameDataFile::calcTotalMissNum()
{
    s32 courseId[2];
    s32 courseId2[2];
    s32 courseMissNum;
    GameDataCourse* courses;
    s32 courseNum;
    s32 v8;
    s32 totalMissNum = 0;
    s32 courseIndex = totalMissNum;
    if (mCourseNum > 0) {
        do {
            new (courseId) CourseId(courseIndex);
            bool v3 = ((CourseId*)courseId)->isStage();
            if (!v3) {
                new (courseId2) CourseId(courseIndex);
                bool v5 = ((CourseId*)courseId2)->isMysteryBox();
                if (!v5) goto L30;
            }
            courseMissNum = 0;
            courseNum = mCourseNum;
            courses = mCourses;
            v8 = courseMissNum;
            do {
                s32 missNum = ((u32)courseNum > (u32)courseIndex ? &courses[courseIndex] : courses)->mMissNums[v8];
                if (missNum < 0) {
                    missNum = 0;
                } else if (0xFFFF < missNum) {
                    missNum = 0xFFFF;
                }
                v8++;
                courseMissNum += missNum;
            } while (v8 < 2);
            totalMissNum += courseMissNum;
        L30:;
            courseIndex++;
        } while (mCourseNum > courseIndex);
    }
    s32 result = totalMissNum;
    if (totalMissNum < 0) {
        result = 0;
    } else if (0x1869F < result) {
        result = 0x1869F;
    }
    return result;
}

void FileInfoNrvWait::execute(al::NerveKeeper* a1)
{
    FileInfo* host = (FileInfo*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    al::isFirstStep(host);
    if (rp::isButtonDecided(host->mButtonGroup, 0)) {
        al::startPaneGroupAnim(host, "Button1", "Decide", 0);
        host->mSelect = cFileInfoSelect_Copy;
        al::setNerve((al::LiveActor*)host, &sFileInfoNrvEnd);
        return;
    }
    if (rp::isButtonDecided(host->mButtonGroup, 1)) {
        host->mSelect = cFileInfoSelect_Mii;
        host->mButtonGroup->invalidateButtons();
        al::setNerve((al::LiveActor*)host, &sFileInfoNrvDecideMii);
        return;
    }
    if (!rp::isButtonDecided(host->mButtonGroup, 2)) return;
    al::startPaneGroupAnim(host, "Button3", "Decide", 0);
    host->mSelect = cFileInfoSelect_Erase;
    al::setNerve((al::LiveActor*)host, &sFileInfoNrvEnd);
}

void FileInfoNrvEnd::execute(al::NerveKeeper* a1)
{
    FileInfo* host = (FileInfo*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (al::isFirstStep(host)) {
        host->updateStarEffect(false);
        al::startPaneGroupAnim(host, "InOut", "End", 0);
        host->mButtonGroup->pause();
    }
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    host->kill();
}

void FileInfoNrvAppear::execute(al::NerveKeeper* a1)
{
    FileInfo* host = (FileInfo*)a1->mHost;
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    host->mSelect = cFileInfoSelect_None;
    host->mButtonGroup->startFromFirst();
    al::setNerve((al::LiveActor*)host, &sFileInfoNrvWait);
}

void FileInfoNrvDecideMii::execute(al::NerveKeeper* a1)
{
    FileInfo* host = (FileInfo*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (!al::isNerve((al::LiveActor*)host, &sFileInfoNrvResetButton)) {
        al::isFirstStep(host);
        if (rp::isButtonReleased(host->mButtonGroup, 1)) {
            rp::releaseButton(host->mButtonGroup, 1);
            al::setNerve((al::LiveActor*)host, &sFileInfoNrvResetButton);
        }
    } else if (al::isGreaterEqualStep(host, 1)) {
        host->mButtonGroup->resetButtons();
        al::setNerve((al::LiveActor*)host, &sFileInfoNrvWait);
    }
}

void FileInfoNrvResetButton::execute(al::NerveKeeper* a1)
{
    FileInfo* host = (FileInfo*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (!al::isNerve((al::LiveActor*)host, &sFileInfoNrvResetButton)) {
        al::isFirstStep(host);
        if (rp::isButtonReleased(host->mButtonGroup, 1)) {
            rp::releaseButton(host->mButtonGroup, 1);
            al::setNerve((al::LiveActor*)host, &sFileInfoNrvResetButton);
        }
    } else if (al::isGreaterEqualStep(host, 1)) {
        host->mButtonGroup->resetButtons();
        al::setNerve((al::LiveActor*)host, &sFileInfoNrvWait);
    }
}

void sead::DateTime::getCalendarTime(sead::CalendarTime* calendarTime)
{
    s32 b5c[2];
    s32 timeOfDay[5];
    s32 date[4];
    s32 b30;
    s32 b2c[2];
    s32 day;
    s32 v14;
    s32 v15;
    s32 month;
    s32 v12;
    s32 v13;
    s32 nextYear = 0x7B2;
    s32 nextYearDay = 0;
    s32 dayNum = (s32)((s64)((u64)join(field<s32>(this, 0x0), field<s32>(this, 0x4)) / (u64)join(0x15180, 0)));
    s32 yearDay = nextYearDay;
    while ((u32)nextYearDay <= (u32)dayNum) {
        yearDay = nextYearDay;
        if (nn::fnd::isLeapYear(nextYear)) {
            nextYearDay += 0x16E;
        } else {
            nextYearDay += 0x16D;
        }
        nextYear++;
    }
    s32 year = nextYear - 1;
    s32 monthIndex = 0;
    s32 dayOfYear = dayNum - yearDay;
    s32 monthDay = monthIndex;
    s32 nextMonthDay = monthIndex;
L2B:;
    for (;;) {
        nextMonthDay += data_003A2804[monthIndex];
        while ((u32)dayOfYear >= (u32)nextMonthDay) {
            monthIndex++;
            if ((u32)monthIndex >= 0xC) break;
            monthDay = nextMonthDay;
            if (monthIndex != 1 || !nn::fnd::isLeapYear(year)) goto L2B;
            nextMonthDay = data_003A2808 + nextMonthDay + 1;
        }
        day = dayOfYear - monthDay + 1;
        month = monthIndex + 1;
        new (timeOfDay) nn::fnd::TimeOfDay(&sDefaultHour, &sDefaultMinute, &sDefaultSecond);
        v12 = field<s32>(this, 0x0);
        v13 = field<s32>(this, 0x4);
        v14 = (s32)((s64)((u64)join(v12, v13) % (u64)join(0x15180, 0)));
        v15 = (s32)(((s64)((u64)join(v12, v13) % (u64)join(0x15180, 0))) >> 32);
        field<s32>(timeOfDay, 0x0) = (s32)(join((s32)(join(v14, v15) % join(0x15180, 0)), (s32)((join(v14, v15) % join(0x15180, 0)) >> 32)) / join(0xE10, 0));
        field<s32>(timeOfDay, 0x4) = (s32)(join((s32)(join(v14, v15) % join(0xE10, 0)), (s32)((join(v14, v15) % join(0xE10, 0)) >> 32)) / join(0x3C, 0));
        field<s32>(timeOfDay, 0x8) = (s32)(join(v14, v15) % join(0x3C, 0));
        if (calendarTime) {
        L67:;
            field<s32>(b2c, 0x0) = day;
            field<s32>(b5c, 0x0) = month;
            b30 = year;
            new (date) nn::fnd::Date(&b30, (s32*)b5c, (s32*)b2c);
            calendarTime->setDate(*(nn::fnd::Date*)date);
            copy<3>(&calendarTime->mTimeOfDay, timeOfDay);
        }
        return;
    }
    day = dayOfYear - monthDay + 1;
    month = monthIndex + 1;
    new (timeOfDay) nn::fnd::TimeOfDay(&sDefaultHour, &sDefaultMinute, &sDefaultSecond);
    v12 = field<s32>(this, 0x0);
    v13 = field<s32>(this, 0x4);
    v14 = (s32)((s64)((u64)join(v12, v13) % (u64)join(0x15180, 0)));
    v15 = (s32)(((s64)((u64)join(v12, v13) % (u64)join(0x15180, 0))) >> 32);
    field<s32>(timeOfDay, 0x0) = (s32)(join((s32)(join(v14, v15) % join(0x15180, 0)), (s32)((join(v14, v15) % join(0x15180, 0)) >> 32)) / join(0xE10, 0));
    field<s32>(timeOfDay, 0x4) = (s32)(join((s32)(join(v14, v15) % join(0xE10, 0)), (s32)((join(v14, v15) % join(0xE10, 0)) >> 32)) / join(0x3C, 0));
    field<s32>(timeOfDay, 0x8) = (s32)(join(v14, v15) % join(0x3C, 0));
    if (calendarTime) goto L67;
}
