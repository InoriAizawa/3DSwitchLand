#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }
namespace al { class SwitchKeepOnAreaGroup; }
namespace al { class SwitchOnAreaGroup; }

// A map part that moves along its rail; a stage switch can start it and another one stop it.
// 0x74 bytes
class RailMoveMapParts : public al::MapObjActor
{
public:
    RailMoveMapParts(const sead::SafeString& name); // 00176758
    virtual void init(const al::ActorInitInfo& info); // 00176478 v04
    virtual void control(); // 00176700 v4C
    void startByStageSwitch(); // 001766CC
    void stopByStageSwitch(); // 00176698

    al::SwitchKeepOnAreaGroup* mSwitchKeepOnAreaGroup; // 60
    al::SwitchOnAreaGroup* mSwitchOnAreaGroup; // 64
    sead::Vector3f mClippingTrans; // 68
};
