#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"

namespace al { class ActorInitInfo; }
namespace al { class SwitchAreaDirector; }
namespace al { class SwitchKeepOnAreaGroup; }
namespace al { class SwitchOnAreaGroup; }

// Turns the switches of the areas the player is in on and off.
// 0x6c bytes
class al::SwitchAreaDirector : public al::LiveActor, public al::ISceneObj
{
public:
    SwitchAreaDirector(); // 0018B544
    virtual void movement(); // 0018B4FC v1C
    virtual void initAfterPlacementSceneObj(const al::ActorInitInfo& info); // v60

    al::SwitchOnAreaGroup* mSwitchOnAreaGroup; // 64
    al::SwitchKeepOnAreaGroup* mSwitchKeepOnAreaGroup; // 68
};
