#pragma once

#include "Library/Nw/SoundActorStop.hpp"
#include "Library/Nw/SoundStartResult.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundActor; } }
namespace nw { namespace snd { class SoundArchivePlayer; } }
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class SoundStartInfo; } }
namespace nw { namespace snd { namespace internal { class AmbientInfo; } } }

// 0x58 bytes
class nw::snd::SoundActor
{
public:
    SoundActor(); // 002B9D40
    virtual ~SoundActor(); // 002B9D9C v00
    virtual SoundStartResult setupSound(nw::snd::SoundHandle* handle, u32 soundId, bool isHold, nw::snd::SoundStartInfo* startInfo); // 002B9C4C v08
    virtual u32 getSoundId(const char* label); // 002B9C28 v0C
    virtual SoundStartResult setupSoundWithInfo(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::SoundStartInfo* startInfo, bool* isHold); // 002B9B9C v10
    virtual SoundStartResult setupSoundWithAmbientInfo(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::SoundStartInfo* startInfo, nw::snd::internal::AmbientInfo* ambientInfo, bool* isHold); // 002B9C80 v14
    void initialize(s32 archivePlayer); // 002B9B48
    void stopAllSound(s32 fadeFrames); // 002B9BF8
    void finalize(); // 002B9CD8

    nw::snd::SoundArchivePlayer* mSoundArchivePlayer; // 4
    nw::snd::internal::ExternalSoundPlayer mExternalSoundPlayers[4]; // 8
    f32 mVolume; // 48
    f32 mPitch; // 4C
    f32 mPan; // 50
    bool mIsInitialized; // 54
    bool mIsFinalized; // 55
    u8 unk56[0x2];
};
