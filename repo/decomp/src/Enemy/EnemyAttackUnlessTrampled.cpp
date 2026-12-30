#include "Enemy/EnemyAttackUnlessTrampled.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Collision/CollisionPolygon.hpp"
#include "Library/LiveActor/LiveActor.hpp"

bool rp::sendMsgEnemyAttackUnlessTrampled(al::HitSensor* receiver, al::HitSensor* sender)
{
    if (rp::isTrampleSensor(receiver, sender)) return false;
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x2D, sender, receiver);
}
