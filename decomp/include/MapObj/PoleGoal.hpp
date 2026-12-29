#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/PoleGoalType.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/IUseGoal.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CoinCharger;
class MarioFlag;
class MarioFlagNrvStop;
class MarioFlagNrvUp;
class Peach;
class PlayerBindPuppet;
class PoleGoal;
class PoleGoalNrvCatch;
class PoleGoalNrvFallEnd;
class PoleGoalNrvPoleWait;
class PoleGoalNrvTop;
class PoleGoalNrvTurn;
class PoleGoalNrvWait;
struct S_001CD834;
struct S_001CD834_28;
struct S_001CD834_28_0;
struct S_0031F964_0;
struct S_C_003D4148_C8;
struct S_C_003D4148_C8_0;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class Resource; }

// 0x38 bytes, as far as is known
struct S_001CD834_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_C_003D4148_C8
{
    S_C_003D4148_C8_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003D4148_C8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x14 bytes, as far as is known
struct S_0031F964_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_001CD834_28
{
    S_001CD834_28_0* unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_001CD834
{
    u8 unk0[0x28];
    S_001CD834_28* unk28; // 28
};

// The goal's flagpole: it catches the player, who raises the own flag, slides down and gets a reward by the height.
// 0xf4 bytes
class PoleGoal : public al::MapObjActor, public IUseGoal
{
public:
    PoleGoal(const sead::SafeString& name); // 0031813C
    virtual void init(const al::ActorInitInfo& info); // 003179A8 v04
    virtual void calcAnim(); // 00317F44 v20
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00316AD4 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00316780 v34
    virtual void control(); // 00317E00 v4C
    virtual bool isCaught(); // v60
    virtual bool isShowClear(); // v64
    virtual bool isDemoEnd(); // v68
    void exePoleWait(); // 00316B0C
    void exeJump(); // 00317364

    PoleGoalType mType; // 64
    PlayerBindPuppet* mPlayerPuppet; // 68
    sead::Vector3f mBindPos; // 6C
    sead::Vector3f mBindMoveStep; // 78
    sead::Vector3f mPlayerVelocity; // 84
    s32 mBindMoveTime; // 90
    s32 mFallWaitTime; // 94
    f32 mGrabHeight; // 98
    sead::Quatf mPlayerQuat; // 9C
    sead::Vector3f mJumpStartTrans; // AC
    bool mIsCaught; // B8
    bool mIsShowClear; // B9
    bool mIsDemoEnd; // BA
    u8 unkBB[0x1];
    al::CameraTicket* mDemoCamera; // BC
    al::CameraTicket* mJumpCamera; // C0
    CoinCharger* mCoinCharger; // C4
    MarioFlag* mMarioFlag; // C8
    bool mIsBgmSMB; // CC
    bool mIsTop; // CD
    u8 unkCE[0x2];
    Peach* mPeach; // D0
    bool mIsFlagUp; // D4
    u8 unkD5[0x3];
    s32 mFireBallInterval; // D8
    bool mIsGoalPoseLv3; // DC
    u8 unkDD[0x3];
    al::LiveActor* mBall; // E0
    sead::Vector3f mFlagOffset; // E4
    al::HitSensor* mPlayerSensor; // F0
};

namespace rp { void setGoalHeightRate(s32 rate); } // 00138DA0
namespace rp { const char* getGoalFlagAnimName(); } // 0016BE10
namespace rp { void sendMsgGoalKill(al::HitSensor* receiver, al::HitSensor* sender); } // 001CD834
namespace al { bool isMsg62(u32 msg); } // 001EC548
namespace al { al::Resource* getAnimResource(al::LiveActor* actor); } // 00243E60
namespace al { al::CameraTicket* initAnimCamera(al::LiveActor* actor, const char* animName, s32 interpoleFrame, f32 stereovisionDistance, f32 stereovisionDepth); } // 002578F0
namespace rp { const char* getGoalFlagAnimNameByCourse(s32 courseIndex); } // 0025AF6C
namespace rp { void stopGhostPlayerByGoal(s32 delay); } // 002CE9FC
namespace rp { bool tryRemovePlayerBlock(al::HitSensor* playerSensor, bool isAtGoal, bool isBlowLow); } // 002CED44
void func_002F8AAC(Peach* a0); // 002F8AAC

extern PoleGoalNrvWait sPoleGoalNrvWait;
extern PoleGoalNrvCatch sPoleGoalNrvCatch;
extern PoleGoalNrvTop sPoleGoalNrvTop;
extern PoleGoalNrvPoleWait sPoleGoalNrvPoleWait;
extern PoleGoalNrvFallEnd sPoleGoalNrvFallEnd;
extern PoleGoalNrvTurn sPoleGoalNrvTurn;
extern MarioFlagNrvUp sMarioFlagNrvUp;
extern MarioFlagNrvStop sMarioFlagNrvStop;
