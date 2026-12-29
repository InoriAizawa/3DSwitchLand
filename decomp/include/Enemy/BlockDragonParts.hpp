#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00192AC4_64;
struct S_00192AC4_64_10;
struct S_00192AC4_64_10_0;
struct S_00192AC4_64_10_0_0;
struct S_00192C20_68;
struct S_00192C20_68_0;
struct S_00192C20_6C;
struct S_00192C20_6C_0;

// 0x14 bytes, as far as is known
struct S_00192AC4_64
{
    u8 unk0[0xc];
    s32 unkC; // C
    S_00192AC4_64_10* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00192AC4_64_10
{
    S_00192AC4_64_10_0* unk0; // 0
};

// 0x6c bytes, as far as is known
struct S_00192AC4_64_10_0_0
{
    u8 unk0[0x64];
    s32 unk64; // 64
    s32 unk68; // 68
};

// 0x68 bytes, as far as is known
struct S_00192C20_68_0
{
    u8 unk0[0x64];
    s32 unk64; // 64
};

// 0x68 bytes, as far as is known
struct S_00192C20_6C_0
{
    u8 unk0[0x64];
    s32 unk64; // 64
};

// 0x4 bytes, as far as is known
struct S_00192AC4_64_10_0
{
    S_00192AC4_64_10_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00192C20_68
{
    S_00192C20_68_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00192C20_6C
{
    S_00192C20_6C_0* unk0; // 0
};

namespace al { void turnQuatUpToDir_001DB67C(sead::Quatf* outQuat, const sead::Quatf& quat, const sead::Vector3f& dir, f32 maxRadian); } // 001DB67C
