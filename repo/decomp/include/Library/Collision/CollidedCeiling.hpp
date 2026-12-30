#pragma once

#include "Types.hpp"

struct S_00262DCC;
struct S_00262DDC;
struct S_00262DDC_28;
struct S_00262DDC_28_0;
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0xc bytes, as far as is known
struct S_00262DCC
{
    u8 unk0[0xc];
};

// 0x2c bytes, as far as is known
struct S_00262DDC
{
    u8 unk0[0x28];
    S_00262DDC_28* unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_00262DDC_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_00262DDC_28
{
    S_00262DDC_28_0* unk0; // 0
};

namespace al { bool isCollidedCeiling(al::LiveActor* actor); } // 00262DA8
namespace al { bool sendMsgPlayerFireBallAttack(al::HitSensor* receiver, al::HitSensor* sender); } // 00262DDC
