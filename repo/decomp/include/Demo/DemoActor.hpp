#pragma once

#include "Demo/DemoSceneObj.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoActor;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// A model that a demo moves; its placement gives the archive's name.
// 0x9c bytes, as far as is known
class DemoActor : public al::MapObjActor, public DemoSceneObj
{
public:
    DemoActor(const sead::SafeString& name); // 0014A788
    virtual void init(const al::ActorInitInfo& info); // 0014A5BC v04
    virtual void setBaseMtx(sead::Matrix34f* mtx); // v60
    virtual void startCut(s32 cut); // v64
    virtual void init(const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo); // v68
    virtual void end(); // v6C

};

namespace al { void setMtpAnimFrameAndStop(al::LiveActor* actor, f32 frame); } // 001E2908
