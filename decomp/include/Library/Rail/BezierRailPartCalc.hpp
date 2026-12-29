#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0032FA28_18;
struct S_0032FA28_18_C;
struct S_0032FA28_18_C_10;
struct S_0032FA28_18_C_10_0;
namespace al { class BezierRailPart; }
namespace al { class LayoutActor; }

// 0x10 bytes, as far as is known
struct S_0032FA28_18
{
    u8 unk0[0xc];
    S_0032FA28_18_C* unkC; // C
};

// 0x14 bytes, as far as is known
struct S_0032FA28_18_C
{
    u8 unk0[0x10];
    S_0032FA28_18_C_10* unk10; // 10
};

// 0x30 bytes, as far as is known
struct S_0032FA28_18_C_10_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// A cubic curve between two points of a rail; the coefficients are those of the rate, its square and its cube.
// 0x34 bytes, as far as is known
class al::BezierRailPart
{
public:
    BezierRailPart(); // 001BD300
    void set(const sead::Vector3f& start, const sead::Vector3f& startHandle, const sead::Vector3f& endHandle, const sead::Vector3f& end); // 001BD1FC
    f32 calcLength(s32 divideNum, f32 startRate, f32 endRate); // 00250B68
    f32 calcRate(f32 distance); // 0032F6D8
    void calcPos(sead::Vector3f* pos, f32 rate); // 0032F9C8
    void calcVelocity(sead::Vector3f* velocity, f32 rate); // 0032F67C
    void getStart(sead::Vector3f* pos); // 0032F660
    void calcEnd(sead::Vector3f* pos); // 0032F620
    f32 calcSpeed(f32 rate); // 0032F854
    f32 calcNearestLength(f32* outLength, const sead::Vector3f& pos, f32 length, f32 interval); // 0032F8D4

    sead::Vector3f mStart; // 0
    sead::Vector3f mCoefficient1; // C
    sead::Vector3f mCoefficient2; // 18
    sead::Vector3f mCoefficient3; // 24
    f32 mLength; // 30
};

// 0x4 bytes, as far as is known
struct S_0032FA28_18_C_10
{
    S_0032FA28_18_C_10_0* unk0; // 0
};

namespace al { bool isExistPaneImpl(al::LayoutActor* actor, const sead::SafeString& paneName); } // 0032FA28
