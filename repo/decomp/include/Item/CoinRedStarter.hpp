#pragma once

#include "Item/CoinRedStarterItemKind.hpp"
#include "Item/CoinRedStarter_60.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CoinRed;
class CoinRedStarter;
class CoinRedStarterNrvWait;
class IUseItemPose;
struct S_C_003C8BD4_60_0;
struct S_C_003C8BD4_64;
struct S_C_003C8BD4_6C;
struct S_C_003C8BD4_6C_0;
struct S_C_003C8BD4_6C_0_0;
struct S_C_003C8BD4_B4;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003C8BD4_64
{
    u8 unk0[0x4];
};

// 0x6c bytes, as far as is known
struct S_C_003C8BD4_6C_0_0
{
    u8 unk0[0x68];
    s32 unk68; // 68
};

// 0x4 bytes, as far as is known
struct S_C_003C8BD4_B4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003C8BD4_6C
{
    S_C_003C8BD4_6C_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C8BD4_60_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003C8BD4_6C_0
{
    S_C_003C8BD4_6C_0_0* unk0; // 0
};

// The red ring: going through it makes five red coins appear for a short time, and all of them give an item.
// 0xb8 bytes
class CoinRedStarter : public al::MapObjActor, public CoinRedStarter_60
{
public:
    CoinRedStarter(const sead::SafeString& name); // 00149B78
    virtual void init(const al::ActorInitInfo& info); // 001499B8 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001495F4 v34
    virtual void onCoinGot(IUseItemPose* coin); // 00149758 v60
    virtual void onCoinTimeUp(); // v64
    void appearItem(IUseItemPose* coin); // 00149470

    sead::PtrArray<CoinRed> mCoins; // 64
    CoinRedStarterItemKind mItemKind; // 70
    u8 unk71[0x3];
    sead::Matrix34f mShadowMtx; // 74
    sead::Vector3f mShadowSize; // A4
    s32 mTimer; // B0
    s32 mGotCoinNum; // B4
};

namespace al { bool isHideShadowKeeper(al::LiveActor* actor); } // 001C2EB4

extern CoinRedStarterNrvWait sCoinRedStarterNrvWait;
