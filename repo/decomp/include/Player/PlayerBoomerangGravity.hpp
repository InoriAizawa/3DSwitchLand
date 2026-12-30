#pragma once

#include "Types.hpp"

struct S_0025E548;
struct S_0025E548_;
struct S_0025E548_0;
struct S_0025E694_28;
struct S_0025E694_28_0;
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_0025E548
{
    S_0025E548_0* unk0; // 0
};

// 0x3c bytes, as far as is known
struct S_0025E548_0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x18 bytes, as far as is known
struct S_0025E548_
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    f32 unk14; // 14
};

// 0x38 bytes, as far as is known
struct S_0025E694_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_0025E694_28
{
    S_0025E694_28_0* unk0; // 0
};

namespace al { bool sendMsg23(al::HitSensor* receiver, al::HitSensor* sender); } // 0025E510
namespace al { bool sendMsgPlayerBoomerangBreak(al::HitSensor* receiver, al::HitSensor* sender); } // 0025E52C
namespace al { bool isSensorHeightNear(al::LiveActor* actor, al::HitSensor* target, al::HitSensor* self, f32 margin); } // 0025E548
namespace al { bool sendMsg21(al::HitSensor* receiver, al::HitSensor* sender); } // 0025E694
namespace al { al::HitSensor* tryGetCollidedGroundSensor(al::LiveActor* actor); } // 0025E6B0
namespace al { al::HitSensor* tryGetCollidedWallSensor(al::LiveActor* actor); } // 0025E6D8
