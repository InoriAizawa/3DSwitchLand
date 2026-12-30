#pragma once

#include "Enemy/KillerBase.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStatePressDown;
class EnemyStatePressDownParam;
class KillerBaseNrvExplosion;
class KillerBaseNrvFly;
class KillerMagnum;
class KillerMagnumNrvFall;
class KillerMagnumNrvHipDropDown;
class KillerMagnumNrvPrepare;
struct S_C_003C71C8_98;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_C_003C71C8_98
{
    u8 unk0[0x4];
};

// The big Bullet Bill.
// 0xa0 bytes
class KillerMagnum : public KillerBase
{
public:
    KillerMagnum(const sead::SafeString& name); // 0025F2F0
    virtual void init(const al::ActorInitInfo& info); // 0013C058 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0013BE08 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0013BBBC v34
    virtual void control(); // 0013C170 v4C
    virtual bool appearFromGenerator(); // 0013BF7C v60
    void exePrepare(); // 0013C1D4

    EnemyStatePressDown* mStatePressDown; // 94
    s32 mMoveFrame; // 98
    s32 mStatueTouchTimer; // 9C
};

extern KillerMagnumNrvPrepare sKillerMagnumNrvPrepare;
extern KillerBaseNrvFly sKillerBaseNrvFly;
extern KillerMagnumNrvFall sKillerMagnumNrvFall;
extern KillerBaseNrvExplosion sKillerBaseNrvExplosion;
extern KillerMagnumNrvHipDropDown sKillerMagnumNrvHipDropDown;
extern EnemyStatePressDownParam sKillerMagnumHipDropDownParam;
