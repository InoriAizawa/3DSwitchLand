#include "Library/Collision/CollidedFixVector.hpp"

#include "Item/Collider.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"

sead::Vector3f& al::getCollidedFixVector(al::LiveActor* actor)
{
    return actor->mCollider->mFixVector;
}
