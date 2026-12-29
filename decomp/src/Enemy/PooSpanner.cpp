#include "Enemy/PooSpanner.hpp"

#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Wanwan.hpp"
#include "Item/CountUpCoin.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool PooSpanner::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f up;
    bool isReceived;
    s32 v21;
    if (!al::isMsgPlayerFireBallAttack(msg)) {
        if (!rp::isMsgPlayerTrample(msg, other, self) && !rp::isMsgPlayerHipDropAll(msg) && !al::isMsgPlayerStatueTouch(msg)) {
            isReceived = rp::isMsgBlowDown(msg);
            if (!isReceived) return isReceived;
        }
        if (al::isMsgPlayerInvincibleAttack(msg) || al::isMsgPlayerStatueTouch(msg)) {
            al::calcUpDir(&up, this);
            isReceived = al::isHitPlaneSensor(self, other, up);
            if (!isReceived) return isReceived;
        }
        rp::startHitReactionBlowHitByMsg(msg, this);
        rp::startHitReactionAttackerByMsg(msg, self, other);
        al::startHitReactionBreak(this);
        if (!rp::isMsgBlowDown(msg)) {
            rp::appearCountUpCoinAbove(this);
        } else {
            rp::appearCoinByMsg(this, msg);
        }
        al::LiveActor* breakModel = al::getSubActor(this, "\203\130\203\160\203\151\211\363\202\352\203\202\203\146\203\213" /* スパナ壊れモデル */);
        breakModel->appear();
        kill();
        if (al::isMsgPlayerInvincibleAttack(msg)) {
            v21 = 0;
        } else {
            v21 = 1;
        }
        return v21;
    }
    rp::startHitReactionAttackerByMsg(msg, self, other);
    isReceived = true;
    return isReceived;
}

void PooSpanner::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f up;
    if (al::isSensorPlayer(other) && al::isSensorEnemyAttack(self)) {
        al::calcUpDir(&up, this);
        if (al::isHitPlaneSensor(self, other, up)) rp::sendMsgEnemyAttackUnlessTrampled(other, self);
    }
}

void PooSpanner::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "PooSpanner", NULL);
    rp::initItemCoin(this, info, 3);
    makeActorDead();
}

void PooSpanner::appear()
{
    al::LiveActor::appear();
    al::LiveActor* breakModel = al::getSubActor(this, "\203\130\203\160\203\151\211\363\202\352\203\202\203\146\203\213" /* スパナ壊れモデル */);
    breakModel->kill();
    al::tryStartAction(this, "Spin");
    mLifeTimer = 0x96;
}

void PooSpanner::control()
{
    if (al::isCollided(this)) {
        al::startHitReactionBlowHit(this);
        al::LiveActor* breakModel = al::getSubActor(this, "\203\130\203\160\203\151\211\363\202\352\203\202\203\146\203\213" /* スパナ壊れモデル */);
        breakModel->appear();
        kill();
        return;
    }
    s32 lifeTimer = mLifeTimer;
    if (lifeTimer > 0) {
        mLifeTimer = lifeTimer - 1;
    } else {
        al::startHitReactionEnd(this);
        kill();
    }
    f32 scale = al::getScaleX(this) + 0.25f;
    if (scale < 0.0f) {
        scale = 0.0f;
    } else if (scale > 1.0f) {
        scale = 1.0f;
    }
    al::setScaleAll(this, scale);
}

PooSpanner::PooSpanner(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mLifeTimer = 0x96;
}

void rp::appearCountUpCoinAbove(al::LiveActor* actor)
{
    rp::appearCountUpCoinAbove(actor, al::getTrans(actor));
}

void rp::appearCountUpCoinAbove(al::LiveActor* actor, const sead::Vector3f& trans)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f appearTrans;
    sead::Vector3f coinTrans;
    sead::Vector3f playerTransH;
    sead::Vector3f toPlayerH;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    bool isMini = rp::isPlayerFigureMini();
    f32 x = trans.x;
    s32 v2 = isMini;
    f32 coinY = trans.y + 50.0f;
    coinTrans.z = trans.z;
    f32 coinHeight = v2 != 0 ? 325.0f : 350.0f;
    coinTrans.x = x;
    coinTrans.y = coinY;
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    y = coinTrans.y;
    z = playerTrans->z;
    f32 playerHeight = playerTrans->y - y;
    playerTransH.x = playerTrans->x;
    playerTransH.y = y;
    playerTransH.z = z;
    vector.setSub(playerTransH, coinTrans);
    f32 y2 = vector.y;
    f32 z2 = vector.z;
    toPlayerH.x = vector.x;
    toPlayerH.y = y2;
    toPlayerH.z = z2;
    bool isNearPlayer = al::isNearZero(toPlayerH, 60.0f);
    if (!isNearPlayer || !(200.0f > playerHeight) || !(playerHeight > 0.0f)) coinHeight = 200.0f;
    al::ISceneObj* itemDirector = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(itemDirector, 0x50) != 0 && ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainCountUpCoin(actor)) {
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor);
        vector3.x = 0.0f;
        vector3.y = coinHeight;
        vector3.z = 0.0f;
        vector2.setAdd(trans, vector3);
        f32 y3 = vector2.y;
        f32 z3 = vector2.z;
        appearTrans.x = vector2.x;
        appearTrans.y = y3;
        appearTrans.z = z3;
        al::ISceneObj* itemDirector2 = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(itemDirector2, 0x50) != 0) {
            CountUpCoin* countUpCoin = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
            al::setTrans(countUpCoin, appearTrans);
            al::resetPosition(countUpCoin);
            countUpCoin->appearCountUp(0);
        }
    }
}

void al::startHitReactionEnd(al::LiveActor* a1)
{
    al::startHitReaction(a1, "\217\111\227\271" /* 終了 */);
}

bool al::isHitPlaneSensor(al::HitSensor* self, al::HitSensor* other, const sead::Vector3f& normal)
{
    s32 work[10];
    f32 radius = other->mRadius;
    ((sead::Vector3f*)((s32)work + 0x18))->setSub(self->mPosition, other->mPosition);
    copy<3>((void*)((s32)work + 0xC), (void*)((s32)work + 0x18));
    al::parallelizeVec((sead::Vector3f*)work, normal, *(sead::Vector3f*)((s32)work + 0xC));
    f32 x9 = field<f32>(work, 0x0);
    f32 x10 = field<f32>(work, 0x4);
    f32 x11 = field<f32>(work, 0x8);
    return x9 * x9 + x10 * x10 + x11 * x11 < radius * radius ? 1 : 0;
}
