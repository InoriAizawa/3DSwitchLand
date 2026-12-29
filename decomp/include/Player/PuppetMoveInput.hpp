#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
struct S_002CF9A0;
struct S_002CF9A0_0;

// 0x4 bytes, as far as is known
struct S_002CF9A0
{
    S_002CF9A0_0* unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_002CF9A0_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

namespace rp { sead::Vector3f& getPuppetMoveInput(PlayerBindPuppet* puppet); } // 002CF9A0
