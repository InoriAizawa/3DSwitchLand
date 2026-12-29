#pragma once

#include "Types.hpp"

struct S_00138CC8_34;
struct S_00138CC8_C;

// 0x4 bytes, as far as is known
struct S_00138CC8_C
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_00138CC8_34
{
    u8 unk0[0x4];
    u8 unk4; // 4
    u8 unk5[0x1b];
};

namespace rp { bool addCoin_00138B60(); } // 00138B60
namespace rp { void addCourseMissCount(); } // 00138BC8
namespace rp { void subPlayerLeftNum(); } // 00138C38
namespace rp { void addPlayerLeft(s32 num); } // 00138C7C
