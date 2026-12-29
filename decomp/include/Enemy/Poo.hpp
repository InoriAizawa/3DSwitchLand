#pragma once

#include "Boss/ThrowObjQueue.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class Poo;
class PooNrvBlowDown;
class PooNrvThrow;
struct S_C_003D1D4C_60;
struct S_C_003D1D4C_60_0;
struct S_C_003D1D4C_64;
struct S_C_003D1D4C_70;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x14 bytes, as far as is known
struct S_C_003D1D4C_60_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003D1D4C_64
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D1D4C_60
{
    S_C_003D1D4C_60_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D1D4C_70
{
    u8 unk0[0x4];
};

// It comes out of its manhole, throws spanners, coins or Bob-ombs and hides again.
// 0x84 bytes
class Poo : public al::MapObjActor
{
public:
    Poo(const sead::SafeString& name); // 002D4F90
    virtual void init(const al::ActorInitInfo& info); // 002D49B4 v04
    virtual void kill(); // 002D4DE4 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 002D495C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002D47B4 v34
    void throwObj(); // 002D4E08

    al::LiveActor* mHole; // 60
    ThrowObjQueue mThrowObjs; // 64
    sead::Vector3f* mThrowVelocity; // 74
    bool mIsFaceToPlayerFirst; // 78
    u8 unk79[0x3];
    EnemyStateBlowDown* mStateBlowDown; // 7C
    s32 mHideTime; // 80
};

namespace rp { void startBlowDown(u32 msg, al::HitSensor* other, al::HitSensor* self, EnemyStateBlowDown* stateBlowDown); } // 0014ACA8

extern PooNrvThrow sPooNrvThrow;
extern PooNrvBlowDown sPooNrvBlowDown;
