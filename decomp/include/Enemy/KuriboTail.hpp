#pragma once

#include "Enemy/IUseEnemyCounter.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyCounter;
class EnemyStateBlowDown;
class EnemyStateBlowDownParam;
class EnemyStatePressDown;
class EnemyStatePressDownParam;
class KuriboTail;
class KuriboTailNrvAttack;
class KuriboTailNrvBlowDown;
class KuriboTailNrvFall;
class KuriboTailNrvHipDropDown;
class KuriboTailNrvJump;
class KuriboTailNrvJumpSign;
class KuriboTailNrvJumpWait;
class KuriboTailNrvPressDown;
class KuriboTailNrvSwitchWait;
class KuriboTailNrvTurn;
class KuriboTailNrvWalk;
struct S_001EBDCC;
struct S_C_003C49E0_80;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003C49E0_80
{
    u8 unk0[0x4];
};

// Walks its rail in jumps of about 300 units and swings its tail after each; KuriboTailBig is the large one.
// 0xac bytes
class KuriboTail : public al::MapObjActor, public IUseEnemyCounter
{
public:
    KuriboTail(const sead::SafeString& name); // 0026C2DC
    virtual void init(const al::ActorInitInfo& info); // 0011DB18 v04
    virtual void initAfterPlacement(); // 001D7AFC v08
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0011DA3C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0011D960 v34
    virtual void control(); // 0011DE7C v4C
    virtual void setEnemyCounter(EnemyCounter* counter); // 0011E228 v60
    virtual bool isEnemyDead(); // v64

    sead::Vector3f mStartTrans; // 64
    s32 mWalkStep; // 70
    s32 mTurnStep; // 74
    f32 mTurnSpeed; // 78
    s32 mJumpNum; // 7C
    s32 mJumpCount; // 80
    f32 unk84; // 84
    sead::Vector3f mJumpTarget; // 88
    bool mIsBig; // 94
    u8 unk95[0x3];
    EnemyStateBlowDown* mBlowDownState; // 98
    EnemyStateBlowDownParam* mBlowDownParam; // 9C
    EnemyStatePressDown* mHipDropDownState; // A0
    EnemyStatePressDownParam* mHipDropDownParam; // A4
    EnemyCounter* mEnemyCounter; // A8
};

namespace al { void setRailPosToStart(al::LiveActor* actor); } // 001EC0E0

extern KuriboTailNrvSwitchWait sKuriboTailNrvSwitchWait;
extern KuriboTailNrvWalk sKuriboTailNrvWalk;
extern KuriboTailNrvJumpSign sKuriboTailNrvJumpSign;
extern KuriboTailNrvJump sKuriboTailNrvJump;
extern KuriboTailNrvJumpWait sKuriboTailNrvJumpWait;
extern KuriboTailNrvFall sKuriboTailNrvFall;
extern KuriboTailNrvAttack sKuriboTailNrvAttack;
extern KuriboTailNrvTurn sKuriboTailNrvTurn;
extern KuriboTailNrvPressDown sKuriboTailNrvPressDown;
extern KuriboTailNrvHipDropDown sKuriboTailNrvHipDropDown;
extern KuriboTailNrvBlowDown sKuriboTailNrvBlowDown;
extern S_001EBDCC* data_004305D8;
extern f32 data_004305DC;
