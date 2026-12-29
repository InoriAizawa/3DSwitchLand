#pragma once

#include "Item/ItemType.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

class KickStone;
class KickStoneNrvHole;
class KickStoneNrvKick;
class KickStoneNrvSink;
class KickStoneStateHole;
struct S_00118C80;
struct S_0016E1AC;
struct S_001869F8;
struct S_001869F8_;
struct S_001869F8__28;
struct S_001869F8__28_0;
struct S_001E28EC;
struct S_001E28EC_28;
struct S_001E28EC_28_0;
struct S_003BAE30;
struct S_00430504;
struct S_C_003D4D3C_64;
struct S_C_003D4D3C_6C;
struct S_C_003D4D3C_6C_0;
namespace al { class ActorInitInfo; }
namespace al { class BreakModel; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x2c bytes, as far as is known
struct S_001869F8_
{
    u8 unk0[0x8];
    S_0016E1AC* unk8; // 8
    S_003BAE30* unkC; // C
    S_00118C80* unk10; // 10
    u8 unk14[0x14];
    S_001869F8__28* unk28; // 28
};

// 0x18 bytes, as far as is known
struct S_001869F8
{
    u8 unk0[0x14];
    f32 unk14; // 14
};

// 0x38 bytes, as far as is known
struct S_001869F8__28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x2c bytes, as far as is known
struct S_001E28EC
{
    u8 unk0[0x28];
    S_001E28EC_28* unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_001E28EC_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_C_003D4D3C_64
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003D4D3C_6C
{
    S_C_003D4D3C_6C_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003D4D3C_6C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001869F8__28
{
    S_001869F8__28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E28EC_28
{
    S_001E28EC_28_0* unk0; // 0
};

// A stone that rolls away when the player kicks it and breaks after some kicks.
// 0x98 bytes
class KickStone : public al::MapObjActor
{
public:
    KickStone(const char* name); // 0031EA8C
    virtual void init(const al::ActorInitInfo& info); // 0031D9E0 v04
    virtual void appear(); // 0031E000 v0C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0031D7D8 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0031D46C v34
    virtual void control(); // 0031E058 v4C
    virtual const char* getArchiveName(); // 00375B38 v60
    virtual const char* getBreakModelName(); // 00375B54 v64
    virtual s32 getKickNumMax(); // 00375B4C v68
    bool tryKick(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0031D6F0
    void breakStone(); // 0031D948
    void kick(al::HitSensor* other, al::HitSensor* self, bool isWeak); // 0031DC84

    ItemType mItemType; // 60
    s32 mKickNum; // 64
    s32 mKickInterval; // 68
    al::BreakModel* mBreakModel; // 6C
    al::LiveActor* mTrace; // 70
    KickStoneStateHole* mStateHole; // 74
    sead::Vector3f mAngularVelocity; // 78
    sead::Vector3f mGroundPos; // 84
    bool mIsBuried; // 90
    bool mIsPushed; // 91
    bool mIsKicked; // 92
    u8 unk93[0x1];
    s32 mPushInvalidTimer; // 94
};

namespace al { bool sendMsg36(al::HitSensor* receiver, al::HitSensor* sender); } // 001C8230
namespace al { sead::Vector3f& getCollidedFloorPos(al::LiveActor* actor); } // 001DE7B8
namespace al { s32 sendMsgKickStoneAttack(al::HitSensor* a1, al::HitSensor* a2); } // 001E28EC
namespace al { f32 getRandom(f32 max); } // 001EC4F0
namespace rp { bool tryBoundFireBall(al::HitSensor* other, al::HitSensor* self); } // 0021761C
namespace al { s32 sendMsgKickKouraBreak(al::HitSensor* a1, al::HitSensor* a2); } // 00217774
namespace rp { void startItemAppearSe(ItemType itemType, al::LiveActor* actor); } // 00217790
namespace al { sead::Vector3f& getCollidedCeilingNormal(al::LiveActor* actor); } // 00242E08

extern KickStoneNrvKick sKickStoneNrvKick;
extern KickStoneNrvHole sKickStoneNrvHole;
extern KickStoneNrvSink sKickStoneNrvSink;
extern sead::Vector3f sKickStoneUpDir;
extern S_00430504* data_00430504;
extern f32 data_00430508;
