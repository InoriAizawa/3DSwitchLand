#include "Library/Placement/PlacementUtil.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Library/Camera/CameraDashAngleTunerUpdate.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimResourceFind.hpp"
#include "Library/Nerve/CounterTimeLimitNrvCount.hpp"
#include "Library/Nerve/CounterTimeLimitNrvCountEnd.hpp"
#include "Library/Nerve/CounterTimeLimitNrvStop.hpp"
#include "Library/Nerve/ItemStockDirectorNrvConfirm.hpp"
#include "Library/Nerve/ItemStockDirectorNrvIntroduce.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStartWarp.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvWait.hpp"
#include "Library/Nerve/StageSceneNrvPause.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sound/SeDirector.hpp"
#include "Library/Sound/SeDirectorGet.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerHolder.hpp"
#include "Scene/PatapataWingWarper.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

bool al::isPlaced(const al::ActorInitInfo& info)
{
    return info.mPlacementInfo->isValid();
}

bool al::ByamlIter::isValid()
{
    s32 header = (s32)mHeader;
    if (header != 0) header = 1;
    return header;
}

bool al::tryGetRotate(sead::Vector3f* rotate, const al::ActorInitInfo& info)
{
    return al::tryGetRotate(rotate, *info.mPlacementInfo);
}

bool al::tryGetRotate(sead::Vector3f* rotate, const al::ByamlIter& iter)
{
    f32 value[4];
    bool isFound = ((al::ByamlIter&)iter).isValid();
    if (isFound) {
        isFound = ((al::ByamlIter&)iter).tryGetFloatByKey((f32*)value, "dir_x");
        if (isFound) {
            isFound = ((al::ByamlIter&)iter).tryGetFloatByKey(&value[1], "dir_y");
            if (isFound) {
                isFound = ((al::ByamlIter&)iter).tryGetFloatByKey(&value[2], "dir_z");
                if (isFound) {
                    rotate->x = value[0];
                    rotate->y = value[1];
                    rotate->z = value[2];
                    isFound = true;
                }
            }
        }
    }
    return isFound;
}

bool al::tryGetTrans(sead::Vector3f* trans, const al::ByamlIter& iter)
{
    f32 value[4];
    bool isFound = ((al::ByamlIter&)iter).isValid();
    if (isFound) {
        isFound = ((al::ByamlIter&)iter).tryGetFloatByKey((f32*)value, "pos_x");
        if (isFound) {
            isFound = ((al::ByamlIter&)iter).tryGetFloatByKey(&value[1], "pos_y");
            if (isFound) {
                isFound = ((al::ByamlIter&)iter).tryGetFloatByKey(&value[2], "pos_z");
                if (isFound) {
                    trans->x = value[0];
                    trans->y = value[1];
                    trans->z = value[2];
                    isFound = true;
                }
            }
        }
    }
    return isFound;
}

bool al::tryGetObjectName(const char**objectName, const al::ByamlIter& iter)
{
    return ((al::ByamlIter&)iter).tryGetStringByKey(objectName, "name");
}

void al::initActorInitInfo(al::ActorInitInfo* info, al::ByamlIter* placementInfo, const al::ActorInitInfo& baseInfo)
{
    info->mPlacementInfo = placementInfo;
    info->mLayoutInitInfo = baseInfo.mLayoutInitInfo;
    info->mExecuteDirector = baseInfo.mExecuteDirector;
    info->mEffectSystem = baseInfo.mEffectSystem;
    info->mClippingViewId = alPlacementFunction::getClippingViewId(*placementInfo);
}

al::ActorInitInfo::ActorInitInfo()
{
    mPlacementInfo = NULL;
    mLayoutInitInfo = NULL;
    mExecuteDirector = NULL;
    unkC = 0;
    mEffectSystem = NULL;
    mClippingViewId = -1;
}

bool al::tryGetPlacementInfo(al::ByamlIter* placementInfo, al::Resource* resource, const char* listName)
{
    s32 result = (s32)resource;
    if (result != 0) {
        al::ByamlIter stageData(((al::Resource*)result)->getByml("StageData"));
        al::ByamlIter allInfos;
        result = stageData.tryGetIterByKey(&allInfos, "AllInfos");
        if (result != 0) {
            al::ByamlIter byamlIter;
            result = allInfos.tryGetIterByKey(placementInfo, listName);
            if (result != 0) result = 1;
        }
    }
    return result;
}

void al::drawKit(al::LiveActorKit* kit, const char* tableName)
{
    al::ExecuteDirector* executeDirector = kit->mExecuteDirector;
    if (!executeDirector) return;
    executeDirector->draw(tableName);
}

void rp::endDemo(DemoSceneObjHolder* holder)
{
    holder->end();
    ((PlayerHolder*)al::getSceneObj(cSceneObjId_PlayerHolder))->endPuppet();
}

void PlayerHolder::endPuppet()
{
    if (mIsPuppetActive) {
        ((PlayerPuppet*)mEntry)->end();
        mIsPuppetActive = false;
    }
}

void CounterTimeLimit::restart()
{
    if (!al::isNerve((al::LiveActor*)this, &sCounterTimeLimitNrvStop)) return;
    if (mTimeUpWaitStep == 0x14) {
        al::setNerve((al::LiveActor*)this, &sCounterTimeLimitNrvCount);
        return;
    }
    al::setNerve((al::LiveActor*)this, &sCounterTimeLimitNrvCountEnd);
}

void rp::validateSceneInput()
{
    rp::validateCameraOperation();
    al::ISceneObj* iSceneObj = al::tryGetSceneObj(cSceneObjId_ItemStockDirector);
    if (!iSceneObj || (u32)(s32)iSceneObj == (u32)8) return;
    ((ItemStockDirector*)((u8*)iSceneObj + -0x8))->validateInput();
}

// The stage stands still while an item from the bottom screen is introduced or confirmed, or while a warp starts.
bool ItemStockDirector::isStopStage()
{
    bool v3;
    if (!al::isNerve((al::LiveActor*)this, &sItemStockDirectorNrvIntroduce) && !al::isNerve((al::LiveActor*)this, &sItemStockDirectorNrvConfirm)) {
        v3 = al::isNerve((al::LiveActor*)this, &sItemStockDirectorNrvStartWarp);
        if (!v3) return v3;
    }
    v3 = true;
    return v3;
}

void al::holdSePause(s32 pauseFadeFrames, s32 resumeFadeFrames)
{
    al::getSeDirector()->holdPause(pauseFadeFrames, resumeFadeFrames);
}

bool rp::isPatapataWingWarping()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_PatapataWingWarper);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x8);
    return ((PatapataWingWarper*)(void*)iSceneObj)->isWarping();
}

bool PatapataWingWarper::isWarping()
{
    return al::isNerve((al::LiveActor*)this, &sPatapataWingWarperNrvWait) ^ 1;
}
