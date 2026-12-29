#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class SphereInterpolator; }

// Moves a sphere from one place to another in steps short enough not to pass through anything.
// 0x2c bytes, as far as is known
class al::SphereInterpolator
{
public:
    SphereInterpolator() : mStartRadius(0.0f), mEndRadius(0.0f), mStepRate(0.0f), mRate(0.0f), mPreviousRate(0.0f) { mStartPosition.x = mStartPosition.y = mStartPosition.z = 0.0f; mMove.x = mMove.y = mMove.z = 0.0f; }
    void calcInterpPos(sead::Vector3f* position); // 001DA3A4
    void calcInterp(sead::Vector3f* position, f32* radius, sead::Vector3f* remainMove); // 0025C788
    void nextStep(); // 0025C7F0
    void startInterp(const sead::Vector3f& start, const sead::Vector3f& end, f32 startRadius, f32 endRadius, f32 stepLength); // 0025C81C

    sead::Vector3f mStartPosition; // 0
    sead::Vector3f mMove; // C
    f32 mStartRadius; // 18
    f32 mEndRadius; // 1C
    f32 mStepRate; // 20
    f32 mRate; // 24
    f32 mPreviousRate; // 28
};
