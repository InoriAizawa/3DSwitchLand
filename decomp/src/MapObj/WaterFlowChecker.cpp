#include "MapObj/WaterFlowCheckerParts.hpp"

#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "MapObj/IUseWaterFlow.hpp"
#include "MapObj/WaterFlowChecker.hpp"
#include "MapObj/WaterFlowHolder.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

IUseWaterFlow* WaterFlowHolder::findFlow(const sead::Vector3f& position)
{
    void* flow;
    s32 i = 0;
    for (;;) {
        sead::PtrArrayImpl* flows = mFlows;
        s32 flowNum = flows->mPtrNum;
        s32 index = i;
        if (flowNum <= index) return NULL;
        flow = (u32)flowNum > (u32)index ? flows->mPtrs[i] : NULL;
        s32 isFlowDead = vcall<s32>(flow, 0x0);
        if (isFlowDead == 0 && vcall<s32>(flow, 0x4, (s32)&position) != 0) break;
        i++;
    }
    return (IUseWaterFlow*)flow;
}

void WaterFlowChecker::calcWaterFlow(sead::Vector3f* outFlow, const sead::Vector3f& position)
{
    outFlow->x = 0.0f;
    outFlow->y = 0.0f;
    outFlow->z = 0.0f;
    if (al::isExistSceneObj(cSceneObjId_WaterFlowHolder)) {
        IUseWaterFlow* iUseWaterFlow = ((WaterFlowHolder*)al::getSceneObj(cSceneObjId_WaterFlowHolder))->findFlow(position);
        if (iUseWaterFlow) iUseWaterFlow->calcFlow(outFlow, position);
    }
}
