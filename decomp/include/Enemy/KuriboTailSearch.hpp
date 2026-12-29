#pragma once

#include "Enemy/IUseEnemyCounter.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyCounter;
class EnemyStateBlowDown;
class EnemyStatePressDown;
class KuriboTailSearchNrvBlowDown;
class KuriboTailSearchNrvHipDropDown;
class KuriboTailSearchNrvPressDown;
class KuriboTailSearchNrvTurn;
class KuriboTailSearchNrvWaitSpin;
class KuriboTailSearchNrvWalk;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// Looks for the player, jumps close and swings its tail; the last one of an EnemyCounter leaves a Super Leaf.
// 0x78 bytes
class KuriboTailSearch : public al::MapObjActor, public IUseEnemyCounter
{
public:
    KuriboTailSearch(const sead::SafeString& name); // 0026C288
    virtual void init(const al::ActorInitInfo& info); // 0016FA4C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0016F8A8 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0016F79C v34
    virtual void setEnemyCounter(EnemyCounter* counter); // 0016FC58 v60
    virtual bool isEnemyDead(); // v64
    void startBySwitch(); // 0016FC28
    void startWaitSpin(); // 0016F89C
    void limitVelocity(); // 0016F9B8
    bool updateVelocity(); // 0021303C

    f32 mJumpSpeedH; // 64
    f32 mJumpSpeedV; // 68
    EnemyStateBlowDown* mBlowDownState; // 6C
    EnemyStatePressDown* mHipDropDownState; // 70
    EnemyCounter* mEnemyCounter; // 74
};

extern KuriboTailSearchNrvWalk sKuriboTailSearchNrvWalk;
extern KuriboTailSearchNrvWaitSpin sKuriboTailSearchNrvWaitSpin;
extern KuriboTailSearchNrvTurn sKuriboTailSearchNrvTurn;
extern KuriboTailSearchNrvPressDown sKuriboTailSearchNrvPressDown;
extern KuriboTailSearchNrvHipDropDown sKuriboTailSearchNrvHipDropDown;
extern KuriboTailSearchNrvBlowDown sKuriboTailSearchNrvBlowDown;
