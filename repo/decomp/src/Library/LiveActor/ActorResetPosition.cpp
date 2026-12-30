#include "Library/LiveActor/ActorResetPosition.hpp"

#include "Item/Collider.hpp"
#include "Library/Collision/CollisionMtxReset.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"

void al::resetPosition(al::LiveActor* actor, const sead::Vector3f& trans)
{
    al::setTrans(actor, trans);
    if (actor->mPoseKeeper) alLiveActorFunction::calcAnimDirect(actor);
    if (actor->mHitSensorKeeper) {
        alSensorFunction::clearHitSensors(actor);
        alSensorFunction::updateHitSensorsAll(actor);
    }
    al::Collider* collider = actor->mCollider;
    if (collider) collider->clear();
    if (actor->mCollisionParts) al::resetAllCollisionMtx(actor);
    if (!actor->mShadowKeeper) return;
    al::updateShadow(actor);
}
