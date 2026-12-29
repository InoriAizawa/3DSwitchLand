#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// 0x70 bytes, as far as is known
class BlockRail : public al::LiveActor
{
public:
    BlockRail(const char* name); // 00265F18
    virtual void init(const al::ActorInitInfo& info); // 00265F5C v04
    virtual bool calcCrossRate(f32* outRate, const sead::Vector3f& start, const sead::Vector3f& end); // 003275E8 v60
    virtual f32 getLength(); // 003275DC v64
    virtual void calcPos(sead::Vector3f* outPos, f32 rate); // 00327604 v68
    virtual void calcDir(sead::Vector3f* outDir, f32 rate); // 003275F0 v6C
    virtual bool isTerminater(); // 003275D4 v70
    void registerToHolder(); // 0026602C

    BlockRail* mStartRail; // 60
    BlockRail* mEndRail; // 64
    const char* mEndModelName; // 68
    s32 mRailColor; // 6C
};
