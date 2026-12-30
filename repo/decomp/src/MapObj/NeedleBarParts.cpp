#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/NeedleBarParts.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

NeedleBarParts::NeedleBarParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    nn::math::MTX34Copy(&mLocalMtx, &sIdentityMatrix34);
    mIsBroken = false;
}

bool NeedleBarParts::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsg9(msg) && !al::isMsgPlayerStatueTouch(msg)) {
        if (!al::isMsgKickKouraBreak(msg) && !al::isMsgPlayerBoomerangBreak(msg)) {
            isReceived = al::isMsgPlayerFireBallAttack(msg);
            if (!isReceived) return isReceived;
        }
    } else {
        mIsBroken = true;
        if (al::isMsgPlayerInvincibleAttack(msg)) {
            isReceived = false;
            return isReceived;
        }
    }
    isReceived = true;
    return isReceived;
}

void NeedleBarParts::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other)) return;
    al::sendMsgEnemyAttack(other, self);
}
