#pragma once

#include "Math/Vector.hpp"

// Tells the player's water flow what the flows of the stage add up to at a place.
// 0x4 bytes, as far as is known
class WaterFlowChecker
{
public:
    virtual void calcWaterFlow(sead::Vector3f* outFlow, const sead::Vector3f& position); // 0032B90C v00

};
