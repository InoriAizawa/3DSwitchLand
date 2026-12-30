#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/SoundStartResult.hpp"
#include "Library/Nw/SoundStartable.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Sead/AudioMgr.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/AudioStopper.hpp"
#include "Library/Sead/TickTime.hpp"
#include "Raw.hpp"
#include "Types.hpp"

u32 nw::snd::SoundArchivePlayer::getSoundId(const char* label)
{
    return mSoundArchive->getItemId(label);
}

SoundStartResult sead::AudioPlayer::setupSound(nw::snd::SoundHandle* handle, u32 soundId, bool isHold, nw::snd::SoundStartInfo* startInfo)
{
    s32 result;
    sead::AudioStopper* audioStopper = sAudioMgrInstance->mAudioStopper;
    if (vcall<s32>(audioStopper, 0x14) != 0) {
        result = 128;
    } else {
        result = (u8)((nw::snd::SoundArchivePlayer&)*this).nw::snd::SoundArchivePlayer::setupSound(handle, soundId, isHold, startInfo);
    }
    return (SoundStartResult)result;
}
