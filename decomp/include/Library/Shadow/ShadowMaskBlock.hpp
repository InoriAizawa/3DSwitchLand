#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_001E624C;
struct S_001E624C_;
struct S_001E624C__;
struct S_001E62FC;
struct S_001E62FC_;
struct S_001E62FC__;
namespace al { class ActorInitInfo; }
namespace al { class ShadowMask; }

// 0xc bytes, as far as is known
struct S_001E624C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E624C_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E624C__
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E62FC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E62FC_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E62FC__
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace al { al::ShadowMask* createShadowMaskBlock(const char* name, const al::ActorInitInfo& info, sead::Vector3f* size, sead::Matrix34f* baseMtx, f32 dropLength, sead::Vector3f* transPtr, sead::Vector3f* scalePtr, sead::Vector3f* offset, sead::Vector3f* rotateDegree); } // 001E624C
namespace al { al::ShadowMask* createShadowMaskModel(const char* name, const al::ActorInitInfo& info, const char* archivePath, sead::Vector3f* size, f32 dropLength, sead::Matrix34f* baseMtx, sead::Vector3f* transPtr, sead::Vector3f* scalePtr, sead::Vector3f* offset, sead::Vector3f* rotateDegree); } // 001E62FC
