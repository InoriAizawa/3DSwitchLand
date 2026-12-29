#include "Enemy/EnemyBlowDownMsg.hpp"

#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/WooGanSand.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/RestartObj.hpp"
#include "Types.hpp"

void rp::startBlowDownByMsg(u32 msg, al::HitSensor* other, al::HitSensor* self, EnemyStateBlowDown* state)
{
    al::onCollide(state->mActor);
    rp::startHitReactionAttackerByMsg(msg, self, other);
    rp::startHitReactionBlowHitByMsg(msg, state->mActor, other, self);
    state->setBlowDirFromSensor(other);
    state->mMsg = msg;
}

bool al::isMsg9(u32 msg)
{
    return (s32)msg == 9 ? 1 : 0;
}

bool rp::tryReceiveMsgBlowDown(u32 msg, al::HitSensor* other, al::HitSensor* self, EnemyStateBlowDown* state, al::Nerve* nerve)
{
    bool isReceived;
    if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgKickKouraAttack(msg) && !al::isMsgKickStoneAttack(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsgGororiAttack(msg) && !al::isMsgGororiBigAttack(msg)) {
        isReceived = al::isMsg50(msg);
        if (!isReceived) return isReceived;
    }
    al::onCollide(state->mActor);
    rp::startHitReactionAttackerByMsg(msg, self, other);
    rp::startHitReactionBlowHitByMsg(msg, state->mActor, other, self);
    state->setBlowDirFromSensor(other);
    state->mMsg = msg;
    al::setNerve(state->mActor, nerve);
    isReceived = true;
    return isReceived;
}
