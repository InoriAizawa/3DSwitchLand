#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// Turns around an axis while its stage switch is on, and back when it is off.
// 0x88 bytes
class SwitchRotateMapParts : public al::MapObjActor
{
public:
    SwitchRotateMapParts(const sead::SafeString& name); // 00199A50
    virtual void init(const al::ActorInitInfo& info); // 0019981C v04
    void startOnByStageSwitch(); // 00199924
    void startOffByStageSwitch(); // 00199A28
    void exeMove(); // 00199954

    sead::Quatf mInitQuat; // 60
    f32 mCurrentDegree; // 70
    s32 mAxis; // 74
    f32 mRotateDegree; // 78
    s32 mRotateStep; // 7C
    f32 mRotateSpeed; // 80
    bool mIsSwitchOn; // 84
    u8 unk85[0x3];
};
