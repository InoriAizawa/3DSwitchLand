#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class KuriboTower;
class WalkerStateAttack;
class WalkerStateChase;
class WalkerStateFind;
class WalkerStateParam;
class WalkerStateWander;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x7c bytes
class KuriboTowerChild : public al::LiveActor
{
public:
    KuriboTowerChild(const sead::SafeString& name); // 00170E08
    virtual void init(const al::ActorInitInfo& info); // 00170B88 v04
    virtual void makeActorAppeared(); // 00170A24 v10
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0017056C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0016FF50 v34
    void initNerveStates(); // 00170C1C
    bool tryStartWander(); // 00170738
    bool tryStartSurprise(); // 0017098C
    void setWanderCenter(f32 x, f32 y, f32 z); // 00170A08
    void becomeBottom(); // 00170A44
    void startAttack(); // 00170AD8
    void exeWalkRail(); // 00170304
    void exeHipDropPressDown(); // 001707BC
    void updateVelocity(WalkerStateParam* param); // 00259A7C
    void followLowerChild(); // 00259990

    KuriboTower* mTower; // 60
    WalkerStateAttack* mStateAttack; // 64
    WalkerStateChase* mStateChase; // 68
    WalkerStateFind* mStateFindPlayer; // 6C
    WalkerStateWander* mStateWander; // 70
    EnemyStateBlowDown* mStateBlowDown; // 74
    al::HitSensor* mKickStoneSensor; // 78
};
