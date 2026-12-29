#pragma once

#include "Enemy/IUseEnemyCounter.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyCounter;
class EnemyStateBlowDown;
class Indy;
class IndyNrvAttackSuccess;
class IndyNrvBlowDown;
class IndyNrvPanic;
class IndyNrvPanicStart;
class IndyNrvPanicStartReaction;
class IndyNrvPanicTurn;
class IndyNrvPressDown;
class IndyNrvWalk;
struct S_002D6DF0;
struct S_C_003D208C_78;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003D208C_78
{
    u8 unk0[0x4];
};

// 0x6d bytes, as far as is known
struct S_002D6DF0
{
    u8 unk0[0x6c];
    u8 unk6C; // 6C
};

// A mummy that walks on a rail and runs in panic without its head after a hit; Indy is the name the game gives it.
// 0x7c bytes
class Indy : public al::MapObjActor, public IUseEnemyCounter
{
public:
    Indy(const sead::SafeString& name); // 002D6DF8
    virtual void init(const al::ActorInitInfo& info); // 002D6CA8 v04
    virtual void kill(); // 002D6D84 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 002D6B78 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002D681C v34
    virtual void setEnemyCounter(EnemyCounter* counter); // 002D6DF0 v60
    virtual bool isEnemyDead(); // v64
    void turnToRailDir(); // 00224924

    EnemyStateBlowDown* mBlowDownState; // 64
    EnemyCounter* mEnemyCounter; // 68
    sead::Vector3f mClippingCenter; // 6C
    s32 mPanicStep; // 78
};

namespace rp { bool tryReceiveMsgBlowDown(u32 msg, al::HitSensor* other, al::HitSensor* self, EnemyStateBlowDown* state); } // 00224990
namespace rp { bool tryAppearCountUpCoinThreeAtStep7(al::LiveActor* actor); } // 002CF334

extern IndyNrvWalk sIndyNrvWalk;
extern IndyNrvAttackSuccess sIndyNrvAttackSuccess;
extern IndyNrvPanicStart sIndyNrvPanicStart;
extern IndyNrvPanicStartReaction sIndyNrvPanicStartReaction;
extern IndyNrvPanic sIndyNrvPanic;
extern IndyNrvPanicTurn sIndyNrvPanicTurn;
extern IndyNrvPressDown sIndyNrvPressDown;
extern IndyNrvBlowDown sIndyNrvBlowDown;
