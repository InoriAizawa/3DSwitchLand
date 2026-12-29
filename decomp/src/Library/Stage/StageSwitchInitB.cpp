#include "Library/Stage/StageSwitchInitB.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Effect/EffectKeeperFind.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void al::setEffectInWater(al::IUseEffectKeeper* user, bool isInWater)
{
    user->getEffectKeeper()->setInWater(isInWater);
}

bool al::initStageSwitchB(al::IUseStageSwitch* user, const al::ActorInitInfo& info)
{
    if (!user->getStageSwitchKeeper()) user->initStageSwitchKeeper();
    return user->getStageSwitchKeeper()->initForRead(cStageSwitchKind_B, *info.mPlacementInfo);
}

bool al::tryGetArg2(bool* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgBool(arg, *info.mPlacementInfo, "Arg2");
}

void rp::useMessageWindow()
{
    rp::getCommonLayoutHolder()->mIsUseMessageWindow = true;
}

bool al::tryGetArg0(s32* arg, const al::ByamlIter& iter)
{
    s32 value;
    s32 isExist;
    if (((al::ByamlIter&)iter).isValid() && ((al::ByamlIter&)iter).tryGetIntByKey(&value, "Arg0")) {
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
