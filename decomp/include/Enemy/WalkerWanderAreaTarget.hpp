#pragma once

#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

struct S_00328764;
struct S_00328764_8;
struct S_00328764_8_0;
class WalkerWanderArea;
namespace al { class LiveActor; }

// 0xc bytes, as far as is known
struct S_00328764
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_00328764_8* unk8; // 8
};

// 0x55 bytes, as far as is known
struct S_00328764_8_0
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x4 bytes, as far as is known
struct S_00328764_8
{
    S_00328764_8_0* unk0; // 0
};

// 0x1c bytes, as far as is known
class WalkerWanderArea
{
public:
    void updateTarget(al::LiveActor* actor); // 00154D54
    bool isNearTarget(al::LiveActor* actor, f32 distance); // 003286D0

    f32 mRadius; // 0
    sead::Vector3f mCenter; // 4
    sead::Vector3f mTarget; // 10
};

namespace rp { bool isAnyBoomerangAlive(sead::PtrArrayImpl* boomerangs); } // 00328764
