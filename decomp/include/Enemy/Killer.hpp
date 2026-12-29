#pragma once

#include "Enemy/KillerBase.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class EnemyStatePressDown;
class Killer;
class KillerNrvAppear;
class KillerNrvBlowDown;
class KillerNrvExplosion;
class KillerNrvFly;
class KillerNrvHipDropDown;
class KillerNrvPressDown;
class KillerNrvReflect;
struct S_C_003D2C4C_A8;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_C_003D2C4C_A8
{
    u8 unk0[0x4];
};

// A Bullet Bill. The player's tail sends it back; the player as a statue blows it up by touching it for some frames.
// 0xb0 bytes
class Killer : public KillerBase
{
public:
    Killer(const sead::SafeString& name); // 0025F32C
    virtual void init(const al::ActorInitInfo& info); // 00307C9C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00307950 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0030757C v34
    virtual void control(); // 00307E28 v4C
    virtual bool appearFromGenerator(); // 00307BC0 v60

    sead::Vector3f mReflectDir; // 94
    EnemyStateBlowDown* mBlowDownState; // A0
    EnemyStatePressDown* mHipDropDownState; // A4
    s32 mFlyStep; // A8
    s32 mStatueTouchTimer; // AC
};

extern KillerNrvAppear sKillerNrvAppear;
extern KillerNrvFly sKillerNrvFly;
extern KillerNrvPressDown sKillerNrvPressDown;
extern KillerNrvExplosion sKillerNrvExplosion;
extern KillerNrvHipDropDown sKillerNrvHipDropDown;
extern KillerNrvBlowDown sKillerNrvBlowDown;
extern KillerNrvReflect sKillerNrvReflect;
