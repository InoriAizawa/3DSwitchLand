#include "Library/Nw/SoundActor.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/SoundStartResult.hpp"
#include "Library/Nw/SoundStartable.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Raw.hpp"
#include "Types.hpp"

SoundStartResult nw::snd::SoundActor::setupSoundWithInfo(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::SoundStartInfo* startInfo, bool* isHold)
{
    if (mIsInitialized) return (SoundStartResult)(u8)mSoundArchivePlayer->setupSoundImpl(handle, soundId, NULL, this, *isHold, startInfo);
    return cSoundStartResult_ActorNotReady;
}

u32 nw::snd::SoundActor::getSoundId(const char* label)
{
    if (!mIsInitialized) return -1;
    nw::snd::SoundArchivePlayer* soundArchivePlayer = mSoundArchivePlayer;
    return soundArchivePlayer->getSoundId(label);
}

SoundStartResult nw::snd::SoundActor::setupSound(nw::snd::SoundHandle* handle, u32 soundId, bool isHold, nw::snd::SoundStartInfo* startInfo)
{
    s32 bc[1];
    field<s32>(bc, 0x0) = isHold;
    return (SoundStartResult)(u8)setupSoundWithInfo(handle, soundId, startInfo, (bool*)bc);
}

SoundStartResult nw::snd::SoundActor::setupSoundWithAmbientInfo(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::SoundStartInfo* startInfo, nw::snd::internal::AmbientInfo* ambientInfo, bool* isHold)
{
    if (mIsInitialized) return (SoundStartResult)(u8)mSoundArchivePlayer->setupSoundImpl(handle, soundId, ambientInfo, this, *isHold, startInfo);
    return cSoundStartResult_ActorNotReady;
}
