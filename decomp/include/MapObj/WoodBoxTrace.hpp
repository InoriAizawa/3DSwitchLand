#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class WoodBoxTrace;
class WoodBoxTraceNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// What is left on the ground of a broken wooden box.
// 0x64 bytes
class WoodBoxTrace : public al::MapObjActor
{
public:
    WoodBoxTrace(const sead::SafeString& name); // 0013E814
    virtual void init(const al::ActorInitInfo& info); // 0013E788 v04
    virtual void appear(); // 0013E810 v0C

    u8 unk60[0x4];
};

namespace al { void rotateQuatYDirDegree(al::LiveActor* actor, f32 degree); } // 00278390

extern WoodBoxTraceNrvWait sWoodBoxTraceNrvWait;
