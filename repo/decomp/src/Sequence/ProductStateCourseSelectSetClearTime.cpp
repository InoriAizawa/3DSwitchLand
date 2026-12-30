#include "Layout/StageClearInfo.hpp"
#include "Save/CoinNum.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Types.hpp"

void ProductStateCourseSelect::setClearTime(s32 clearTime, bool isBestTime)
{
    StageClearInfo* stageClearInfo = mStageClearInfo;
    stageClearInfo->mClearTime = clearTime;
    stageClearInfo->mIsBestTime = isBestTime;
}

s32 StageClearInfo::setTimeLeft(s32 timeLeft, s32 playerLeftNum)
{
    mTimeLeft = timeLeft;
    s32 v = (s32)(((s64)0x66666667 * timeLeft) >> 32);
    mCoinCountStep = 0;
    mPlayerLeftNum = playerLeftNum;
    s32 v3 = (s32)(((s64)0x51EB851F * (rp::getCoinNum() + ((v >> 2) - (v >> 0x1F)))) >> 32);
    return (v3 >> 5) - (v3 >> 0x1F);
}
