#include "Library/Collision/CollisionPartsInvalidate.hpp"

#include "Enemy/BombHei.hpp"
#include "Library/LiveActor/LiveActor.hpp"

void al::invalidateCollisionParts(al::LiveActor* actor)
{
    actor->mCollisionParts->invalidate();
}
