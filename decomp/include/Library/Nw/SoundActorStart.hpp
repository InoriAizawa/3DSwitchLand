#pragma once

#include "Types.hpp"

struct S_001E6E14_0;
namespace nw { namespace snd { class SoundActor; } }
namespace nw { namespace snd { class SoundHandle; } }

// 0xc bytes, as far as is known
struct S_001E6E14_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

namespace nw { namespace snd { bool startActorSound(nw::snd::SoundActor* actor, nw::snd::SoundHandle* handle, u32 soundId, void* startInfo); } } // 001E6E14
