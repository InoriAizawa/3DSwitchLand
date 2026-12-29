#include "Save/CollectCoin.hpp"

#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Raw.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool GameDataFile::isGetAllCollectCoin(s32 courseIndex)
{
    bool isGet;
    s32 i = 0;
    for (;;) {
        sead::FormatFixedSafeString<32> flagName("\203\122\203\214\203\116\203\147\203\122\203\103\203\223\216\346\223\276\215\317[%d]" /* コレクトコイン取得済[%d] */, i);
        const char* flagNameStr = flagName.cstr();
        isGet = (((u32)mCourseNum > (u32)courseIndex ? &mCourses[courseIndex] : mCourses)->mFlags)->isOn(flagNameStr);
        if (isGet) {
            i++;
            if (i < 3) continue;
            break;
        }
        return isGet;
    }
    isGet = true;
    return isGet;
}

s32 rp::calcClearedCourseNum()
{
    s32 courseId[2];
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    s32 clearedNum = 0;
    s32 courseIndex = clearedNum;
    if (currentFile->mCourseNum > 0) {
        do {
            new (courseId) CourseId(courseIndex);
            bool isStageCourse = ((CourseId*)courseId)->isStage();
            if (isStageCourse) {
                GameDataCourse* course = (u32)currentFile->mCourseNum > (u32)courseIndex ? &currentFile->mCourses[courseIndex] : currentFile->mCourses;
                if (course->mState == 2) clearedNum++;
            }
            courseIndex++;
        } while (currentFile->mCourseNum > courseIndex);
    }
    return clearedNum;
}

bool rp::isGetAllCollectCoinInWorld(s32 worldIndex)
{
    return getGameDataHolder()->getCurrentFile()->isGetAllCollectCoinInWorld(worldIndex);
}

bool GameDataFile::isGetAllCollectCoinInWorld(s32 worldIndex)
{
    s32 courseId[2];
    bool isGet;
    s32 courseNum = mCourseList->getCourseNum(worldIndex);
    s32 firstIndex = mCourseList->calcSerialIndex(worldIndex, 0);
    for (s32 i = 0; i < courseNum; i++) {
        field<s32>(courseId, 0x0) = worldIndex;
        field<s32>(courseId, 0x4) = i;
        bool isStageCourse = ((CourseId*)courseId)->isStage();
        if (isStageCourse && !((CourseId*)courseId)->isChampionship()) {
            s32 courseIndex = firstIndex + i;
            for (s32 j = 0; j < 3; j++) {
                sead::FormatFixedSafeString<32> flagName("\203\122\203\214\203\116\203\147\203\122\203\103\203\223\216\346\223\276\215\317[%d]" /* コレクトコイン取得済[%d] */, j);
                const char* flagNameStr = flagName.cstr();
                isGet = (((u32)mCourseNum > (u32)courseIndex ? &mCourses[courseIndex] : mCourses)->mFlags)->isOn(flagNameStr);
                if (!isGet) return isGet;
            }
        }
    }
    isGet = true;
    return isGet;
}

bool rp::isGetMysteryBoxCollectCoin(s32 stageType, s32 coinIndex)
{
    s32 isGet;
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    if (stageType >= 0x14) {
        s32 longBoxFlag = lsl(1, stageType - 0x14);
        if (coinIndex == 0) {
            s32 isGetFirst = currentFile->mMysteryBoxLongCoinFlags & longBoxFlag;
            if (isGetFirst == 0) return isGetFirst;
        } else {
            if (coinIndex != 1) {
                isGet = 0;
                return isGet;
            }
            isGet = currentFile->mMysteryBoxLongCoinFlags2 & longBoxFlag;
            if (isGet == 0) return isGet;
        }
    } else {
        isGet = currentFile->mMysteryBoxCoinFlags & lsl(1, stageType);
        if (isGet == 0) return isGet;
    }
    isGet = 1;
    return isGet;
}

s32 GameDataFile::calcLuigiAppearCourseIndex()
{
    return mCourseList->calcSerialIndex(9, 7);
}

s32 GameDataFile::calcLastCastleIndex()
{
    return mCourseList->calcSerialIndex(16, 7);
}
