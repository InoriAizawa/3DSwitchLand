#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CounterTimeLimitMini;
class PlayerBindEndParam;
class PlayerBindPuppet;
struct S_C_003C5778_80;
struct S_C_003C5778_94;
struct S_C_003C5778_94_0;
class WarpPorter;
class WarpPorterNrvArrive;
class WarpPorterNrvCountDown;
class WarpPorterNrvIn;
class WarpPorterNrvOut;
class WarpPorterNrvReturn;
class WarpPorterNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x20 bytes, as far as is known
struct S_C_003C5778_80
{
    u8 unk0[0x20];
};

// 0x4 bytes, as far as is known
struct S_C_003C5778_94
{
    S_C_003C5778_94_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_003C5778_94_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Takes the player to a secret place for ten seconds or so; when the time is up, its sensor is where the player is, which brings the player back.
// 0x98 bytes
class WarpPorter : public al::MapObjActor
{
public:
    WarpPorter(const sead::SafeString& a1); // 00127E40
    virtual void init(const al::ActorInitInfo& info); // 00127D18 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00127C7C v34

    PlayerBindPuppet* mPlayerPuppet; // 60
    sead::Quatf mWarpQuat; // 64
    sead::Vector3f mWarpTrans; // 74
    s32 mTimer; // 80
    sead::Vector3f mBindPos; // 84
    bool mIsKinopioHouse; // 90
    u8 unk91[0x3];
    CounterTimeLimitMini* mTimerLayout; // 94
};

namespace al { void startMiniGameBgmTrack(s32 step); } // 001D5984

extern WarpPorterNrvWait sWarpPorterNrvWait;
extern WarpPorterNrvIn sWarpPorterNrvIn;
extern WarpPorterNrvArrive sWarpPorterNrvArrive;
extern WarpPorterNrvCountDown sWarpPorterNrvCountDown;
extern WarpPorterNrvReturn sWarpPorterNrvReturn;
extern WarpPorterNrvOut sWarpPorterNrvOut;
extern PlayerBindEndParam sWarpPorterBindEndParam;
