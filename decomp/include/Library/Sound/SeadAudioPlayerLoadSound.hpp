#pragma once

#include "Types.hpp"

struct S_002D5A18;
struct S_002D5A18_14;
struct S_002D5A18_14_0;
namespace al { class SeadAudioPlayer; }

// 0x18 bytes, as far as is known
struct S_002D5A18
{
    u8 unk0[0x14];
    S_002D5A18_14* unk14; // 14
};

// 0x3c bytes, as far as is known
struct S_002D5A18_14_0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x4 bytes, as far as is known
struct S_002D5A18_14
{
    S_002D5A18_14_0* unk0; // 0
};

namespace al { bool loadSeadSound(al::SeadAudioPlayer* player, s32 itemId, s32 loadFlag); } // 002D5A18
