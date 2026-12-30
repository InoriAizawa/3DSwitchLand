#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class BrosStateMoveNrvStart;
struct S_0013FE84_1C;
struct S_0013FE84_1C_0;
struct S_001401F4;
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_0013FE84_1C
{
    S_0013FE84_1C_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0013FE84_1C_0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001401F4
{
    s32 unk0; // 0
    s32 unk4; // 4
    sead::Vector3f* unk8; // 8
};

namespace rp { void updateShadowLengthToGround(al::LiveActor* actor, f32 offset); } // 002D5240

extern BrosStateMoveNrvStart sBrosStateMoveNrvStart;
