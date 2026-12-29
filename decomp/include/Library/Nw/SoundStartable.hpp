#pragma once

#include "Library/Nw/SoundStartResult.hpp"
#include "Types.hpp"

struct S_002BB2D4_0;
namespace nw { namespace snd { class SoundActor; } }
namespace nw { namespace snd { class SoundArchivePlayer; } }
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class SoundStartInfo; } }

// What differs from the sound archive when a sound is started; the bits of mEnableFlag tell what is given (1 start offset, 2 player, 4 priority, 8 actor player, 16 sequence data and banks).
// 0x30 bytes, as far as is known
class nw::snd::SoundStartInfo
{
public:
    SoundStartInfo(); // 001CB694

    u32 mEnableFlag; // 0
    s32 mStartOffsetType; // 4
    s32 mStartOffset; // 8
    s32 mPlayerId; // C
    s32 mPlayerPriority; // 10
    s32 mActorPlayerId; // 14
    void* mSequenceData; // 18
    const char* mStartLabel; // 1C
    s32 mBankIds[4]; // 20
};

// 0x10 bytes, as far as is known
struct S_002BB2D4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

namespace nw { namespace snd { SoundStartResult startSoundByLabel(nw::snd::SoundArchivePlayer* player, nw::snd::SoundHandle* handle, const char* label, nw::snd::SoundStartInfo* startInfo); } } // 002BB2D4
namespace nw { namespace snd { SoundStartResult startSound(nw::snd::SoundActor* actor, nw::snd::SoundHandle* handle, u32 soundId, nw::snd::SoundStartInfo* startInfo); } } // 002BB34C
namespace nw { namespace snd { SoundStartResult prepareSoundByLabel(nw::snd::SoundArchivePlayer* player, nw::snd::SoundHandle* handle, const char* label, nw::snd::SoundStartInfo* startInfo); } } // 002BB390
