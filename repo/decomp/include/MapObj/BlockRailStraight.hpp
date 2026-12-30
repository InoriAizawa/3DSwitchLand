#pragma once

#include "MapObj/BlockRail.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// 0x98 bytes
class BlockRailStraight : public BlockRail
{
public:
    BlockRailStraight(const char* name); // 00178E5C
    virtual void init(const al::ActorInitInfo& info); // 00178BA4 v04
    virtual bool calcCrossRate(f32* outRate, const sead::Vector3f& start, const sead::Vector3f& end); // 0032B0BC v60
    virtual f32 getLength(); // 0032B0B4 v64
    virtual void calcPos(sead::Vector3f* outPos, f32 rate); // 0032B29C v68
    virtual void calcDir(sead::Vector3f* outDir, f32 rate); // 0032B288 v6C

    sead::Vector3f mFrontDir; // 70
    sead::Vector3f mUpDir; // 7C
    sead::Vector3f mStartPos; // 88
    f32 mLength; // 94
};
