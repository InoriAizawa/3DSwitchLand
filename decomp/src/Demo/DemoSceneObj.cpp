#include "Demo/DemoSceneObj.hpp"

#include "Demo/StartEventFirstStage.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementMatrixTR.hpp"
#include "Library/Placement/PlacementStringArg.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void DemoSceneObj::startCut(s32 cut)
{

}

void DemoSceneObj::end()
{

}

void DemoSceneObj::setBaseMtx(sead::Matrix34f* mtx)
{

}

sead::Matrix34f* al::calcPlacementMtx(sead::Matrix34f* mtx, const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo)
{
    sead::Matrix34f placementMtx;
    sead::Matrix34f parentMtx;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    al::ByamlIter* parentPlacementInfo = parentInfo.mPlacementInfo;
    makeIdentity(&placementMtx);
    al::tryGetMatrixTR(&placementMtx, *placementInfo);
    makeIdentity(&parentMtx);
    al::tryGetMatrixTR(&parentMtx, *parentPlacementInfo);
    al::multMtx(mtx, parentMtx, placementMtx);
    return mtx;
}

void DemoSceneObj::init(const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo)
{
    mActionNum = 5;
    mActionNames = (const char**)operator new[](0x14);
    for (s32 i = 0; mActionNum > i; i++) {
        mActionNames[i] = NULL;
        sead::FormatFixedSafeString<64> argName("Action%d", i + 1);
        const char* argNameStr = argName.cstr();
        al::tryGetStringArg(&mActionNames[i], info, argNameStr);
    }
    al::calcPlacementMtx(&mBaseMtx, info, parentInfo);
}

DemoSceneObj::DemoSceneObj()
{
    mActionNames = NULL;
    mActionNum = 0;
    makeIdentity(&mBaseMtx);
}
