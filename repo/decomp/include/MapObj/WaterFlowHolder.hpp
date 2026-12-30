#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"

class IUseWaterFlow;

// The flows of a stage; swimmers ask it for the one they are in.
// 0x8 bytes
class WaterFlowHolder : public al::ISceneObj
{
public:
    WaterFlowHolder(); // 00167658
    void registerFlow(IUseWaterFlow* flow); // 00167630
    IUseWaterFlow* findFlow(const sead::Vector3f& position); // 00329490

    sead::PtrArrayImpl* mFlows; // 4
};
