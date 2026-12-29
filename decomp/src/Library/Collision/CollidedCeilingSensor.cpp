#include "Library/Collision/CollidedCeilingSensor.hpp"

#include "Enemy/BombHei.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/Collider.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Types.hpp"

al::HitSensor* al::tryGetCollidedCeilingSensor(al::LiveActor* actor)
{
    al::Collider* collider = actor->mCollider;
    return collider->mCeilingDepth >= 0.0f ? collider->mCeilingHitInfo.mTriangle.mCollisionParts->mConnectedSensor : NULL;
}
