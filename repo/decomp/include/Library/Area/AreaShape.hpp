#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0027CC40;

// 0xc bytes, as far as is known
struct S_0027CC40
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

namespace al { void calcMtxLocalTrans(sead::Vector3f* localTrans, const sead::Matrix34f& mtx, const sead::Vector3f& trans); } // 001D7970
void divideComponents(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b); // 0027CC40
