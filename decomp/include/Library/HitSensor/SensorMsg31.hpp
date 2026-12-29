#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001E7288;
struct S_001E7288_28;
struct S_001E7288_28_0;
struct S_001E7320_10;
namespace al { class ExecutorActorModelDrawBase; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x38 bytes, as far as is known
struct S_001E7288_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_001E7320_10
{
    al::ExecutorActorModelDrawBase* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E7288_28
{
    S_001E7288_28_0* unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_001E7288
{
    u8 unk0[0x28];
    S_001E7288_28* unk28; // 28
};

namespace rp { void sendMsg31(al::HitSensor* receiver, al::HitSensor* sender); } // 001E7288
namespace al { bool turnVecFromTarget(al::LiveActor* actor, sead::Vector3f* vec, const sead::Vector3f& target, f32 degree); } // 001E72A4
