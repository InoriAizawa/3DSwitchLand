#include "Save/PlaySessionClear.hpp"

#include "Layout/FileInfo.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Save/GameDataFlag.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Types.hpp"

void GameDataFile::resetPowerUp()
{
    mPowerUp = 0;
}

void GameDataFile::setCoinNum(s32 coinNum)
{
    if (coinNum < 0) {
        coinNum = 0;
    } else if (coinNum > 0x63) {
        coinNum = 0x63;
    }
    mCoinNum = coinNum;
}

void rp::clearPlaySession()
{
    getPlaySession()->clear();
}

void PlaySession::clear()
{
    mCoinNum = 0;
    mPowerUp = 0;
    mStockItem = 0;
    mCollectCoins[0] = false;
    mKeptCollectCoins[0] = false;
    mCollectCoins[1] = false;
    mKeptCollectCoins[1] = false;
    mCollectCoins[2] = false;
    mKeptCollectCoins[2] = false;
    mCheckpointIndex = 0;
    mTimeLeft = 0;
    mElapsedTime = 0;
    mDemoStageName = NULL;
    mCourseIndex = -1;
    mMissNum = 0;
    mFlags->clear();
    mMysteryBox = NULL;
    mKinopioHousePresent = NULL;
}

void rp::keepCollectCoins()
{
    getPlaySession()->keepCollectCoins();
}

void PlaySession::keepCollectCoins()
{
    if (mCollectCoins[0]) mKeptCollectCoins[0] = true;
    if (mCollectCoins[1]) mKeptCollectCoins[1] = true;
    if (mCollectCoins[2]) mKeptCollectCoins[2] = true;
}
