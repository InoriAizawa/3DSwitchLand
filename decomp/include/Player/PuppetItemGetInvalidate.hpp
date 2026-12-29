#pragma once

#include "Types.hpp"

class PlayerBindPuppet;
struct S_002CF114;
struct S_002CF114_0;

// 0x4 bytes, as far as is known
struct S_002CF114
{
    S_002CF114_0* unk0; // 0
};

// 0x48 bytes, as far as is known
struct S_002CF114_0
{
    u8 unk0[0x44];
    s32 unk44; // 44
};

namespace rp { void invalidatePuppetItemGet(PlayerBindPuppet* puppet); } // 002CF114
namespace al { bool isCameraRotatorNeutral(); } // 002CF120
