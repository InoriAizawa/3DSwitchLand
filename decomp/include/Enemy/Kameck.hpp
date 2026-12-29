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
class Kameck;
class KameckNrvAppear;
class KameckNrvAttack;
class KameckNrvAttackStart;
class KameckNrvBlowDown;
class KameckNrvHide;
class KameckNrvHipDropDown;
class KameckNrvHit;
class KameckNrvMove;
class KameckNrvPressDown;
class KameckNrvWait;
class MagicBall;
struct S_C_003D2BB4_60;
struct S_C_003D2BB4_68;
struct S_C_003D2BB4_8C;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class RailRider; }

// 0x4 bytes, as far as is known
struct S_C_003D2BB4_68
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D2BB4_60
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003D2BB4_8C
{
    u8 unk0[0x4];
};

// Follows its rail from point to point: it hides, moves unseen, appears again and throws magic balls at the player.
// 0xbc bytes
class Kameck : public al::MapObjActor
{
public:
    Kameck(const sead::SafeString& name); // 003074E0
    virtual void init(const al::ActorInitInfo& info); // 00307008 v04
    virtual void appear(); // 0030720C v0C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00306E18 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00306CD4 v34
    virtual void control(); // 00307238 v4C
    void nextRailPoint(sead::Vector3f* pos); // 00306F48
    void exeAttack(); // 003072AC

    sead::PtrArray<MagicBall> mMagicBalls; // 60
    u8 unk6C[0x14];
    sead::Vector3f mRailPointPos; // 80
    s32 mRailPointIndex; // 8C
    sead::Vector3f mMoveOffset; // 90
    EnemyStateBlowDown* mStateBlowDown; // 9C
    EnemyStatePressDown* mStateHipDropDown; // A0
    sead::Vector3f mClippingTrans; // A4
    sead::Vector3f mAttackTarget; // B0
};

namespace al { al::RailRider* reverseRail(al::LiveActor* actor); } // 002799D8
namespace al { bool isLoopRail(al::LiveActor* actor); } // 0027C148

extern KameckNrvAppear sKameckNrvAppear;
extern KameckNrvWait sKameckNrvWait;
extern KameckNrvAttackStart sKameckNrvAttackStart;
extern KameckNrvAttack sKameckNrvAttack;
extern KameckNrvHide sKameckNrvHide;
extern KameckNrvMove sKameckNrvMove;
extern KameckNrvHit sKameckNrvHit;
extern KameckNrvPressDown sKameckNrvPressDown;
extern KameckNrvHipDropDown sKameckNrvHipDropDown;
extern KameckNrvBlowDown sKameckNrvBlowDown;
extern EnemyStateBlowDownParam sKameckBlowDownParam;
extern EnemyStatePressDownParam sKameckHipDropDownParam;
