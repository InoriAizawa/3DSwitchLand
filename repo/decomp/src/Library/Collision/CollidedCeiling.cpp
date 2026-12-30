#include "Library/Collision/CollidedCeiling.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/Collider.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"
#include "Types.hpp"

bool al::isCollidedCeiling(al::LiveActor* actor)
{
    return actor->mCollider->mCeilingDepth >= 0.0f ? 1 : 0;
}

sead::Vector3f& al::Triangle::getNormal(s32 index)
{
    return mNormals[index];
}

bool al::sendMsgPlayerFireBallAttack(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x11, sender, receiver);
}
