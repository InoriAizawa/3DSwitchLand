#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class SwitchKeepOnAreaGroup; }
namespace al { class SwitchOnAreaGroup; }
namespace alNerveFunction { class NerveActionCollector; }

// 0x90 bytes
class SwitchSlideMapParts : public al::MapObjActor
{
public:
    SwitchSlideMapParts(const sead::SafeString& name); // 001909F0
    virtual void init(const al::ActorInitInfo& info); // 001907DC v04
    virtual void control(); // 00190948 v4C
    void resetByStageSwitch(); // 00190774
    void startOnByStageSwitch(); // 001909A0
    void startOffByStageSwitch(); // 001909C8

    al::SwitchKeepOnAreaGroup* mSwitchKeepOnAreaGroup; // 60
    al::SwitchOnAreaGroup* mSwitchOnAreaGroup; // 64
    sead::Vector3f mStartTrans; // 68
    f32 mMoveOffset; // 74
    s32 mMoveAxis; // 78
    f32 mMoveDistance; // 7C
    s32 mMoveTimeOn; // 80
    s32 mMoveTimeOff; // 84
    f32 mMoveSpeed; // 88
    bool mIsSwitchOn; // 8C
    u8 unk8D[0x3];
};

extern u8 data_003D5D5C[];
extern alNerveFunction::NerveActionCollector sSwitchSlideMapPartsNerveActionCollector;
