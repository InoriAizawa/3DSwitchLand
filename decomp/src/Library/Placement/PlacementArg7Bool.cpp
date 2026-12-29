#include "Library/Placement/PlacementArg7Bool.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Player/PuppetControl.hpp"

bool al::tryGetArg7(bool* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgBool(arg, *info.mPlacementInfo, "Arg7");
}
