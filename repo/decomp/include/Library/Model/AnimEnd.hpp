#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0024EBCC;
struct S_0024EBCC_0;
struct S_0024EBCC_0_8;
struct S_0024EBCC_0_8_8;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_0024EBCC
{
    S_0024EBCC_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0024EBCC_0
{
    u8 unk0[0x8];
    S_0024EBCC_0_8* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0024EBCC_0_8
{
    u8 unk0[0x8];
    S_0024EBCC_0_8_8* unk8; // 8
};

// 0xe4 bytes, as far as is known
struct S_0024EBCC_0_8_8
{
    s32 unk0; // 0
    u8 unk4[0xdc];
    s32 unkE0; // E0
};

namespace al { bool isMclAnimEnd(al::LiveActor* actor); } // 0024EB74
namespace al { bool isInAngleDegreeHV(const sead::Vector3f& vec, const sead::Vector3f& front, const sead::Vector3f& up, f32 degreeH, f32 degreeV); } // 0024EBB8
namespace al { bool tryGetScale(sead::Vector3f* scale, const al::ActorInitInfo& info); } // 0024EC78
