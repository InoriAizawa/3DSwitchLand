#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class Bunbun;
class BunbunKouraAttackParam;
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }

// Boom Boom spins in his shell and bounces off the walls; nothing hurts him then.
// 0x2c bytes
class BunbunStateKouraAttack : public al::NerveStateBase
{
public:
    BunbunStateKouraAttack(al::LiveActor* bunbun, al::LiveActorGroup* damageTracks); // 001A22DC
    virtual void appear(); // 001A2294 v10
    virtual void kill(); // 001A2280 v14
    virtual void control(); // 001A22B0 v1C
    bool isRecoverShell(); // 0026D05C
    bool isChangeShell(); // 0032DDD4
    bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001A1E5C
    void exeChangeShell(); // 001A203C
    bool tryReboundWall(); // 001A2120

    Bunbun* mBunbun; // C
    al::LiveActor* mShell; // 10
    f32 mColliderRadius; // 14
    f32 mColliderOffsetY; // 18
    BunbunKouraAttackParam* mParam; // 1C
    s32 mTrampleInterval; // 20
    s32 mTailAttackInterval; // 24
    al::LiveActorGroup* mDamageTracks; // 28
};
