#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class TogeMetboNrvAttackEnd;
class TogeMetboNrvAttackFall;
class TogeMetboNrvAttackJump;
class TogeMetboNrvBlowDown;
class TogeMetboNrvChase;
class TogeMetboNrvFall;
class TogeMetboNrvPressDown;
class TogeMetboNrvRecover;
class TogeMetboNrvRecoverSign;
class TogeMetboNrvSwoon;
class TogeMetboNrvTailDown;
class TogeMetboNrvWander;
class WalkerStateChase;
class WalkerStateChaseParam;
class WalkerStateParam;
class WalkerStateWander;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A walking enemy that leaps at the player and lies helpless for a while after it lands; only then can it be trampled.
// 0x6c bytes
class TogeMetbo : public al::MapObjActor
{
public:
    TogeMetbo(const sead::SafeString& name); // 00325AFC
    virtual void init(const al::ActorInitInfo& info); // 003258C0 v04
    virtual void kill(); // 00325AB8 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00325648 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0032526C v34
    virtual void control(); // 00325AD0 v4C
    bool isTramplable(); // 00217220
    void exeAttackJump(); // 00325794

    WalkerStateWander* mStateWander; // 60
    WalkerStateChase* mStateChase; // 64
    EnemyStateBlowDown* mStateBlowDown; // 68
};

extern TogeMetboNrvWander sTogeMetboNrvWander;
extern TogeMetboNrvChase sTogeMetboNrvChase;
extern TogeMetboNrvFall sTogeMetboNrvFall;
extern TogeMetboNrvAttackJump sTogeMetboNrvAttackJump;
extern TogeMetboNrvAttackFall sTogeMetboNrvAttackFall;
extern TogeMetboNrvAttackEnd sTogeMetboNrvAttackEnd;
extern TogeMetboNrvSwoon sTogeMetboNrvSwoon;
extern TogeMetboNrvRecoverSign sTogeMetboNrvRecoverSign;
extern TogeMetboNrvRecover sTogeMetboNrvRecover;
extern TogeMetboNrvPressDown sTogeMetboNrvPressDown;
extern TogeMetboNrvBlowDown sTogeMetboNrvBlowDown;
extern TogeMetboNrvTailDown sTogeMetboNrvTailDown;
extern WalkerStateParam sTogeMetboWalkerStateParam;
extern WalkerStateChaseParam sTogeMetboWalkerStateChaseParam;
