#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0025BDA8_24;
struct S_0025BE0C;
namespace al { class ByamlIter; }

// 0xc bytes, as far as is known
struct S_0025BE0C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0025BDA8_24
{
    u8 unk0[0x4];
};

namespace al { bool tryGetByamlV3f(sead::Vector3f* out, const al::ByamlIter& iter, const char* key); } // 0025BE0C

extern u8 data_003A2754[];
