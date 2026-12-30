#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001C7A58_;
namespace al { class ParabolicPath; }

// 0xc bytes, as far as is known
struct S_001C7A58_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// The arc of a jump from one point to another; the height at a rate t is mCoefA * t * t + mCoefB * t.
// 0x210 bytes, as far as is known
class al::ParabolicPath
{
public:
    ParabolicPath(); // 001C7B48
    void initFromUpVector(const sead::Vector3f& start, const sead::Vector3f& end, const sead::Vector3f& up, f32 height); // 001C7A58
    void initFromUpVectorAddHeight(const sead::Vector3f& start, const sead::Vector3f& end, const sead::Vector3f& up, f32 height); // 0025F1B8
    void calcPosition(sead::Vector3f* outPos, f32 rate); // 00216F74
    f32 calcLength(s32 divisionNum, f32 startRate, f32 endRate); // 00331520

    sead::Vector3f mStart; // 0
    sead::Vector3f mUpDir; // C
    sead::Vector3f mHorizontalDir; // 18
    f32 mCoefA; // 24
    f32 mCoefB; // 28
    f32 mHorizontalDistance; // 2C
    u8 unk30[0x1e0];
};
