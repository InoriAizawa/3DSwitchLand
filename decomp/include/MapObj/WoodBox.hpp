#pragma once

#include "Item/ItemType.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_003D3BF8_64;
struct S_C_003D3BF8_64_0;
class WoodBox;
class WoodBoxTrace;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003D3BF8_64
{
    S_C_003D3BF8_64_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003D3BF8_64_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// A wooden crate that a roll, a tail, a fire ball or a ground pound breaks; it can hold an item and leaves a trace on the ground.
// 0x7c bytes
class WoodBox : public al::MapObjActor
{
public:
    WoodBox(const sead::SafeString& name); // 00314770
    virtual void init(const al::ActorInitInfo& info); // 00314658 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00314428 v34

    al::LiveActor* mBreakModel; // 60
    WoodBoxTrace* mTrace; // 64
    ItemType mItemType; // 68
    bool mIsInWater; // 6C
    bool mIsLeaveTrace; // 6D
    u8 unk6E[0x2];
    sead::Vector3f mShadowSize; // 70
};

namespace rp { bool isSensorHeightInRange(al::HitSensor* other, al::HitSensor* self, f32 height); } // 002CD9C0
