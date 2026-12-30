#include "Library/Sead/AudioInitializerBase.hpp"
#include "Library/Sead/AudioMgr.hpp"
#include "Library/Sead/AudioPlayerBase.hpp"
#include "Library/Sead/AudioStopper.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void sead::AudioMgr::finalize()
{
    if (mIsInitialized) {
        sead::AudioPlayerBase* audioPlayer = mAudioPlayer;
        if (audioPlayer) vcall<void>(audioPlayer, 0x8);
        sead::AudioInitializer* initializer = mInitializer;
        if (initializer) initializer->vf14();
        if (mModuleNum != 0) {
            sead::ListNode* next = mModuleList.mNext;
            s32 moduleListOffset = mModuleListOffset;
            for (;;) {
                s32 module = (s32)((u8*)next + -moduleListOffset);
                if (module == (s32)((u8*)this + -mModuleListOffset + 0x24)) break;
                vcall<void>(module, 0x10);
                next = (sead::ListNode*)field<s32>(module, moduleListOffset + 0x4);
            }
        }
        sead::AudioSystemCtr* audioSystem = mAudioSystem;
        if (audioSystem) audioSystem->finalize();
        mIsInitialized = false;
    }
}

sead::AudioMgr::~AudioMgr()
{
    finalize();
    sead::AudioSystemCtr* audioSystem = mAudioSystem;
    if (audioSystem) {
        delete audioSystem;
        mAudioSystem = NULL;
    }
    sead::AudioPlayerBase* audioPlayer = mAudioPlayer;
    if (audioPlayer) {
        operator delete(audioPlayer);
        mAudioPlayer = NULL;
    }
    sead::AudioStopper* audioStopper = mAudioStopper;
    if (audioStopper) {
        audioStopper->vf04();
        mAudioStopper = NULL;
    }
}
