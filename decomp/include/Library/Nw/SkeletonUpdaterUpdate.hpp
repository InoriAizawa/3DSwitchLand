#pragma once

#include "Library/Nw/SkeletonScalingRule.hpp"
#include "Types.hpp"

struct S_00338D78_10_8;
struct S_00338D78_10_8_0;
struct S_00338D78_14_8;
struct S_00338D78_14_8_0;
namespace nw { namespace gfx { class ResSkeleton; } }

// mFlags: 1 the skeleton doesn't move with the model.
// 0x2c bytes, as far as is known
class nw::gfx::ResSkeleton
{
public:
    u8 unk0[0x18];
    s32 mBoneNum; // 18
    s32 mBonesOffset; // 1C
    u8 unk20[0x4];
    SkeletonScalingRule mScalingRule; // 24
    u32 mFlags; // 28
};

// 0x4 bytes, as far as is known
struct S_00338D78_10_8
{
    S_00338D78_10_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00338D78_10_8_0
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00338D78_14_8
{
    S_00338D78_14_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00338D78_14_8_0
{
    s32* unk0; // 0
};
