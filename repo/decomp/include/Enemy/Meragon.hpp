#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class EnemyStateBlowDownParam;
class EnemyStatePressDown;
class EnemyStatePressDownParam;
class FireBall;
class Meragon;
class MeragonNrvAttackHit;
class MeragonNrvBlowDown;
class MeragonNrvFire;
class MeragonNrvFireStart;
class MeragonNrvHipDropDown;
class MeragonNrvPressDown;
class MeragonNrvSearch;
class MeragonNrvWalk;
struct S_C_003D3738_60;
struct S_C_003D3738_68;
struct S_C_003D3738_68_0;
struct S_C_003D3738_68_0_0;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003D3738_68_0
{
    S_C_003D3738_68_0_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003D3738_68_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003D3738_68
{
    S_C_003D3738_68_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D3738_60
{
    u8 unk0[0x4];
};

// Walks along a rail, slower near its points, and may stop at each point to spit a fireball at the player.
// 0x9c bytes
class Meragon : public al::MapObjActor
{
public:
    Meragon(const sead::SafeString& name); // 00312538
    virtual void init(const al::ActorInitInfo& info); // 00312078 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00311EA0 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00311D54 v34
    void limitFrontElevation(sead::Vector3f* front, f32 upX, f32 upY, f32 upZ, f32 degree); // 00311F7C

    sead::PtrArray<FireBall> mFireBalls; // 60
    FireBall* mFireBallBuffer[2]; // 6C
    f32 mMoveSpeed; // 74
    s32 mRailSectionIndex; // 78
    sead::Vector3f mClippingTrans; // 7C
    EnemyStateBlowDown* mStateBlowDown; // 88
    EnemyStatePressDown* mStateHipDropDown; // 8C
    sead::Vector3f mKeyPoseFront; // 90
};

namespace al { f32 calcDistanceToPreviousRailPoint(al::LiveActor* actor); } // 001E70C0
namespace al { f32 calcDistanceToNextRailPoint(al::LiveActor* actor); } // 001E85B4

extern MeragonNrvSearch sMeragonNrvSearch;
extern MeragonNrvWalk sMeragonNrvWalk;
extern MeragonNrvFireStart sMeragonNrvFireStart;
extern MeragonNrvFire sMeragonNrvFire;
extern MeragonNrvPressDown sMeragonNrvPressDown;
extern MeragonNrvHipDropDown sMeragonNrvHipDropDown;
extern MeragonNrvBlowDown sMeragonNrvBlowDown;
extern MeragonNrvAttackHit sMeragonNrvAttackHit;
extern sead::Vector3f sMeragonAimOffset;
extern EnemyStateBlowDownParam sMeragonBlowDownParam;
extern EnemyStatePressDownParam sMeragonHipDropDownParam;
