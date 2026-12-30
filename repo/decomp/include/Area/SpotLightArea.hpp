#pragma once

#include "Library/Area/AreaObj.hpp"
#include "Raw.hpp"

class SpotLightArea;

// Where the screen is dark except for a circle around the player.
// 0x4c bytes
class SpotLightArea : public al::AreaObj
{
public:
    SpotLightArea(const char* name); // 00143FE8

};

namespace rp { void useSpotLight(); } // 002CD40C
