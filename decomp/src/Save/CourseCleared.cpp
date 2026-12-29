#include "Save/CourseCleared.hpp"

#include "Layout/FileInfo.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Types.hpp"

void setCourseCleared(s32 serialIndex)
{
    getGameDataHolder()->getCurrentFile()->setCourseCleared(serialIndex);
}

void GameDataFile::setCourseCleared(s32 courseIndex)
{
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    courses->mState = 2;
}

s32 PlaySession::getMissNum()
{
    s32 missNum = mMissNum;
    if (missNum < 0) {
        missNum = 0;
    } else if (0xFFFF < missNum) {
        missNum = 0xFFFF;
    }
    return missNum;
}

void PlaySession::onFlag(const char* flagName)
{
    mFlags->on(flagName);
}
