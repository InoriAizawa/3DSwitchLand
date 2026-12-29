#pragma once

#include "Library/Area/AreaObj.hpp"
#include "Raw.hpp"

namespace al { class ByamlIter; }

// An area that keeps the player on a plane.
// 0x4c bytes
class PlayerRestrictedPlane : public al::AreaObj
{
public:
    PlayerRestrictedPlane(const char* name); // 0019FB08
    virtual void init(const al::ByamlIter& placementInfo); // 0019FAE4 v08

};
