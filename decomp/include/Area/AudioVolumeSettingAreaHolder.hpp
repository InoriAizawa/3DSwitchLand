#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"

namespace al { class ActorInitInfo; }
namespace al { class AreaObjGroup; }

// Holds the volume of a group of sounds while the player is in an area that asks for it.
// 0x68 bytes
class AudioVolumeSettingAreaHolder : public al::LiveActor, public al::ISceneObj
{
public:
    AudioVolumeSettingAreaHolder(); // 002D1DA0
    virtual void movement(); // 002D1D74 v1C
    virtual void initAfterPlacementSceneObj(const al::ActorInitInfo& info); // v60

    al::AreaObjGroup* mAreaObjGroup; // 64
};
