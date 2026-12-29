#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoStarter;
class KoopaDoor;
class KoopaDoorNrvOpen;
class PlayerBindPuppet;
struct S_C_003D4DE0_64;
struct S_C_003D4DE0_64_0;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x10 bytes, as far as is known
struct S_C_003D4DE0_64_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_C_003D4DE0_64
{
    S_C_003D4DE0_64_0* unk0; // 0
};

// The gate to Bowser that opens when the player walks into it and starts the demo behind it.
// 0x8c bytes
class KoopaDoor : public al::MapObjActor
{
public:
    KoopaDoor(const sead::SafeString& name); // 0031F00C
    virtual void init(const al::ActorInitInfo& info); // 0031ED2C v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0031EB24 v34

    PlayerBindPuppet* mPuppet; // 60
    DemoStarter* mDemoStarter; // 64
    sead::Vector3f mStartTrans; // 68
    sead::Quatf mStartQuat; // 74
    f32 mRunSpeed; // 84
    bool mIsStartDemo; // 88
    u8 unk89[0x3];
};

extern KoopaDoorNrvOpen sKoopaDoorNrvOpen;
