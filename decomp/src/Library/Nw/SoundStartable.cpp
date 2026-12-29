#include "Library/Nw/SoundStartable.hpp"

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/SoundActor.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/SoundStartResult.hpp"
#include "Types.hpp"

SoundStartResult nw::snd::startSoundByLabel(nw::snd::SoundArchivePlayer* player, nw::snd::SoundHandle* handle, const char* label, nw::snd::SoundStartInfo* startInfo)
{
    u32 soundId = player->getSoundId(label);
    if ((s32)soundId == -1) return (SoundStartResult)2;
    s32 v2 = (u8)player->setupSound(handle, soundId, false, startInfo);
    if (v2 == 0) {
        nw::snd::internal::BasicSound* sound = handle->mSound;
        if (sound) sound->startPrepared();
        v2 = 0;
    }
    return (SoundStartResult)(u8)v2;
}

SoundStartResult nw::snd::startSound(nw::snd::SoundActor* actor, nw::snd::SoundHandle* handle, u32 soundId, nw::snd::SoundStartInfo* startInfo)
{
    s32 v2 = (u8)actor->setupSound(handle, soundId, false, startInfo);
    if (v2 != 0) return (SoundStartResult)v2;
    nw::snd::internal::BasicSound* sound = handle->mSound;
    if (sound) sound->startPrepared();
    return cSoundStartResult_Success;
}

SoundStartResult nw::snd::prepareSoundByLabel(nw::snd::SoundArchivePlayer* player, nw::snd::SoundHandle* handle, const char* label, nw::snd::SoundStartInfo* startInfo)
{
    u32 soundId = player->getSoundId(label);
    if ((s32)soundId != -1) return (SoundStartResult)(u8)player->setupSound(handle, soundId, false, startInfo);
    return (SoundStartResult)2;
}
