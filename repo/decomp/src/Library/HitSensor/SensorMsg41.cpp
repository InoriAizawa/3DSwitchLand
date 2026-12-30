#include "Library/HitSensor/SensorMsg41.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"

bool al::sendMsg41(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x29, sender, receiver);
}
