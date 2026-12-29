#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0027DCEC;
struct S_0027DCEC_;
struct S_0027DEE8_74;
namespace al { class LiveActor; }

// 0xc bytes, as far as is known
struct S_0027DCEC
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4c bytes, as far as is known
struct S_0027DEE8_74
{
    u8 unk0[0x40];
    s32 unk40; // 40
    u8 unk44[0x4];
    s32 unk48; // 48
};

// 0xc bytes, as far as is known
struct S_0027DCEC_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace al { void makeMtxRotateRadian(sead::Matrix34f* mtx, const sead::Vector3f& rotate); } // 0027DCEC
namespace al { void setSklAnimFrameRate(al::LiveActor* actor, bool isKeepRatio, f32 rate); } // 0027DDBC
