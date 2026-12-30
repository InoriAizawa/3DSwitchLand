#pragma once

#include "Types.hpp"

struct S_002CF64C;
struct S_002CF64C_28;
struct S_002CF64C_28_74;
struct S_002CF64C_28_74_40;
namespace al { class HitSensor; }

// 0x2c bytes, as far as is known
struct S_002CF64C
{
    u8 unk0[0x28];
    S_002CF64C_28* unk28; // 28
};

// 0x78 bytes, as far as is known
struct S_002CF64C_28
{
    u8 unk0[0x74];
    S_002CF64C_28_74* unk74; // 74
};

// 0x44 bytes, as far as is known
struct S_002CF64C_28_74
{
    u8 unk0[0x40];
    S_002CF64C_28_74_40* unk40; // 40
};

// 0x4 bytes, as far as is known
struct S_002CF64C_28_74_40
{
    s32 unk0; // 0
};

namespace rp { bool isPlayerRaccoonDogSpecial(al::HitSensor* playerSensor); } // 002CF64C
