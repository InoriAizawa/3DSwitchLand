#pragma once

#include "Library/Area/AreaObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"

namespace al { class ByamlIter; }

// Turns a stage switch on while the player is in it; with the first argument only when the player stands on the ground.
// 0x4c bytes
class SwitchOnArea : public al::AreaObj
{
public:
    SwitchOnArea(const char* name); // 00185EA8
    virtual void init(const al::ByamlIter& placementInfo); // 001BCFF8 v08
    virtual bool isInVolume(const sead::Vector3f& position); // 0032B8D4 v0C

};
