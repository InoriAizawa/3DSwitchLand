#pragma once

#include "Enemy/HoppunItemType.hpp"
#include "Enemy/IUseEnemyCounter.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyCounter;
class EnemyStateBlowDown;
class EnemyStateBlowDownParam;
class Hoppun;
class HoppunNrvAttack;
class HoppunNrvBlowDown;
class HoppunNrvDie;
class HoppunNrvFall;
class HoppunNrvFind;
class HoppunNrvFloorTouch;
class HoppunNrvHide;
class HoppunNrvJump;
class HoppunNrvJumpFall;
class HoppunNrvJumpStart;
class HoppunNrvLand;
class HoppunNrvTrampled;
class HoppunNrvTurn;
class HoppunNrvWait;
struct S_001CBEC8;
struct S_001E8B68;
struct S_001E8B68_;
struct S_00375210;
struct S_C_003D2B04_64;
struct S_C_003D2B04_64_0;
namespace al { class ActorInitInfo; }
namespace al { class BreakModel; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x8 bytes, as far as is known
struct S_001CBEC8
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x2c bytes, as far as is known
struct S_001E8B68
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    u8 unk14[0x14];
    s32 unk28; // 28
};

// 0x2c bytes, as far as is known
struct S_001E8B68_
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    u8 unk14[0x14];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_C_003D2B04_64
{
    S_C_003D2B04_64_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003D2B04_64_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x14 bytes, as far as is known
struct S_00375210
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// A bouncing enemy that hides until the player is near; the player can stand on it, and it breaks when it is defeated.
// 0x7c bytes
class Hoppun : public al::MapObjActor, public IUseEnemyCounter
{
public:
    Hoppun(const sead::SafeString& name); // 00306C84
    virtual void init(const al::ActorInitInfo& info); // 00306648 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0030651C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00305F30 v34
    virtual void control(); // 00306C04 v4C
    virtual void setEnemyCounter(EnemyCounter* counter); // 00306C7C v60
    virtual bool isEnemyDead(); // v64
    bool isMsgDefeat(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00375210
    void exeDie(); // 0030691C
    void updateVelocity(); // 00218808

    al::BreakModel* mBreakModel; // 64
    EnemyStateBlowDown* mStateBlowDown; // 68
    HoppunItemType mItemType; // 6C
    s32 mFloorTouchTimer; // 70
    s32 mFireBallInvalidTimer; // 74
    EnemyCounter* mEnemyCounter; // 78
};

namespace al { bool isSensorDossun(al::HitSensor* sensor); } // 001CBEC8
namespace rp { bool isMsgPlayerTrampleFromAbove(u32 msg, al::HitSensor* other, al::HitSensor* self, f32 speed); } // 001E8B68
namespace al { void setColliderFilterSpecialPurpose_001E9848(al::LiveActor* actor, const char* purposeName); } // 001E9848
namespace al { bool isValidCollisionParts(al::LiveActor* actor); } // 0024C7FC

extern u8 data_003D74A4[];
extern HoppunNrvHide sHoppunNrvHide;
extern HoppunNrvWait sHoppunNrvWait;
extern HoppunNrvTurn sHoppunNrvTurn;
extern HoppunNrvFind sHoppunNrvFind;
extern HoppunNrvJumpStart sHoppunNrvJumpStart;
extern HoppunNrvJump sHoppunNrvJump;
extern HoppunNrvFall sHoppunNrvFall;
extern HoppunNrvJumpFall sHoppunNrvJumpFall;
extern HoppunNrvAttack sHoppunNrvAttack;
extern HoppunNrvLand sHoppunNrvLand;
extern HoppunNrvFloorTouch sHoppunNrvFloorTouch;
extern HoppunNrvTrampled sHoppunNrvTrampled;
extern HoppunNrvBlowDown sHoppunNrvBlowDown;
extern HoppunNrvDie sHoppunNrvDie;
extern EnemyStateBlowDownParam sHoppunBlowDownParam;
