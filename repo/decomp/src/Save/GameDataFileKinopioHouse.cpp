#include "Save/GameDataFileKinopioHouse.hpp"

#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void GameDataFile::refillKinopioHousePresents()
{
    s32 courseId[2];
    for (s32 i = 0; mCourseNum > i; i++) {
        new (courseId) CourseId(i);
        bool isPresent = ((CourseId*)courseId)->isKinopioHousePresent();
        if (isPresent) (((u32)mCourseNum > (u32)i ? &mCourses[i] : NULL)->mKinopioHousePresent)->refill();
    }
}

void getStageBestTimes(u16* bestTimes)
{
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    u16* time = bestTimes;
    for (s32 i = 0; currentFile->mCourseNum > i; i++) {
        bool isStage = currentFile->mCourseList->isStage(i);
        if (isStage) {
            *time = ((u32)currentFile->mCourseNum > (u32)i ? &currentFile->mCourses[i] : NULL)->mBestTime;
            time = &time[1];
        }
    }
}
