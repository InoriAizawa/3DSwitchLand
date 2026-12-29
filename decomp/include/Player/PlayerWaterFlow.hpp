#pragma once

#include "Math/Vector.hpp"

class WaterFlowChecker;

// The velocity of the water that the player is in.
// 0x14 bytes
class PlayerWaterFlow
{
public:
    PlayerWaterFlow(WaterFlowChecker* flowChecker); // 00198A7C
    virtual sead::Vector3f& getWaterFlow(); // 0032D95C v00
    void update(const sead::Vector3f& position); // 00198A34

    sead::Vector3f mVelocity; // 4
    WaterFlowChecker* mFlowChecker; // 10
};
