#include "Enemy/EnemyMsgUtil.hpp"

#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Types.hpp"

bool rp::tryReceiveMsgPressDown(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!rp::isMsgPlayerTrample(msg, other, self)) {
        isReceived = rp::isMsgPlayerHipDropAll(msg);
        if (!isReceived) return isReceived;
    }
    rp::startHitReactionAttackerByMsg(msg, self, other);
    isReceived = true;
    return isReceived;
}

bool rp::trySendMsgPush(al::HitSensor* sender, al::HitSensor* receiver)
{
    bool v = rp::isPlayerBodySensor(receiver);
    if (v) {
        v = rp::isPlayerInvincible();
        if (v) return al::sendMsg41(receiver, sender);
    }
    return v;
}
