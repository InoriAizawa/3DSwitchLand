#include "Library/Audio/BgmBeatCounter.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Audio/BgmPlayParamList.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D6C20[];

al::BgmTrackCtrl::BgmTrackCtrl(nw::snd::SoundHandle* soundHandle)
{
    mSoundHandle = soundHandle;
    mState = NULL;
    unk0 = (s32)data_003D6C20;
    mPrevState = NULL;
    mIsInWater = false;
    mIsUseHeadPhone = false;
    void* p = operator new(16);
    if (p) {
        field<s32>(p, 0x0) = -1;
        field<s32>(p, 0x4) = -1;
        field<s32>(p, 0x8) = -1;
        field<s32>(p, 0xC) = -1;
    } else {
        p = NULL;
    }
    mState = (al::BgmTrackState*)p;
    void* p2 = operator new(16);
    if (p2) {
        field<s32>(p2, 0x0) = -1;
        field<s32>(p2, 0x4) = -1;
        field<s32>(p2, 0x8) = -1;
        field<s32>(p2, 0xC) = -1;
    }
    mPrevState = (al::BgmTrackState*)p2;
}

al::BgmLinePlayer::BgmLinePlayer()
{
    mVolumeRate = 1.0f;
    mSoundHandle = NULL;
    mBeatCounter = NULL;
    mTrackCtrl = NULL;
    mIsPrepared = false;
    mTempoMode = 0;
    mFxSend = 0.0f;
    mLpfFreq = 0.0f;
    mIsStopped = false;
    mPlayParam = NULL;
    mIsHurryUp = false;
    mIsInWater = false;
    mIsStartFromFirstBeat = false;
    mPlayParamList = NULL;
    void* p = operator new(4);
    if (p) field<s32>(p, 0x0) = 0;
    mSoundHandle = (nw::snd::SoundHandle*)p;
    mBeatCounter = new al::BgmBeatCounter(&mPlayParam);
    mTrackCtrl = new al::BgmTrackCtrl(mSoundHandle);
}
