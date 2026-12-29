#include "Library/Rail/RailMoveMovementInit.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__NrvRailMoveMovement__RailMoveMovementNrvMove.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Rail/RailMoveMovement.hpp"
#include "Library/Sead/CopyString.hpp"
#include "MapObj/Trampoline.hpp"
#include "Types.hpp"

al::RailMoveMovement::RailMoveMovement(al::LiveActor* actor, const al::ActorInitInfo& info, const char* speedArgName, const char* moveTypeArgName)
    : mActor(actor), mSpeed(10.0f), mMoveType(0)
{
    al::tryGetArgF32(&mSpeed, *info.mPlacementInfo, speedArgName);
    al::tryGetArgS32(&mMoveType, *info.mPlacementInfo, moveTypeArgName);
    if ((u32)mMoveType >= 3) mMoveType = 0;
    initNerve(&sRailMoveMovementNrvMove, 0);
}
