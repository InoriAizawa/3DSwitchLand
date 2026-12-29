#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace alNerveFunction { class NerveActionCollector; }

// Turns on by the same angle again and again, with a pause in between, like the hand of a clock.
// 0x84 bytes
class ClockMapParts : public al::MapObjActor
{
public:
    ClockMapParts(const sead::SafeString& name); // 001406E0
    virtual void init(const al::ActorInitInfo& info); // 0014057C v04
    void startByStageSwitch(); // 001406A8

    sead::Quatf mStartQuat; // 60
    s32 mRotateAxis; // 70
    f32 mClockAngleDegree; // 74
    s32 mRotateCount; // 78
    s32 mWaitTime; // 7C
    s32 mRotateTime; // 80
};

extern u8 data_003D5B7C[];
extern alNerveFunction::NerveActionCollector sClockMapPartsNerveActionCollector;
