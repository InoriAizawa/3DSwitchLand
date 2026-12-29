#pragma once

#include "Types.hpp"

struct S_001E5F04_10;
struct S_001E5F04_C;
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_001E5F04_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E5F04_10
{
    s32 unk0; // 0
};

namespace al { bool tryStartMclAnimIfNotPlaying(al::LiveActor* actor, const char* animName); } // 001E5EB4
