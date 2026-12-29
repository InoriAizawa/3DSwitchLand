#include "Save/CourseState.hpp"

#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool isCourseClosed(s32 courseIndex)
{
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    GameDataCourse* courses = currentFile->mCourses;
    if ((u32)currentFile->mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    return courses->mState == 0 ? 1 : 0;
}

bool GameDataFile::isCourseNew(s32 courseIndex)
{
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    s32 state = courses->mState;
    if (state != 1) state = 0;
    return state;
}

bool rp::isGetCollectCoin(s32 courseIndex, s32 coinIndex)
{
    return getGameDataHolder()->getCurrentFile()->isGetCollectCoin(courseIndex, coinIndex);
}

bool GameDataFile::isGetCollectCoin(s32 courseIndex, s32 coinIndex)
{
    sead::FormatFixedSafeString<32> flagName("\203\122\203\214\203\116\203\147\203\122\203\103\203\223\216\346\223\276\215\317[%d]" /* コレクトコイン取得済[%d] */, coinIndex);
    const char* flagNameStr = flagName.cstr();
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    return courses->mFlags->isOn(flagNameStr);
}

bool rp::isLuigiUnlocked()
{
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    s32 castleIndex = currentFile->mCourseList->calcSerialIndex(9, 7);
    GameDataCourse* course = (u32)currentFile->mCourseNum > (u32)castleIndex ? &currentFile->mCourses[castleIndex] : currentFile->mCourses;
    return course->mState == 2 ? 1 : 0;
}
