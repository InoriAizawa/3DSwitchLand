#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002D3420;
namespace al { class Triangle; }

// 0x14 bytes, as far as is known
struct S_002D3420
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
};

namespace al { bool isNotFloorTriangle(const al::Triangle& triangle); } // 002D3420
void func_002D3464(); // 002D3464
void func_002D3468(); // 002D3468
