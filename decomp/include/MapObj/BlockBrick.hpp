#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockBrick;
class BlockBrickNrvWait;
class Coin;
struct S_C_003C4378_60;
struct S_C_003C4378_60_0;
class SnowCover;
namespace al { class ActorInitInfo; }
namespace al { class BreakModel; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_C_003C4378_60
{
    S_C_003C4378_60_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C4378_60_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// A brick block that breaks when it is hit by a Mario who isn't small; one kind has a coin on top.
// 0x80 bytes
class BlockBrick : public al::MapObjActor
{
public:
    BlockBrick(const sead::SafeString& a1); // 00118314
    virtual void init(const al::ActorInitInfo& info); // 00117FEC v04
    virtual void kill(); // 0027EBA4 v14
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00117DB8 v34

    al::BreakModel* mBreakModel; // 60
    Coin* mCoin; // 64
    s32 mCoinTimer; // 68
    bool mIsInWater; // 6C
    u8 unk6D[0x3];
    sead::Vector3f mClippingTrans; // 70
    SnowCover* mSnowCover; // 7C
};

namespace rp { bool isEnableShadowByArg5(const al::ActorInitInfo& info); } // 002CDA3C

extern BlockBrickNrvWait sBlockBrickNrvWait;
