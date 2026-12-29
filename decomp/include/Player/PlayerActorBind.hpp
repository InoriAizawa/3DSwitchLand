#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

class PlayerBindableSensorList;
struct S_001B4678_0;
struct S_001B4678_0_0;
struct S_001B4678_0_8;
struct S_001B4678_4;
struct S_001CD818_28;
struct S_001CD818_28_0;
struct S_001D2D08;
struct S_001D2D08_28;
struct S_001D2D08_28_0;
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_001B4678_0_8
{
    S_001B4678_4* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001B4678_0_0
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_001D2D08
{
    u8 unk0[0x28];
    S_001D2D08_28* unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_001D2D08_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_001CD818_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0xc bytes, as far as is known
struct S_001B4678_4
{
    s32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001B4678_0
{
    S_001B4678_0_0* unk0; // 0
    s32 unk4; // 4
    S_001B4678_0_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001D2D08_28
{
    S_001D2D08_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CD818_28
{
    S_001CD818_28_0* unk0; // 0
};

// The bindable sensors that the player touched in this frame, with how deep the player is in them.
// 0x8 bytes, as far as is known
class PlayerBindableSensorList
{
public:
    PlayerBindableSensorList(); // 001B4700
    al::HitSensor* get(s32 index); // 001B4678
    void sort(); // 001B4698
    void append(al::HitSensor* sensor, f32 depth); // 001B46A8
    void clear(); // 002120FC
    s32 getNum(); // 00212154

    sead::PtrArrayImpl* mUsedList; // 0
    sead::PtrArrayImpl* mFreeList; // 4
};

namespace rp { void sendMsgBindInit(al::HitSensor* receiver, al::HitSensor* sender); } // 001CD818
namespace al { bool sendMsg55(al::HitSensor* receiver, al::HitSensor* sender); } // 001D2D08
namespace al { void sendMsg59(al::HitSensor* receiver, al::HitSensor* sender); } // 001D7A88
