#include "Library/Placement/PlacementArg0ByIter.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Types.hpp"

bool al::tryGetArg0(f32* arg, const al::ByamlIter& iter)
{
    return al::tryGetArgF32(arg, iter, "Arg0");
}
