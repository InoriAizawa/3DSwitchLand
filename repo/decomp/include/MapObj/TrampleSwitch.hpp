#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_003C8674_60;
struct S_C_003C8674_60_0;
class TrampleSwitch;
class TrampleSwitchNrvOffWait;
namespace al { class ActorInitInfo; }
namespace al { class CollisionObj; }
namespace al { class HitSensor; }
namespace al { class MtxConnector; }

// 0x14 bytes, as far as is known
struct S_C_003C8674_60_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003C8674_60
{
    S_C_003C8674_60_0* unk0; // 0
};

// The P switch that is pressed by jumping on it; it stays pressed.
// 0x84 bytes
class TrampleSwitch : public al::MapObjActor
{
public:
    TrampleSwitch(const sead::SafeString& name); // 001454CC
    virtual void init(const al::ActorInitInfo& info); // 00145398 v04
    virtual void initAfterPlacement(); // 001452A4 v08
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001451C8 v34
    virtual void control(); // 001454A0 v4C

    al::CollisionObj* mOffCollision; // 60
    al::MtxConnector* mMtxConnector; // 64
    sead::Vector3f mConnectedTrans; // 68
    sead::Quatf mConnectedQuat; // 74
};

extern TrampleSwitchNrvOffWait sTrampleSwitchNrvOffWait;
