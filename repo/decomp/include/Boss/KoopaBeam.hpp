#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class KoopaBeam;
struct S_001E5720;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class IUseAudioKeeper; }

// 0x20 bytes, as far as is known
struct S_001E5720
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// A ring of fire that grows over the floor when Bowser lands.
// 0x6c bytes
class KoopaBeam : public al::MapObjActor
{
public:
    KoopaBeam(const sead::SafeString& name); // 00142FDC
    virtual void init(const al::ActorInitInfo& info); // 00142E10 v04
    virtual void appear(); // 00142EB8 v0C
    virtual void kill(); // 00142E8C v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00142CFC v30
    virtual void control(); // 00142F2C v4C
    bool isHitRing(al::HitSensor* self, al::HitSensor* other); // 00142BF8
    void shoot(const sead::Vector3f& trans); // 00142DA4

    s32 mStep; // 60
    s32 mStepMax; // 64
    f32 mRadius; // 68
};

namespace al { S_001E5720* getSeEmitter(al::IUseAudioKeeper* user, const sead::SafeString& name); } // 001E5720
