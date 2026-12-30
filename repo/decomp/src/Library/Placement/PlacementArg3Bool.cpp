#include "Library/Placement/PlacementArg3Bool.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"

bool al::tryGetArg3(bool* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgBool(arg, *info.mPlacementInfo, "Arg3");
}
