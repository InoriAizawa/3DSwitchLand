#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"

class Bunbun;
class BunbunSpinAttackParam;
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }

// Boom Boom spins with his arms stretched out and comes after the player; with a group of fire he leaves a burning trail.
// 0x24 bytes
class BunbunStateSpinAttack : public al::NerveStateBase
{
public:
    BunbunStateSpinAttack(al::LiveActor* bunbun, al::LiveActorGroup* damageTracks, sead::Matrix34f* wallHitMtx, sead::Matrix34f* sideWallHitMtx, const char* paramSuffix); // 0026C778
    virtual void appear(); // 0019A164 v10
    virtual void kill(); // 0019A124 v14
    void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0026CD00
    bool isAttackSignOrEnd(); // 0026CDEC
    void startReactionFireBall(); // 0026CE28
    bool isSpinSensor(al::HitSensor* sensor); // 0026D068
    bool isHitSpinSensor(al::HitSensor* self, al::HitSensor* other); // 0032DA18
    bool isAttackSign(); // 0032DB70
    void exeAttack(); // 0019A1A4

    Bunbun* mBunbun; // C
    al::LiveActor* mSpin; // 10
    al::LiveActorGroup* mDamageTracks; // 14
    BunbunSpinAttackParam* mParam; // 18
    sead::Matrix34f* mWallHitMtx; // 1C
    sead::Matrix34f* mSideWallHitMtx; // 20
};
