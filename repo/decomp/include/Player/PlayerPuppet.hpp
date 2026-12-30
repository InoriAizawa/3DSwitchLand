#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerPuppet;
struct S_00118DA0;

// 0xc bytes, as far as is known
struct S_00118DA0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

namespace rp { void setPuppetTrans(PlayerPuppet* puppet, const sead::Vector3f& trans); } // 00118D70
namespace rp { void setPuppetRotate(PlayerPuppet* puppet, const sead::Vector3f& rotate); } // 00118DA0
