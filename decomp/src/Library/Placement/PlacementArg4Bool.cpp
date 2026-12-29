#include "Library/Placement/PlacementArg4Bool.hpp"

#include "Boss/PunpunStateBattleFunction.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"

bool al::tryGetArg4(bool* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgBool(arg, *info.mPlacementInfo, "Arg4");
}
