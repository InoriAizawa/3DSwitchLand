#pragma once

#include "Types.hpp"

struct S_002BA7F0;
struct S_002BA97C;
struct S_002C0FA4_4;
namespace nw { namespace snd { class Sound3DActor; } }
namespace nw { namespace snd { class Sound3DManager; } }
namespace nw { namespace snd { class SoundArchivePlayer; } }

// 0xc bytes, as far as is known
struct S_002BA97C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002C0FA4_4
{
    S_002C0FA4_4* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_002BA7F0
{
    s32* unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
};

namespace nw { namespace snd { void initializeSound3DActor(nw::snd::Sound3DActor* actor, nw::snd::SoundArchivePlayer* archivePlayer, nw::snd::Sound3DManager* manager); } } // 002BA7F0
