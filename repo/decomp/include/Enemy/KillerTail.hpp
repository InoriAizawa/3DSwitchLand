#pragma once

#include "Enemy/KillerBase.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class EnemyStateBlowDownParam;
class EnemyStatePressDown;
class EnemyStatePressDownParam;
class KillerTail;
class KillerTailNrvAppear;
class KillerTailNrvBlowDown;
class KillerTailNrvExplosion;
class KillerTailNrvFly;
class KillerTailNrvHipDropDown;
class KillerTailNrvPressDown;
class KillerTailNrvReflect;
class KillerTailNrvSpin;
struct S_C_003C4944_A8;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_C_003C4944_A8
{
    u8 unk0[0x4];
};

// A Killer with a tail that it spins; the player's own tail sends it back.
// 0xb0 bytes
class KillerTail : public KillerBase
{
public:
    KillerTail(const sead::SafeString& name); // 0011D90C
    virtual void init(const al::ActorInitInfo& info); // 0011D330 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0011CF4C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0011CB78 v34
    virtual void control(); // 0011D4C0 v4C
    virtual bool appearFromGenerator(); // 0011D254 v60

    sead::Vector3f mReflectDir; // 94
    EnemyStateBlowDown* mBlowDownState; // A0
    EnemyStatePressDown* mHipDropDownState; // A4
    s32 mFlyStep; // A8
    s32 mTailAttackTimer; // AC
};

extern u8 data_003D78B8[];
extern KillerTailNrvAppear sKillerTailNrvAppear;
extern KillerTailNrvFly sKillerTailNrvFly;
extern KillerTailNrvPressDown sKillerTailNrvPressDown;
extern KillerTailNrvExplosion sKillerTailNrvExplosion;
extern KillerTailNrvHipDropDown sKillerTailNrvHipDropDown;
extern KillerTailNrvBlowDown sKillerTailNrvBlowDown;
extern KillerTailNrvSpin sKillerTailNrvSpin;
extern KillerTailNrvReflect sKillerTailNrvReflect;
extern EnemyStateBlowDownParam sKillerTailBlowDownParam;
extern EnemyStatePressDownParam sKillerTailHipDropDownParam;
