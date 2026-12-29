#pragma once

#include "Types.hpp"

struct S_001E5E30;
struct S_001E5E30_0;
namespace al { class IUseAudioKeeper; }

// 0x4 bytes, as far as is known
struct S_001E5E30
{
    S_001E5E30_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001E5E30_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

namespace al { void stopAllSe(al::IUseAudioKeeper* user, s32 fadeFrames); } // 001E5E30
