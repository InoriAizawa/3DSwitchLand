#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_003D3B60_60;
struct S_C_003D3B60_60_0;
struct S_C_003D3B60_64;
struct S_C_003D3B60_64_0;
class Trilift;
namespace al { class ActorInitInfo; }
namespace al { class CollisionObj; }

// 0x1c bytes, as far as is known
struct S_C_003D3B60_60_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
struct S_C_003D3B60_64_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_C_003D3B60_60
{
    S_C_003D3B60_60_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D3B60_64
{
    S_C_003D3B60_64_0* unk0; // 0
};

// A lift with three steps that turns by a fixed angle, waits and turns on; the steps stay level.
// 0x90 bytes
class Trilift : public al::MapObjActor
{
public:
    Trilift(const sead::SafeString& name); // 003143B0
    virtual void init(const al::ActorInitInfo& info); // 0031420C v04
    virtual void makeActorAppeared(); // 003141DC v10
    virtual void makeActorDead(); // 003141AC v18

    al::CollisionObj* mCollisionStepB; // 60
    al::CollisionObj* mCollisionStepC; // 64
    sead::Quatf mInitQuat; // 68
    s32 mRotateAxis; // 78
    f32 mRotateDegree; // 7C
    s32 mRotateCount; // 80
    s32 mWaitTime; // 84
    s32 mRotateTime; // 88
    f32 mStepRotateZ; // 8C
};
