#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class RumbleCalculatorCosMultLinear; }

// A shake that gets weaker until it ends, along cosine curves.
// 0x24 bytes
class al::RumbleCalculatorCosMultLinear
{
public:
    RumbleCalculatorCosMultLinear(u32 maxStep, f32 cycleNum, f32 axisPhase, f32 strength); // 001E6DD0
    virtual void calcValues(sead::Vector3f* out, const sead::Vector3f& angles); // 001E6D80 v00
    void calc(); // 001D1630
    void start(u32 maxStep); // 001D1700

    u32 mStep; // 4
    u32 mMaxStep; // 8
    sead::Vector3f mRumble; // C
    f32 mCycleNum; // 18
    f32 mAxisPhase; // 1C
    f32 mStrength; // 20
};
