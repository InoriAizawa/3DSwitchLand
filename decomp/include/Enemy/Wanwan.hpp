#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
struct S_C_003D3148_60_10;
struct S_C_003D3148_C0;
class Wanwan;
class WanwanNrvAttack;
class WanwanNrvAttackEnd;
class WanwanNrvAttackSign;
class WanwanNrvAttackSuccess;
class WanwanNrvBlowDown;
class WanwanNrvHitReaction;
class WanwanNrvReturn;
class WanwanNrvWait;
class WanwanRoot;
class WanwanRootNrvPressDown;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }

// 0x64 bytes, as far as is known
struct S_C_003D3148_C0
{
    u8 unk0[0x64];
};

// 0x4 bytes, as far as is known
struct S_C_003D3148_60_10
{
    s32 unk0; // 0
};

// A Chain Chomp on its chain: waits, takes aim, jumps at the player as far as the chain reaches and goes back to its pole.
// 0xc8 bytes
class Wanwan : public al::MapObjActor
{
public:
    Wanwan(const sead::SafeString& name); // 0030D78C
    virtual void init(const al::ActorInitInfo& info); // 0030D01C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0030C9C0 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0030C45C v34
    virtual void control(); // 0030D274 v4C
    void exeReturn(); // 0030D3F4
    void exeHitReaction(); // 0030CDC4
    void updateChain(bool isSwing); // 00218054

    al::LiveActorGroup* mChainGroup; // 60
    WanwanRoot* mRoot; // 64
    EnemyStateBlowDown* mBlowDownState; // 68
    sead::Vector3f mRootTrans; // 6C
    sead::Vector3f mMoveVelocity; // 78
    sead::Vector3f mAttackStartTrans; // 84
    sead::Vector3f mAttackEndTrans; // 90
    sead::Vector3f mAttackDir; // 9C
    sead::Vector3f mFrontDir; // A8
    sead::Vector3f mSuccessTargetTrans; // B4
    s32 mChainSwingFrame; // C0
    f32 mPitchDegree; // C4
};

namespace al { void calcSideDirToTarget(sead::Vector3f* sideDir, al::LiveActor* actor, const sead::Vector3f& targetTrans); } // 001E0ECC
namespace al { void calcVelocityBlowAttack(sead::Vector3f* velocity, al::LiveActor* actor, const sead::Vector3f& attackerTrans, f32 speedH, f32 speedV); } // 001E2598
namespace al { void startHitReactionBlowHit(al::LiveActor* actor, al::HitSensor* sensor, al::HitSensor* otherSensor); } // 001E3514
namespace al { void rotateQuatXDirDegree(al::LiveActor* actor, f32 degree); } // 002698B0

extern u8 data_003D664C[];
extern WanwanNrvWait sWanwanNrvWait;
extern WanwanNrvAttackSign sWanwanNrvAttackSign;
extern WanwanNrvAttack sWanwanNrvAttack;
extern WanwanNrvAttackEnd sWanwanNrvAttackEnd;
extern WanwanNrvAttackSuccess sWanwanNrvAttackSuccess;
extern WanwanNrvReturn sWanwanNrvReturn;
extern WanwanNrvBlowDown sWanwanNrvBlowDown;
extern WanwanNrvHitReaction sWanwanNrvHitReaction;
extern WanwanRootNrvPressDown sWanwanRootNrvPressDown;
