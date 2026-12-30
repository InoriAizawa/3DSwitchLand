#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class IUsePlayerAnimator;
struct S_001727A0;
struct S_001727A0_0;
class WaterFlowChecker;

// 0x4 bytes, as far as is known
struct S_001727A0
{
    S_001727A0_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_001727A0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0xc];
    s32 unk18; // 18
};

namespace rp { void blendWaterFlow(sead::Vector3f* flow, WaterFlowChecker* flowKeeper, const sead::Vector3f& pos); } // 0017270C
namespace rp { bool tryStartPlayerSquatAnim(IUsePlayerAnimator* animator); } // 001727A0
