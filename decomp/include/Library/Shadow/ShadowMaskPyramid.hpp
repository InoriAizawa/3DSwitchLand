#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_001E77FC;
struct S_001E77FC_;
struct S_001E77FC__;
namespace al { class ActorInitInfo; }
namespace al { class ShadowMask; }

// 0xc bytes, as far as is known
struct S_001E77FC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E77FC_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E77FC__
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace al { al::ShadowMask* createShadowMaskPyramid(const char* name, const al::ActorInitInfo& info, sead::Vector3f* size, sead::Matrix34f* baseMtx, f32 dropLength, sead::Vector3f* transPtr, sead::Vector3f* scalePtr, sead::Vector3f* offset, sead::Vector3f* rotateDegree); } // 001E77FC
