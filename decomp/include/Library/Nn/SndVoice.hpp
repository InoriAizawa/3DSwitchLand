#pragma once

#include "Types.hpp"

struct S_001F81F4_24;
struct S_001F81F4_24_28;
struct S_001F8310_12F0;
struct S_001F8310_12F8;
namespace nn { namespace snd { class Voice; } }

// 0xa00 bytes, as far as is known
struct S_001F8310_12F0
{
    u8 unk0[0xa00];
};

// 0xa00 bytes, as far as is known
struct S_001F8310_12F8
{
    u8 unk0[0xa00];
};

// 0x2c bytes, as far as is known
struct S_001F81F4_24
{
    u8 unk0[0x28];
    nn::snd::Voice* unk28; // 28
};

// 0x28 bytes, as far as is known
struct S_001F81F4_24_28
{
    u8 unk0[0x24];
    s32 unk24; // 24
};
