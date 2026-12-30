#pragma once

#include "Types.hpp"

struct S_001E56A8;

// 0x8 bytes, as far as is known
struct S_001E56A8
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

namespace al { u32* findCommandListEnd(u32* start, u32* end); } // 001E56A8
