#pragma once

#include "Demo/DemoSceneObj.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoSwitchNrvWait;
namespace al { class ActorInitInfo; }

// Turns stage switch A on or off at a cut of a demo, at once or after the number of frames in an argument.
// 0xb4 bytes
class DemoSwitch : public al::MapObjActor, public DemoSceneObj
{
public:
    DemoSwitch(const sead::SafeString& a1); // 0015AF30
    virtual void init(const al::ActorInitInfo& info); // 0015AE9C v04
    virtual void setBaseMtx(sead::Matrix34f* mtx) {} // 00377320 for its second parent, v60
    virtual void end(); // v64
    virtual void startCut(s32 cut); // v68
    virtual void init(const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo); // v6C

    s32 mDelay; // 9C
    s32 mDelay0; // A0
    s32 mDelay1; // A4
    S_0027D178 unkA8; // A8
    S_0027AFF0 unkAC; // AC
    s32 mStateAfterDemo; // B0
};

extern DemoSwitchNrvWait sDemoSwitchNrvWait;
