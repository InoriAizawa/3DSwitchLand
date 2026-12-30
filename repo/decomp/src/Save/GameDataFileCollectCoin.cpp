#include "Save/GameDataFileCollectCoin.hpp"

#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Raw.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Types.hpp"

s32 GameDataFile::getGoalHeightRate(s32 courseIndex)
{
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    s32 goalHeightRate = courses->mGoalHeightRate;
    if (goalHeightRate < 0) {
        goalHeightRate = 0;
    } else if (goalHeightRate > 0x64) {
        goalHeightRate = 0x64;
    }
    return goalHeightRate;
}

bool isOpenableByCollectCoin(s32 courseIndex)
{
    return getGameDataHolder()->getCurrentFile()->isOpenableByCollectCoin(courseIndex);
}

bool GameDataFile::isOpenableByCollectCoin(s32 courseIndex)
{
    s32 isOpenable;
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    if (courses->mState == 0) {
        s32 needCoinNum = mCourseList->getCollectCoinNum(courseIndex);
        s32 haveCoinNum = mCollectCoinNum;
        if (haveCoinNum < 0) {
            haveCoinNum = 0;
        } else if (0x3E7 < haveCoinNum) {
            haveCoinNum = 0x3E7;
        }
        if (haveCoinNum >= needCoinNum) {
            isOpenable = 1;
            return isOpenable;
        }
    }
    isOpenable = 0;
    return isOpenable;
}

s32 rp::getStartPlayerFigure()
{
    PlaySession* playSession = getPlaySession();
    if (!playSession->mDemoStageName) return getGameDataHolder()->getCurrentFile()->getPowerUp();
    PlaySession* playSession2 = getPlaySession();
    return playSession2->mPowerUp;
}

s32 GameDataFile::getPowerUp()
{
    s32 powerUp = mPowerUp;
    if (powerUp == 6) {
        powerUp = 0;
    } else if ((u32)powerUp > 5) {
        powerUp = 5;
    }
    return powerUp;
}

bool rp::isGotCollectCoin(s32 index)
{
    return getPlaySession()->isKeptCollectCoin(index);
}

bool PlaySession::isKeptCollectCoin(s32 index)
{
    if (index < 0) {
        index = 0;
    } else if (index > 2) {
        index = 2;
    }
    return mKeptCollectCoins[index];
}

void GameDataFile::onCourseFlag(s32 courseIndex, const char* name)
{
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    courses->mFlags->on(name);
}

s32 rp::getStageTimeLeft()
{
    return getPlaySession()->getTimeLeft();
}
