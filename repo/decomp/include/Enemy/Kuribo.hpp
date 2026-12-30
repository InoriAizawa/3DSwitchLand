#pragma once

#include "Enemy/IThrowable.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class EnemyStateJumpOut;
class WalkerStateAttack;
class WalkerStateChase;
class WalkerStateFall;
class WalkerStateFind;
class WalkerStateWander;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// Drops a coin, or a clock, an extra life or a star medal if it carries one.
// 0x84 bytes
class Kuribo : public al::MapObjActor, public IThrowable
{
public:
    Kuribo(const sead::SafeString& name); // 00264178
    virtual void init(const al::ActorInitInfo& info); // 0030833C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0030820C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 003080F4 v34
    virtual bool isEnableThrow(); // v60
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // v64
    void initItemOneUp(const al::ActorInitInfo& info); // 00308320

    WalkerStateAttack* mAttackState; // 64
    WalkerStateChase* mChaseState; // 68
    WalkerStateFall* mFallState; // 6C
    WalkerStateFind* mFindState; // 70
    EnemyStateJumpOut* mJumpOutState; // 74
    WalkerStateWander* mWanderState; // 78
    EnemyStateBlowDown* mBlowDownState; // 7C
    bool mIsDropTimer; // 80
    bool mIsDropOneUp; // 81
    bool mIsDropCoinCollect; // 82
    u8 unk83[0x1];
};
