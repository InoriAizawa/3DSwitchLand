#include "Save/GameDataFileCoin.hpp"

#include "Layout/FileInfo.hpp"
#include "Raw.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Types.hpp"

// True when the hundredth coin makes a 1-up; a demo stage counts for itself.
bool rp::addCoin_00138B60()
{
    s32 isOneUp;
    PlaySession* playSession = getPlaySession();
    if (playSession->mDemoStageName) return getPlaySession()->addCoin();
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    s32 coinNum = (s8)((u8)currentFile->mCoinNum + 1);
    currentFile->mCoinNum = coinNum;
    if (coinNum > 0x63) {
        currentFile->mCoinNum = 0;
        isOneUp = 1;
    } else {
        isOneUp = 0;
    }
    return isOneUp;
}

void rp::addCourseMissCount()
{
    PlaySession* playSession = getPlaySession();
    s32 checkpointIndex = playSession->mCheckpointIndex;
    PlaySession* playSession2 = getPlaySession();
    s32 courseIndex = playSession2->mCourseIndex;
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    GameDataCourse* courses = currentFile->mCourses;
    if ((u32)currentFile->mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    s32 v = (s32)((u8*)courses + checkpointIndex * 2);
    s32 missNum = field<u16>(v, 0xC) + 1;
    if (missNum < 0) {
        missNum = 0;
    } else if (0xFFFF < missNum) {
        missNum = 0xFFFF;
    }
    field<u16>(v, 0xC) = missNum;
}

void rp::subPlayerLeftNum()
{
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    s32 playerLeft = currentFile->mPlayerLeft - 1;
    if (playerLeft < 0) {
        playerLeft = 0;
    } else if (0x456 < playerLeft) {
        playerLeft = 0x456;
    }
    currentFile->mPlayerLeft = playerLeft;
}

void rp::addPlayerLeft(s32 num)
{
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    s32 playerLeft = num + currentFile->mPlayerLeft;
    if (playerLeft < 0) {
        playerLeft = 0;
    } else if (0x456 < playerLeft) {
        playerLeft = 0x456;
    }
    currentFile->mPlayerLeft = playerLeft;
}

void GameDataFile::setPhoto(s32 photoIndex)
{
    mPhotoFlags |= lsl(1, photoIndex);
}
