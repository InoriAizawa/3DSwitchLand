#pragma once

#include "MapObj/BlockRail.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// A quarter of a circle.
// 0xa8 bytes
class BlockRailCurve : public BlockRail
{
public:
    BlockRailCurve(const char* name); // 001477F0
    virtual void init(const al::ActorInitInfo& info); // 0014764C v04
    virtual bool calcCrossRate(f32* outRate, const sead::Vector3f& start, const sead::Vector3f& end); // 003276A8 v60
    virtual f32 getLength(); // 003276A0 v64
    virtual void calcPos(sead::Vector3f* outPos, f32 rate); // 00327968 v68
    virtual void calcDir(sead::Vector3f* outDir, f32 rate); // 00327874 v6C

    sead::Vector3f mCenter; // 70
    sead::Vector3f mSideDir; // 7C
    sead::Vector3f mUpDir; // 88
    sead::Vector3f mFrontDir; // 94
    f32 mRadius; // A0
    f32 mLength; // A4
};
