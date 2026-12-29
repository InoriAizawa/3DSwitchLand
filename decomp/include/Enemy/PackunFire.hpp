#pragma once

#include "Enemy/IUseEnemyCounter.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyCounter;
class EnemyStateBlowDown;
class FireBall;
class PackunFire;
class PackunFireNrvBlowDown;
class PackunFireNrvPressDown;
class PackunFireNrvWait;
class PackunTrace;
struct S_C_003C4C58_64;
struct S_C_003C4C58_64_0;
struct S_C_003C4C58_6C;
struct S_C_003C4C58_6C_0;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class MtxConnector; }

// 0x4 bytes, as far as is known
struct S_C_003C4C58_64
{
    S_C_003C4C58_64_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C4C58_64_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003C4C58_6C
{
    S_C_003C4C58_6C_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C4C58_6C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x88 bytes
class PackunFire : public al::MapObjActor, public IUseEnemyCounter
{
public:
    PackunFire(const sead::SafeString& name); // 0011F1BC
    virtual void init(const al::ActorInitInfo& info); // 0011EED8 v04
    virtual void initAfterPlacement(); // 0011EE00 v08
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0011ED54 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0011EC7C v34
    virtual void control(); // 0011F090 v4C
    virtual void setEnemyCounter(EnemyCounter* counter); // 0011F1B4 v60
    virtual bool isEnemyDead(); // v64
    void exeBlowDown(); // 0011F0D4

    FireBall* mFireBall; // 64
    al::MtxConnector* mMtxConnector; // 68
    PackunTrace* mTraceModel; // 6C
    sead::Vector3f mInitTrans; // 70
    bool mIsUseTrace; // 7C
    u8 unk7D[0x3];
    EnemyStateBlowDown* mBlowDownState; // 80
    EnemyCounter* mEnemyCounter; // 84
};

namespace al { sead::Vector3f* calcJointOffsetPos(sead::Vector3f* pos, const sead::Vector3f& offset, al::LiveActor* actor, const char* jointName); } // 001CD7EC

extern PackunFireNrvWait sPackunFireNrvWait;
extern PackunFireNrvPressDown sPackunFireNrvPressDown;
extern PackunFireNrvBlowDown sPackunFireNrvBlowDown;
