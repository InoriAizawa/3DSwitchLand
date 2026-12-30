#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundPlayer.hpp"
#include "Library/Sead/AudioMgr.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/AudioPlayerBase.hpp"
#include "Library/Sead/AudioStopperCtrTypes.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void sead::AudioStopperCtr::initialize(sead::AudioMgr* audioMgr)
{
    mAudioMgr = audioMgr;
}

void sead::AudioPlayer::stopAll(s32 fadeFrames)
{
    s32 soundPlayerNum = nw::snd::SoundArchivePlayer::mSoundPlayerCount;
    if (soundPlayerNum != 0) {
        for (s32 i = 0; (u32)soundPlayerNum > (u32)i; i++) {
            (((nw::snd::SoundArchivePlayer&)*this).getSoundPlayer(i + 0x4000000))->stopAllSound(fadeFrames);
        }
    }
}

void sead::AudioStopperCtr::calc()
{
    f32 target;
    if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
    s32 counter = sHardwareManager.mMasterVolume.mCounter;
    s32 frame = sHardwareManager.mMasterVolume.mFrame;
    if (counter >= frame) {
        target = sHardwareManager.mMasterVolume.mTarget;
    } else {
        f32 origin = sHardwareManager.mMasterVolume.mOrigin;
        target = (sHardwareManager.mMasterVolume.mTarget - origin) * (f32)counter / (f32)frame + origin;
    }
    u8 muteState = mMuteState;
    if (muteState == 1) {
        if (target == 0.0f) {
            mMuteState = 2;
            return;
        }
    } else if (muteState == 2) {
        return;
    }
    if (mStopState == 1 && target == 0.0f) {
        sead::AudioPlayerBase* audioPlayer = mAudioMgr->mAudioPlayer;
        sead::AudioPlayer* player = sead::DynamicCast<sead::AudioPlayer>(audioPlayer);
        player->stopAll(0);
        mStopState = 2;
    }
}

sead::AudioStopperCtr::AudioStopperCtr()
{
    mStopState = 0;
    mMuteState = 0;
    unkC = 1.0f;
}

void sead::AudioStopperCtr::vf04()
{
    operator delete(this);
}

bool sead::AudioStopperCtr::isAnyModuleStopping()
{
    sead::AudioMgr* audioMgr = mAudioMgr;
    if (audioMgr->mModuleNum != 0) {
        s32 moduleListOffset = audioMgr->mModuleListOffset;
        s32 module = (s32)((u8*)audioMgr->mModuleList.mNext + -moduleListOffset);
        for (;;) {
            sead::ListNode* listNode = &mAudioMgr->mModuleList;
            if (module == (s32)((u8*)listNode + -field<s32>(listNode, 0xC))) return false;
            if (vcall<s32>(module, 0x24) != 0) break;
            module = field<s32>(module, moduleListOffset + 0x4) - moduleListOffset;
        }
        return true;
    }
    return false;
}

bool sead::AudioStopperCtr::isStopping()
{
    bool result;
    if (mStopState == 0) {
        result = isAnyModuleStopping();
        if (!result) return result;
    }
    result = true;
    return result;
}
