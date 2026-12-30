#pragma once

#include "Item/IUseItemGathering.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CoinRailMoveGenerator;
class CoinRailMoveGeneratorNrvDelay;
class CoinRailMoveGeneratorNrvMove;
class ItemGathering;
class RailDrawer;
struct S_0019AB6C;
struct S_0019AB6C_0;
struct S_C_003CF6D4_68;
struct S_C_003CF6D4_68_10;
struct S_C_003CF6D4_6C;
struct S_C_003CF6D4_80;
struct S_C_003CF6D4_80_0;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }

// 0x4 bytes, as far as is known
struct S_C_003CF6D4_68_10
{
    S_0019AB6C* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_0019AB6C_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x58 bytes, as far as is known
struct S_0019AB6C
{
    S_0019AB6C_0* unk0; // 0
    u8 unk4[0x50];
    s8 unk54; // 54
    u8 unk55[0x3];
};

// 0x14 bytes, as far as is known
struct S_C_003CF6D4_68
{
    s32* unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    s32 unkC; // C
    S_C_003CF6D4_68_10* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003CF6D4_80
{
    S_C_003CF6D4_80_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003CF6D4_80_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003CF6D4_6C
{
    s32 unk0; // 0
};

// A row of coins that moves along a rail.
// 0x98 bytes
class CoinRailMoveGenerator : public al::MapObjActor, public IUseItemGathering
{
public:
    CoinRailMoveGenerator(const sead::SafeString& name); // 0019B4AC
    virtual void init(const al::ActorInitInfo& info); // 0019ADF4 v04
    virtual void makeActorAppeared(); // 0019ACEC v10
    virtual void kill(); // 0019B104 v14
    virtual void startClipped(); // 0019AB04 v28
    virtual void endClipped(); // 0019AA9C v2C
    virtual bool isGot(); // v60
    virtual bool isTimeUp() { return false; } // 00377BB0 for its second parent, v64
    virtual void setGathering(ItemGathering* gathering); // 0019ACE4 v68
    al::LiveActor* findTopCoin(); // 0019AB6C
    void exeMove(); // 0019B15C

    ItemGathering* mGathering; // 64
    al::LiveActorGroup* mCoinGroup; // 68
    s32* mRailPointNos; // 6C
    s32 mCoinNum; // 70
    f32 mInterval; // 74
    f32 mMoveSpeed; // 78
    al::LiveActor* mTopCoin; // 7C
    RailDrawer* mRailDrawer; // 80
    bool mIsDrawRail; // 84
    u8 unk85[0x3];
    sead::Vector3f mClippingTrans; // 88
    s32 mDelay; // 94
};

extern CoinRailMoveGeneratorNrvDelay sCoinRailMoveGeneratorNrvDelay;
extern CoinRailMoveGeneratorNrvMove sCoinRailMoveGeneratorNrvMove;
