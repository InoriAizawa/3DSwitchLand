#include "Enemy/WalkerVelocity.hpp"

#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Sound/SeHoldWithParam.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Types.hpp"

void rp::updateWalkerVelocity(al::LiveActor* actor, WalkerStateParam* param)
{
    if (!al::isOnGround(actor, 0)) {
        al::addVelocityToGravity(actor, param->mGravity);
        al::scaleVelocity(actor, param->mAirFriction);
        return;
    }
    if (al::isCollidedGroundEdge(actor)) al::addVelocityToGravity(actor, 1.0f);
    al::scaleVelocity(actor, param->mGroundFriction);
}

f32 rp::getPuppetAnimFrameMax(PlayerBindPuppet* puppet)
{
    return puppet->getAnimFrameMax();
}

f32 rp::getPuppetAnimFrame(PlayerBindPuppet* puppet)
{
    return puppet->getAnimFrame();
}

bool rp::isActorUpsideDown(al::LiveActor* actor)
{
    sead::Vector3f upDir = sead::Vector3f::ey;
    al::calcUpDirByQuat(&upDir, actor);
    return upDir.y < 0.0f;
}
