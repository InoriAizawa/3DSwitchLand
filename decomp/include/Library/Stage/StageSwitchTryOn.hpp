#pragma once

#include "Types.hpp"

class PlayerBindPuppet;
struct S_0026FAE8;
struct S_0026FAE8_0;
struct S_0026FAF4_0;
namespace al { class IUseStageSwitch; }

// 0x4 bytes, as far as is known
struct S_0026FAE8
{
    S_0026FAE8_0* unk0; // 0
};

// 0x54 bytes, as far as is known
struct S_0026FAE8_0
{
    u8 unk0[0x50];
    s32 unk50; // 50
};

// 0x30 bytes, as far as is known
struct S_0026FAF4_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

namespace al { void tryOnStageSwitchA(al::IUseStageSwitch* user); } // 0026FA74
namespace rp { bool isPuppetActionEnd(PlayerBindPuppet* puppet); } // 0026FAE8
namespace rp { void movePuppetOnGround(PlayerBindPuppet* puppet); } // 0026FAF4
