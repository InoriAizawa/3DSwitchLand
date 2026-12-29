#include "Library/LiveActor/ActorAddRotateY.hpp"

#include "Boss/PunpunStateBattleFunction.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

void rp::appearBreakModel(al::LiveActor* actor)
{
    actor->appear();
    al::addRotateY(actor, al::getRandomDegree());
}

void al::addRotateY(al::LiveActor* actor, f32 degree)
{
    al::setRotateY(actor, al::modf(al::getRotate(actor).y + degree + 360.0f, 360.0f));
}

bool al::tryGetArg6(f32* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgF32(arg, *info.mPlacementInfo, "Arg6");
}

bool al::tryGetArg4(f32* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgF32(arg, *info.mPlacementInfo, "Arg4");
}
