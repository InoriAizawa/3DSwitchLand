#include "Library/Placement/PlacementArg.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatLocalAxis.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::tryGetArg2(s32* arg, const al::ByamlIter& iter)
{
    s32 value;
    s32 isExist;
    if (((al::ByamlIter&)iter).isValid() && ((al::ByamlIter&)iter).tryGetIntByKey(&value, "Arg2")) {
        s32 argValue = value;
        if (argValue != -1) {
            isExist = 1;
            *arg = argValue;
            return isExist;
        }
    }
    isExist = 0;
    return isExist;
}

bool al::tryGetArg1(s32* arg, const al::ByamlIter& iter)
{
    s32 value;
    s32 isExist;
    if (((al::ByamlIter&)iter).isValid() && ((al::ByamlIter&)iter).tryGetIntByKey(&value, "Arg1")) {
        s32 argValue = value;
        if (argValue != -1) {
            isExist = 1;
            *arg = argValue;
            return isExist;
        }
    }
    isExist = 0;
    return isExist;
}

void al::setTransOffsetLocalDir(al::LiveActor* actor, const sead::Quatf& quat, const sead::Vector3f& trans, s32 axis, f32 distance)
{
    sead::Vector3f axisDir;
    al::calcQuatLocalAxis(&axisDir, quat, axis);
    al::getTransPtr(actor)->setMulAdd(distance, axisDir, trans);
}

bool al::tryGetArg5(s32* arg, const al::ActorInitInfo& info)
{
    s32 value;
    s32 isExist;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (placementInfo->isValid() && placementInfo->tryGetIntByKey(&value, "Arg5")) {
        s32 argValue = value;
        if (argValue != -1) {
            isExist = 1;
            *arg = argValue;
            return isExist;
        }
    }
    isExist = 0;
    return isExist;
}

al::SceneObjHolder* al::getCurrentSceneObjHolder()
{
    return al::getSceneObjHolder();
}

al::SceneObjHolder* al::getSceneObjHolder()
{
    Application* application = al::getApplication();
    return application->mSceneObjHolder;
}
