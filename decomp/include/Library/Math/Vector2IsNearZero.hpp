#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001BCF8C;
struct S_001BCFB0;
namespace al { class IUseStageSwitch; }

// 0x8 bytes, as far as is known
struct S_001BCF8C
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001BCFB0
{
    s32* unk0; // 0
};

namespace al { bool isNearZero(const sead::Vector2f& vector, f32 tolerance); } // 001BCF8C
namespace al { void offStageSwitchB(al::IUseStageSwitch* user); } // 001BCFB0
