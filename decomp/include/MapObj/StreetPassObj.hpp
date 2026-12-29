#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CoinPopUpGatheringObserver;
class IUseCoinObserver;
struct S_00166F34_60;
struct S_002D1488;
struct S_002D1488_;
struct S_002D1488_0;
struct S_003269FC_64;
struct S_003269FC_64_28;
struct S_C_003C851C_60_0;
struct S_C_003C851C_60_8;
struct S_C_003C851C_60_C_8;
class StreetPassObj;
class StreetPassObjInfo;
class StreetPassObjPattern;
class StreetPassObjPatternList;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003C851C_60_8
{
    StreetPassObjPattern* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C851C_60_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003C851C_60_C_8
{
    sead::SafeString* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_003269FC_64_28
{
    u8 unk0[0x30];
};

// 0x18 bytes, as far as is known
struct S_002D1488_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_00166F34_60
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x2c bytes, as far as is known
struct S_003269FC_64
{
    u8 unk0[0x28];
    S_003269FC_64_28* unk28; // 28
};

// 0x60 bytes, as far as is known
struct S_002D1488
{
    S_002D1488_0* unk0; // 0
    u8 unk4[0x5c];
};

// 0x2c bytes, as far as is known
struct S_002D1488_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    u8 unkC[0x4];
    sead::Vector3f unk10; // 10
    u8 unk1C[0x4];
    sead::Vector3f unk20; // 20
};

// The room of a mystery box: when all its enemies are beaten, coins and perhaps a Star Medal come out.
// 0x74 bytes
class StreetPassObj : public al::MapObjActor
{
public:
    StreetPassObj(const sead::SafeString& name); // 00144DF4
    virtual void init(const al::ActorInitInfo& info); // 00144144 v04
    virtual void appear(); // 00144B58 v0C
    virtual void kill(); // 00144B34 v14
    virtual void control(); // 00144B78 v4C

    StreetPassObjPatternList* mPatterns; // 60
    sead::PtrArrayImpl* mTargets; // 64
    s32 mPatternIndex; // 68
    bool mIsOneUp; // 6C
    u8 unk6D[0x3];
    CoinPopUpGatheringObserver* mCoinObserver; // 70
};

// What comes out of the four places of the room, for one kind of course.
// 0x14 bytes, as far as is known
class StreetPassObjPattern
{
public:
    s32 mPtrNum; // 0
    s32 mPtrNumMax; // 4
    StreetPassObjInfo** mPtrs; // 8
    StreetPassObjInfo* mFree; // C
    void* mWork; // 10
};

// 0x14 bytes, as far as is known
class StreetPassObjPatternList
{
public:
    s32 mPtrNum; // 0
    s32 mPtrNumMax; // 4
    StreetPassObjPattern** mPtrs; // 8
    StreetPassObjPattern* mFree; // C
    void* mWork; // 10
};

namespace rp { void appearCoinCollectBound(al::LiveActor* actor, const sead::Vector3f& trans); } // 0012ADB4
namespace rp { void validatePopCoin(); } // 002CC97C
namespace rp { void invalidatePopCoin(); } // 002CCB84
namespace rp { void appearPopCoinsToTarget(al::LiveActor* actor, IUseCoinObserver* target, const sead::Vector3f& trans, const sead::Vector3f& dir, f32 range, s32 num, bool isCountUp); } // 002D1488
