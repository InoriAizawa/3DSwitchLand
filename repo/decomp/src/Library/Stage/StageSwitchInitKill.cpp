#include "Library/Stage/StageSwitchInitKill.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchKind.hpp"

bool al::initStageSwitchKill(al::IUseStageSwitch* user, const al::ActorInitInfo& info)
{
    if (!user->getStageSwitchKeeper()) user->initStageSwitchKeeper();
    return user->getStageSwitchKeeper()->initForRead(cStageSwitchKind_Kill, *info.mPlacementInfo);
}
