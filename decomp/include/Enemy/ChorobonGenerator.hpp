#pragma once

#include "Enemy/ChorobonItemType.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ChorobonGenerator;
class RailDrawer;
struct S_C_003CCFE0_60_10;
struct S_C_003CCFE0_70_0;
struct S_C_003CCFE0_74;
struct S_C_003CCFE0_74_0;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }

// 0x4 bytes, as far as is known
struct S_C_003CCFE0_60_10
{
    al::LiveActor* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_C_003CCFE0_70_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003CCFE0_74
{
    S_C_003CCFE0_74_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003CCFE0_74_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// A row of Fuzzies that moves along a rail; items or blocks can take the place of some of them.
// 0x98 bytes
class ChorobonGenerator : public al::MapObjActor
{
public:
    ChorobonGenerator(const sead::SafeString& name); // 0017ADF4
    virtual void init(const al::ActorInitInfo& info); // 0017A518 v04
    virtual void makeActorAppeared(); // 0017A4C8 v10
    virtual void kill(); // 0017AC08 v14
    virtual void control(); // 0017AC58 v4C

    al::LiveActorGroup* mChorobonGroup; // 60
    s32 mChorobonNum; // 64
    f32 mInterval; // 68
    f32 mMoveSpeed; // 6C
    al::LiveActor* mHeadActor; // 70
    RailDrawer* mRailDrawer; // 74
    bool mIsDrawRail; // 78
    u8 unk79[0x3];
    ChorobonItemType mItemType; // 7C
    s32 mItemStartIndex; // 80
    s32 mItemEndIndex; // 84
    sead::Vector3f mClippingCenter; // 88
    f32 mShadowLength; // 94
};
