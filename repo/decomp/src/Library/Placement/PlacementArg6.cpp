#include "Library/Placement/PlacementArg6.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Types.hpp"

bool al::tryGetArg6(s32* arg, const al::ActorInitInfo& info)
{
    s32 value;
    s32 isExist;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (placementInfo->isValid() && placementInfo->tryGetIntByKey(&value, "Arg6")) {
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
