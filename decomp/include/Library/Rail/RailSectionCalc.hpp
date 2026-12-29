#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0032FB68_4;
namespace al { class BezierRailPart; }
namespace al { class LinearRailPart; }
namespace al { class RailSection; }

// 0x1c bytes, as far as is known
struct S_0032FB68_4
{
    u8 unk0[0x18];
    f32 unk18; // 18
};

// A straight line between two points of a rail.
// 0x1c bytes, as far as is known
class al::LinearRailPart
{
public:
    LinearRailPart(); // 001BE24C
    void set(const sead::Vector3f& start, const sead::Vector3f& end); // 001BE1F0
    void getStartToEnd(sead::Vector3f* dir); // 0032FB4C
    void getStart(sead::Vector3f* pos); // 0032FB30
    void calcEnd(sead::Vector3f* pos); // 0032FB00

    sead::Vector3f mStart; // 0
    sead::Vector3f mStartToEnd; // C
    f32 mLength; // 18
};

// 0xc bytes, as far as is known
class al::RailSection
{
public:
    RailSection(); // 001EB918
    f32 getLength(); // 0023F530
    f32 calcRate(f32 distance); // 0032FB68
    void calcPos(sead::Vector3f* pos, f32 rate); // 0032FCB8
    void calcDir(sead::Vector3f* dir, f32 rate); // 003372A4
    void set(const sead::Vector3f& start, const sead::Vector3f& startHandle, const sead::Vector3f& endHandle, const sead::Vector3f& end); // 001EB7B4
    void calcEnd(sead::Vector3f* pos); // 0032FAE4
    void calcStart(sead::Vector3f* pos); // 0032FB14
    f32 calcNearestLength(f32* outLength, const sead::Vector3f& pos, f32 length, f32 interval); // 0032FBBC

    al::BezierRailPart* mBezierPart; // 0
    al::LinearRailPart* mLinearPart; // 4
    f32 mLengthToEnd; // 8
};
