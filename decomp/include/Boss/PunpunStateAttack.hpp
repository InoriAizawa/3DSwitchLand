#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class Punpun;
class PunpunBoomerang;
class PunpunStateAttack;
class PunpunStateAttackNrvThrow;
class PunpunStateAttackNrvThrowEnd;
class PunpunStateAttackNrvThrowSign;
class PunpunStateAttackParam;
struct S_C_003CDB14_20;
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003CDB14_20
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
class PunpunStateAttackParam
{
public:
    f32* mBoomerangSpeed; // 0
    s32* mBoomerangInterval; // 4
    f32* mTurnDegree; // 8
    f32* mThrowOffsetFront; // C
    f32* mThrowOffsetUp; // 10
    f32* mThrowOffsetSide; // 14
};

// Pom Pom throws the boomerangs one after another and catches them again.
// 0x24 bytes
class PunpunStateAttack : public al::NerveStateBase
{
public:
    PunpunStateAttack(Punpun* punpun, sead::PtrArrayImpl* boomerangs); // 0025D360
    virtual void appear(); // 001847B0 v10
    virtual void kill(); // 00184720 v14
    void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0025D8E8

    Punpun* mPunpun; // C
    PunpunStateAttackParam* mParam; // 10
    sead::PtrArrayImpl* mBoomerangs; // 14
    PunpunBoomerang* mCaughtBoomerang; // 18
    s32 mBoomerangNum; // 1C
    s32 mThrowNum; // 20
};

namespace rp { void turnToPlayer(al::LiveActor* actor, f32 degree); } // 00262944

extern PunpunStateAttackNrvThrowSign sPunpunStateAttackNrvThrowSign;
extern PunpunStateAttackNrvThrow sPunpunStateAttackNrvThrow;
extern PunpunStateAttackNrvThrowEnd sPunpunStateAttackNrvThrowEnd;
