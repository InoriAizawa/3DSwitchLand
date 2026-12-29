#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"

namespace al { class ActorInitInfo; }
namespace al { class BreakModel; }

// A model that plays its breaking animation in the place of an actor and then goes.
// 0x70 bytes
class al::BreakModel : public al::LiveActor
{
public:
    BreakModel(al::LiveActor* parent, const char* name, const char* archiveName, sead::Matrix34f* parentMtx, const char* actionName); // 0027F0B4
    virtual void init(const al::ActorInitInfo& info); // 001BB7A4 v04
    virtual void appear(); // 001BB808 v0C

    al::LiveActor* mParentActor; // 60
    sead::Matrix34f* mParentMtx; // 64
    const char* mArchiveName; // 68
    const char* mActionName; // 6C
};
