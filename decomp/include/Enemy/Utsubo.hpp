#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CourseMiniature;
struct S_0024960C;
struct S_0030BF70;
struct S_00375494;
struct S_00375494_;
struct S_C_003D30B0_90;
class Utsubo;
class UtsuboNrvAttack;
class UtsuboNrvAttackEnd;
class UtsuboNrvAttackSign;
class UtsuboNrvDown;
class UtsuboNrvReaction;
class UtsuboNrvReturn;
class UtsuboNrvReturnEnd;
class UtsuboNrvReturnWait;
class UtsuboNrvStandBy;
class UtsuboNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class IUseStageSwitch; }
namespace al { class KeyPoseKeeper; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003D30B0_90
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_0030BF70
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_00375494
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_00375494_
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_0024960C
{
    sead::Vector3f unk0; // 0
    CourseMiniature* unkC; // C
};

// The moray eel. It moves from one key pose to the next: attack, wait, return, and it dies at the 15th hit.
// 0x9c bytes
class Utsubo : public al::MapObjActor
{
public:
    Utsubo(const sead::SafeString& name); // 0030C3D4
    virtual void init(const al::ActorInitInfo& info); // 0030C0E4 v04
    virtual void makeActorAppeared(); // 0030BE0C v10
    virtual void kill(); // 0026FBD0 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0030BD54 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0030B898 v34
    virtual void control(); // 0030BE34 v4C
    bool isHitGoToNextKey(al::HitSensor* other); // 0030BF70
    s32 calcMoveFrame(const sead::Vector3f& startTrans); // 00375400
    void startAttackSign(); // 0030C1EC

    al::KeyPoseKeeper* mKeyPoseKeeper; // 60
    sead::Vector3f mBodySensorPos; // 64
    f32 mPlayerRateOnBody; // 70
    bool mIsStopAtPlayer; // 74
    bool mIsReactToBackHit; // 75
    bool mIsHitFromBehind; // 76
    u8 unk77[0x1];
    sead::Vector3f mStartTrans; // 78
    sead::Vector3f mReactionTargetTrans; // 84
    s32 mHitCount; // 90
    s32 mHitInterval; // 94
    u32 mHitMsg; // 98
};

namespace al { sead::Quatf& getCurrentKeyQuat(al::KeyPoseKeeper* keeper); } // 0024960C
namespace al { void tryOnSwitchDeadOn(al::IUseStageSwitch* user); } // 0026FBE8
namespace al { void initSwitchDeadOn(al::IUseStageSwitch* user, const al::ActorInitInfo& info); } // 0026FC5C
bool isHitFromAbove(al::LiveActor* actor, al::HitSensor* other, al::HitSensor* self); // 00375494

extern u8 data_003D5DFC[];
extern UtsuboNrvStandBy sUtsuboNrvStandBy;
extern UtsuboNrvWait sUtsuboNrvWait;
extern UtsuboNrvAttackSign sUtsuboNrvAttackSign;
extern UtsuboNrvAttack sUtsuboNrvAttack;
extern UtsuboNrvAttackEnd sUtsuboNrvAttackEnd;
extern UtsuboNrvReturnWait sUtsuboNrvReturnWait;
extern UtsuboNrvReturn sUtsuboNrvReturn;
extern UtsuboNrvReturnEnd sUtsuboNrvReturnEnd;
extern UtsuboNrvReaction sUtsuboNrvReaction;
extern UtsuboNrvDown sUtsuboNrvDown;
extern sead::Vector3f sUtsuboBodyStart;
extern sead::Vector3f sUtsuboBodyEnd;
