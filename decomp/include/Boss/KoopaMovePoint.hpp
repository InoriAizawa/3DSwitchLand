#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class Koopa;
struct S_00142198_68;
struct S_00142214_68;

// 0x14 bytes, as far as is known
struct S_00142198_68
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x10 bytes, as far as is known
struct S_00142214_68
{
    u8 unk0[0xc];
    s32 unkC; // C
};

namespace rp { sead::Vector3f* calcDirToLastKoopaSwitch(sead::Vector3f* outDir, Koopa* koopa); } // 00142198
