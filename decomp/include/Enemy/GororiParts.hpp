#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class GororiNrvBreak;
class GororiNrvDisappear;
class GororiNrvMove;
class GororiNrvPrepare;
struct S_0015D300_78;
struct S_001DEA08;
struct S_001DEA08_28;
struct S_001DEA08_28_0;
struct S_001E3488;
struct S_001E3488_28;
struct S_001E3488_28_0;
struct S_00305CAC;
struct S_00305D88;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x2c bytes, as far as is known
struct S_001DEA08
{
    u8 unk0[0x28];
    S_001DEA08_28* unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_001DEA08_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x2c bytes, as far as is known
struct S_001E3488
{
    u8 unk0[0x28];
    S_001E3488_28* unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_001E3488_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x2c bytes, as far as is known
struct S_00305CAC
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0xc bytes, as far as is known
struct S_00305D88
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0015D300_78
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001DEA08_28
{
    S_001DEA08_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E3488_28
{
    S_001E3488_28_0* unk0; // 0
};

namespace al { bool isMsg48(u32 msg); } // 001DB5BC
namespace al { bool sendMsg48(al::HitSensor* receiver, al::HitSensor* sender); } // 001DEA08
namespace al { sead::Vector3f* isMsg49(u32 a1); } // 001E1398
namespace al { s32 sendMsg49(al::HitSensor* a1, al::HitSensor* a2); } // 001E3488
namespace al { s32 sendMsgGororiAttack(al::HitSensor* a1, al::HitSensor* a2); } // 00218A40
namespace al { s32 sendMsgGororiBigAttack(al::HitSensor* a1, al::HitSensor* a2); } // 00218A5C
namespace rp { bool isGeneratedByParent(const al::ActorInitInfo& info); } // 00218B10
namespace al { void setVelocityY(al::LiveActor* actor, f32 y); } // 00218B60
namespace al { bool sendMsg44(al::HitSensor* receiver, al::HitSensor* sender); } // 00218B88

extern GororiNrvPrepare sGororiNrvPrepare;
extern GororiNrvMove sGororiNrvMove;
extern GororiNrvDisappear sGororiNrvDisappear;
extern GororiNrvBreak sGororiNrvBreak;
extern sead::Vector3f sGororiHoldRotateDegree;
