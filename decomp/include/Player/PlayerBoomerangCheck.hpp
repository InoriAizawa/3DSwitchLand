#pragma once

#include "Types.hpp"

class PlayerBindPuppet;
struct S_002CECC0;
struct S_002CECC0_28;
struct S_002CECC0_28_74;
struct S_002CECC0_28_74_40;
struct S_002CED04;
struct S_002CED04_0;
namespace al { class HitSensor; }

// 0x2c bytes, as far as is known
struct S_002CECC0
{
    u8 unk0[0x28];
    S_002CECC0_28* unk28; // 28
};

// 0x78 bytes, as far as is known
struct S_002CECC0_28
{
    u8 unk0[0x74];
    S_002CECC0_28_74* unk74; // 74
};

// 0x44 bytes, as far as is known
struct S_002CECC0_28_74
{
    u8 unk0[0x40];
    S_002CECC0_28_74_40* unk40; // 40
};

// 0x4 bytes, as far as is known
struct S_002CECC0_28_74_40
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002CED04
{
    S_002CED04_0* unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_002CED04_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

namespace rp { bool isPlayerBoomerang(al::HitSensor* playerSensor); } // 002CECC0
namespace rp { bool isPlayerPropellerGlide(al::HitSensor* playerSensor); } // 002CECE4
namespace rp { bool isPuppetJumpTriggered(PlayerBindPuppet* puppet); } // 002CED04
