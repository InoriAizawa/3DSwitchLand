#include "Library/Audio/BgmLineParts.hpp"

#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineInfo.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Audio/BgmPlayParamList.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__BgmLineNrvWait.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::BgmLine::update()
{
    bool isActive = mIsActive;
    if (!isActive && mIsPrevActive) {
        mIsJustEnded = true;
    } else {
        mIsJustEnded = false;
    }
    mIsPrevActive = isActive;
    if (!isActive) return;
    mPlayer->update();
    if (mPlayer->isEnded()) mIsActive = false;
    updateNerve();
}

al::BgmLine::BgmLine(al::BgmLineInfo* info, al::BgmPlayParamList* playParamList)
{
    mPlayer = NULL;
    mInfo = info;
    mIsActive = false;
    mIsPrevActive = false;
    mIsJustEnded = false;
    mStopFrames = 0;
    mStartDelay = 0;
    mNextKind = NULL;
    mKind = NULL;
    mPauseCtrl = NULL;
    al::BgmLinePlayer* player = new al::BgmLinePlayer();
    mPlayer = player;
    field<s32>(player, 0x30) = (s32)playParamList;
    mPauseCtrl = new al::BgmPauseCtrl(mPlayer);
    initNerve(&sBgmLineNrvWait, 0);
}

// Has ended by itself, without being stopped.
bool al::BgmLinePlayer::isEnded()
{
    s32 isEnd;
    if (!mSoundHandle->isAttachedSound() && !mIsStopped && mPlayParam) {
        isEnd = 1;
    } else {
        isEnd = 0;
    }
    return isEnd;
}
