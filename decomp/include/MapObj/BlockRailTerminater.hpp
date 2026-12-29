#pragma once

#include "MapObj/BlockRail.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// 0x70 bytes
class BlockRailTerminater : public BlockRail
{
public:
    BlockRailTerminater(const char* name); // 0018C0A8
    virtual void init(const al::ActorInitInfo& info); // 0018C070 v04
    virtual void calcPos(sead::Vector3f* outPos, f32 rate); // 0032C4A4 v68
    virtual void calcDir(sead::Vector3f* outDir, f32 rate); // 0032C494 v6C
    virtual bool isTerminater(); // 0032C48C v70

};
