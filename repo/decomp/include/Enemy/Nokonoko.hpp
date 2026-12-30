#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class KickKoura;
class NokonokoNrvBlowDown;
class NokonokoNrvKill;
class NokonokoNrvTailAttack;
class NokonokoNrvTrample;
class NokonokoNrvWalk;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class JointLookAtController; }

// The Koopa Troopa; trampled, it leaves its shell, which can be kicked.
// 0x88 bytes
class Nokonoko : public al::MapObjActor
{
public:
    Nokonoko(const sead::SafeString& name); // 003165CC
    virtual void init(const al::ActorInitInfo& info); // 0031600C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00315F2C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00315C64 v34
    virtual void control(); // 00316394 v4C
    void exeTrample(); // 00316228
    void exeWalk(); // 00316444

    EnemyStateBlowDown* mStateBlowDown; // 60
    KickKoura* mKickKoura; // 64
    f32 mRotateSpeed; // 68
    sead::Vector3f mClippingTrans; // 6C
    sead::Vector3f mFrontDir; // 78
    al::JointLookAtController* mLookAtController; // 84
};

extern NokonokoNrvWalk sNokonokoNrvWalk;
extern NokonokoNrvBlowDown sNokonokoNrvBlowDown;
extern NokonokoNrvTrample sNokonokoNrvTrample;
extern NokonokoNrvTailAttack sNokonokoNrvTailAttack;
extern NokonokoNrvKill sNokonokoNrvKill;
