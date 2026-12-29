#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class FugumannenFromGenerator;
class FugumannenFromGeneratorNrvBlowDown;
class FugumannenGenerator;
struct S_0018D00C_6C;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_0018D00C_6C
{
    u8 unk0[0x4];
};

// 0x6c bytes
class FugumannenFromGenerator : public al::MapObjActor
{
public:
    FugumannenFromGenerator(const sead::SafeString& name); // 001A6C7C
    virtual void init(const al::ActorInitInfo& info); // 001A6B60 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001A6ACC v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001A69EC v34
    void appearFromGenerator(); // 001A6B28

    f32 mMoveSpeed; // 60
    EnemyStateBlowDown* mBlowDownState; // 64
    FugumannenGenerator* mGenerator; // 68
};

extern FugumannenFromGeneratorNrvBlowDown sFugumannenFromGeneratorNrvBlowDown;
