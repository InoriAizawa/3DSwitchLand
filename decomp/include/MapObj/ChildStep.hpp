#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ChildStep;
struct S_C_003D47CC_60;
struct S_C_003D47CC_60_0;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x38 bytes, as far as is known
struct S_C_003D47CC_60_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_C_003D47CC_60
{
    S_C_003D47CC_60_0* unk0; // 0
};

// A part that players can stand on, linked to a map object: it goes along with that and passes all messages on to it.
// 0x70 bytes, as far as is known
class ChildStep : public al::MapObjActor
{
public:
    ChildStep();
    virtual void init(const al::ActorInitInfo& info); // 0031A884 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0031A874 v34

    al::LiveActor* mParent; // 60
    sead::Vector3f mLocalOffset; // 64
};
