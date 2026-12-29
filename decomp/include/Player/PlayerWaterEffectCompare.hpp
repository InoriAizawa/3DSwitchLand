#pragma once

#include "Types.hpp"

class EffectObjBreathBubble;
class EffectObjWaterColumn;
struct S_0039B11C;
struct S_0039B11C_;
struct S_0039B16C;
struct S_0039B16C_;

// 0x55 bytes, as far as is known
struct S_0039B11C
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x55 bytes, as far as is known
struct S_0039B11C_
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x55 bytes, as far as is known
struct S_0039B16C
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x55 bytes, as far as is known
struct S_0039B16C_
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

namespace rp { s32 compareWaterColumn(EffectObjWaterColumn* a, EffectObjWaterColumn* b); } // 0039B11C
namespace rp { s32 compareBreathBubble(EffectObjBreathBubble* a, EffectObjBreathBubble* b); } // 0039B16C
