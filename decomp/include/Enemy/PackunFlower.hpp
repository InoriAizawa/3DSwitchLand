#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class PackunFlower;
class PackunFlowerNrvAttackEnd;
class PackunFlowerNrvBlowDown;
class PackunFlowerNrvFind;
class PackunFlowerNrvPressDown;
class PackunFlowerNrvSleep;
class PackunFlowerNrvTurn;
class PackunFlowerNrvWait;
class PackunTrace;
struct S_C_003C747C_64;
struct S_C_003C747C_64_0;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class MtxConnector; }

// 0x4 bytes, as far as is known
struct S_C_003C747C_64
{
    S_C_003C747C_64_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C747C_64_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// The Piranha Plant on the ground or in a pipe.
// 0x88 bytes
class PackunFlower : public al::MapObjActor
{
public:
    PackunFlower(const sead::SafeString& name); // 0013D8C4
    virtual void init(const al::ActorInitInfo& info); // 0013D414 v04
    virtual void initAfterPlacement(); // 0013D33C v08
    virtual void kill(); // 0013D634 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0013D290 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0013D188 v34
    virtual void control(); // 0013D650 v4C
    void exeTurn(); // 0013D6D4

    al::MtxConnector* mMtxConnector; // 60
    PackunTrace* mTrace; // 64
    sead::Vector3f mStartTrans; // 68
    f32 mTurnSpeedRate; // 74
    bool mIsLeaveTrace; // 78
    u8 unk79[0x3];
    EnemyStateBlowDown* mStateBlowDown; // 7C
    f32 unk80; // 80
    bool mIsDokan; // 84
    u8 unk85[0x3];
};

namespace al { void setLightCalcAlways(al::LiveActor* actor); } // 001E5E10
namespace al { void setLightCalcOnlyOnAppear(al::LiveActor* actor); } // 001E5E20

extern PackunFlowerNrvSleep sPackunFlowerNrvSleep;
extern PackunFlowerNrvFind sPackunFlowerNrvFind;
extern PackunFlowerNrvWait sPackunFlowerNrvWait;
extern PackunFlowerNrvTurn sPackunFlowerNrvTurn;
extern PackunFlowerNrvAttackEnd sPackunFlowerNrvAttackEnd;
extern PackunFlowerNrvPressDown sPackunFlowerNrvPressDown;
extern PackunFlowerNrvBlowDown sPackunFlowerNrvBlowDown;
