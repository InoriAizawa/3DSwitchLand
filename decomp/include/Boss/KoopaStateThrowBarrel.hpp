#pragma once

#include "Boss/ThrowObjQueue.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class Koopa;
class KoopaStateThrowBarrel;
class KoopaStateThrowBarrelNrvSideStep;
struct S_C_003CBFE8_54;
struct S_C_003CBFE8_60;
namespace al { class ActorInitInfo; }

// 0x4 bytes, as far as is known
struct S_C_003CBFE8_54
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CBFE8_60
{
    u8 unk0[0x4];
};

// Bowser steps two meters aside and throws a barrel, but only while the player stands in the range of the move point.
// 0x64 bytes
class KoopaStateThrowBarrel : public al::NerveStateBase
{
public:
    KoopaStateThrowBarrel(Koopa* koopa, const al::ActorInitInfo& info); // 0016F53C
    virtual void appear(); // 0016F360 v10

    Koopa* mKoopa; // C
    sead::Vector3f mStartTrans; // 10
    sead::Vector3f mEndTrans; // 1C
    sead::Quatf mStartQuat; // 28
    sead::Quatf mEndQuat; // 38
    sead::Vector3f mBarrelOffset; // 48
    ThrowObjQueue mBarrels; // 54
};

extern KoopaStateThrowBarrelNrvSideStep sKoopaStateThrowBarrelNrvSideStep;
