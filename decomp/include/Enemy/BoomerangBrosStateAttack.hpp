#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class BoomerangBrosStateAttack;
class BoomerangBrosStateAttackNrvAttack;
class BoomerangBrosStateAttackNrvWaitReturn;
class BoomerangBrosStateAttackParam;
class BrosWeaponHolder;
struct S_001A8EF8;
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x2c bytes, as far as is known
struct S_001A8EF8
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x1c bytes, as far as is known
class BoomerangBrosStateAttackParam
{
public:
    f32* mBoomerangSpeed; // 0
    s32* mAttackInterval; // 4
    s32* mReleaseStep; // 8
    f32* mTurnSpeed; // C
    f32* mThrowOffsetFront; // 10
    f32* mThrowOffsetUp; // 14
    f32* mThrowOffsetSide; // 18
};

// Two throws, then waiting for the boomerangs to come back and catching them.
// 0x1c bytes
class BoomerangBrosStateAttack : public al::NerveStateBase
{
public:
    BoomerangBrosStateAttack(al::LiveActor* actor, BrosWeaponHolder* boomerangHolder); // 001A9214
    virtual void appear(); // 001A8FA4 v10
    virtual void kill(); // 001A8F80 v14
    virtual void tryCatch(al::HitSensor* self, al::HitSensor* other); // 001A8EF8 v20
    void exeAttack(); // 001A8FC0

    al::LiveActor* mActor; // C
    BoomerangBrosStateAttackParam* mParam; // 10
    BrosWeaponHolder* mBoomerangHolder; // 14
    al::LiveActor* mCaughtBoomerang; // 18
};

extern BoomerangBrosStateAttackNrvAttack sBoomerangBrosStateAttackNrvAttack;
extern BoomerangBrosStateAttackNrvWaitReturn sBoomerangBrosStateAttackNrvWaitReturn;
