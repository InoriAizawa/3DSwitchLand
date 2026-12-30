#include "Enemy/Karon.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStateJumpOut.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KaronThrow.hpp"
#include "Enemy/RailPointList.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/WalkerStateChaseTypes.hpp"
#include "Enemy/WalkerStateWander.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Library/Nerve/KaronNrvAttackHit.hpp"
#include "Library/Nerve/KaronNrvBreak.hpp"
#include "Library/Nerve/KaronNrvChase.hpp"
#include "Library/Nerve/KaronNrvDown.hpp"
#include "Library/Nerve/KaronNrvJumpOut.hpp"
#include "Library/Nerve/KaronNrvLava.hpp"
#include "Library/Nerve/KaronNrvReaction.hpp"
#include "Library/Nerve/KaronNrvRecovery.hpp"
#include "Library/Nerve/KaronNrvSearch.hpp"
#include "Library/Nerve/KaronNrvTurn.hpp"
#include "Library/Nerve/KaronNrvWait.hpp"
#include "Library/Nerve/KaronNrvWander.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern u8 data_003BB750[];
extern u8 data_003BB760[];
extern u8 data_003BB770[];

bool Karon::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool result;
    if (!mFlags.mIsDead && !al::isNerve(this, &sKaronNrvDown) && !al::isNerve(this, &sKaronNrvBreak) && !al::isNerve(this, &sKaronNrvRecovery) && !al::isNerve(this, &sKaronNrvLava)) {
        if (al::isMsgPlayerInvincibleAttack(msg) && !al::isNerve(this, &sKaronNrvDown)) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::setNerve(this, &sKaronNrvDown);
            return true;
        }
        if (rp::isMsgPlayerTrample(msg, other, self) || rp::isMsgPlayerHipDropAll(msg) || al::isMsgPlayerTailAttack(msg) || al::isMsgKickKouraAttack(msg) || al::isMsgKickStoneAttack(msg) || al::isMsgPlayerBoomerangAttack(msg)) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            if (al::isMsgPlayerTailAttack(msg) || al::isMsgPlayerBoomerangAttack(msg)) al::startHitReactionBreak(this);
            al::setNerve(this, &sKaronNrvBreak);
            return true;
        }
        if (!al::isMsgPlayerFireBallAttack(msg)) {
            result = al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 0.05f);
            if (!result) return result;
        } else {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            if (!al::isNerve(this, &sKaronNrvReaction)) al::setNerve(this, &sKaronNrvReaction);
        }
        return true;
    }
    result = false;
    return result;
}

void Karon::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sKaronNrvBreak) && !al::isNerve(this, &sKaronNrvRecovery) && !al::isNerve(this, &sKaronNrvLava)) {
        if (al::isSensorEnemy(other)) {
            al::sendMsgPushAndKillVelocityToTarget(this, self, other);
            return;
        }
        if (al::isSensorName(self, "Attack") && al::isSensorPlayer(other) && !al::isNerve(this, &sKaronNrvRecovery) && !al::isNerve(this, &sKaronNrvDown) && !al::isNerve(this, &sKaronNrvBreak) && !al::isNerve(this, &sKaronNrvAttackHit)) {
            al::sendMsg41(other, self);
            if (rp::sendMsgEnemyAttackUnlessTrampled(other, self)) al::setNerve(this, &sKaronNrvAttackHit);
        }
    }
}

bool Karon::isFaceToPlayer()
{
    sead::Vector3f playerDir;
    sead::Vector3f vector;
    if (!rp::isPlayerStatueOnGround()) {
        sead::Vector3f* playerTrans = &rp::getPlayerPos();
        vector.setSub(*playerTrans, al::getTrans(this));
        playerDir = vector;
        if (!al::normalizeOrZero(&playerDir)) {
            sead::Vector3f* front = &al::getFront(this);
            f32 cosine = front->x * playerDir.x + front->y * playerDir.y + front->z * playerDir.z;
            if (cosine < 0.0f) return false;
            if (cosine < -1.0f) {
                cosine = -1.0f;
            } else if (cosine > 1.0f) {
                cosine = 1.0f;
            }
            if (acosF(cosine) * 57.295776f >= 20.0f) return false;
        }
        return true;
    }
    return false;
}

void Karon::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Karon", NULL);
    initNerveStates();
    al::setColliderFilterSpecialPurpose(this, "\210\332\223\256\220\247\214\300" /* 移動制限 */);
    al::AreaObjGroup* areaObjGroup = al::createLinkAreaGroup(this, info, NULL, "\216\161\213\237\203\107\203\212\203\101\203\117\203\213\201\133\203\166" /* 子供エリアグループ */, "\216\161\213\237\203\107\203\212\203\101" /* 子供エリア */);
    mAreaObjGroup = areaObjGroup;
    if (areaObjGroup && areaObjGroup->mAreaObjNum > 0) mAreaObj = areaObjGroup->getAreaObj(0);
    rp::initItemCountUpCoin(this, info, 1);
    makeActorAppeared();
}

void Karon::initNerveStates()
{
    al::initNerve(this, &sKaronNrvWander, 3);
    void* chaseMemory = operator new(0x24);
    void* chaseState = chaseMemory;
    if (chaseState) {
        new (chaseState) WalkerStateChase(this, al::getFrontPtr(this), &sKaronWalkerParam, &sKaronChaseParam, false);
        chaseMemory = chaseState;
    }
    mChaseState = (WalkerStateChase*)chaseMemory;
    mJumpOutState = new EnemyStateJumpOut(this, sKaronWalkerParam.mGravity);
    void* wanderMemory = operator new(32);
    void* wanderState = wanderMemory;
    if (wanderState) {
        new (wanderState) WalkerStateWander(this, al::getFrontPtr(this), &sKaronWalkerParam, &sKaronWanderParam);
        wanderMemory = wanderState;
    }
    mWanderState = (WalkerStateWander*)wanderMemory;
    al::initNerveState(this, mChaseState, &sKaronNrvChase, (const char*)data_003BB770);
    al::initNerveState(this, mJumpOutState, &sKaronNrvJumpOut, (const char*)data_003BB760);
    al::initNerveState(this, mWanderState, &sKaronNrvWander, (const char*)data_003BB750);
}

Karon::Karon(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mChaseState = NULL;
    mJumpOutState = NULL;
    mWanderState = NULL;
    mAreaObjGroup = NULL;
    mAreaObj = NULL;
    unk78 = *&sead::Vector3f::zero;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mAreaNearestPos.z = sead::Vector3f::zero.z;
    mAreaNearestPos.x = x5;
    mAreaNearestPos.y = y;
}

void KaronNrvDown::execute(al::NerveKeeper* a1)
{
    sead::Vector3f coinPos;
    sead::Vector3f vector;
    Karon* host = (Karon*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Down");
        al::startHitReactionDeath(host);
    }
    host->updateVelocity();
    if (al::isActionEnd(host)) {
        vector.setAdd(al::getTrans(host), sKaronCoinOffset);
        coinPos = vector;
        rp::appearCountUpCoin(host, coinPos);
        host->kill();
    }
}

void KaronNrvTurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    sead::Vector3f playerDir;
    f32 friction;
    f32 accel;
    Karon* host = (Karon*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Turn");
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    vector.setSub(*playerTrans, al::getTrans(host));
    playerDir = vector;
    if (al::isOnGround(host, 0)) {
        friction = 0.8f;
    } else {
        friction = 0.96f;
    }
    f32 speedScale = friction;
    if (al::isOnGround(host, 0)) {
        accel = 0.5f;
    } else {
        accel = 2.4f;
    }
    al::walkAndTurnToDirection(host, playerDir, true, 0.0f, accel, speedScale, 5.0f);
    if (!rp::isCollidedFloorCode2(host)) {
        if (al::isGreaterStep(host, 0x3C) || host->isFaceToPlayer()) {
            if (!rp::isPlayerStatueOnGround()) {
                al::setNerve(host, &sKaronNrvSearch);
                return;
            }
            al::setNerve(host, &sKaronNrvWait);
        }
    } else {
        al::setNerve(host, &sKaronNrvLava);
    }
}

void KaronNrvWait::execute(al::NerveKeeper* a1)
{
    Karon* host = (Karon*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    host->updateVelocity();
    sead::Vector3f* trans = &al::getTrans(host);
    al::AreaObj* areaObj = al::tryFindAreaObj(host->mAreaObjGroup, *trans);
    if (areaObj) host->mAreaObj = areaObj;
    al::keepInArea(&host->mAreaNearestPos, host, host->mAreaObjGroup, host->mAreaObj);
    if (!al::isGreaterStep(host, 0x1E)) return;
    al::setNerve(host, &sKaronNrvWander);
}

void KaronNrvBreak::execute(al::NerveKeeper* a1)
{
    Karon* host = (Karon*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Break");
        al::onDrawClipping(host);
    }
    if (rp::isCollidedFloorCode2(host)) {
        al::setNerve(host, &sKaronNrvLava);
        return;
    }
    host->updateVelocity();
    if (!al::isGreaterStep(host, 0x96)) return;
    al::setNerve(host, &sKaronNrvRecovery);
}

void KaronNrvChase::execute(al::NerveKeeper* a1)
{
    Karon* host = (Karon*)a1->mHost;
    if (rp::isCollidedFloorCode2(host)) {
        al::setNerve(host, &sKaronNrvLava);
        return;
    }
    if (!al::updateNerveStateAndNextNerve(host, &sKaronNrvWait)) {
        sead::Vector3f* trans = &al::getTrans(host);
        al::AreaObj* areaObj = al::tryFindAreaObj(host->mAreaObjGroup, *trans);
        if (areaObj) host->mAreaObj = areaObj;
        if (al::keepInArea(&host->mAreaNearestPos, host, host->mAreaObjGroup, host->mAreaObj) && !al::isInAreaObj(host->mAreaObjGroup, rp::getPlayerPos())) al::setNerve(host, &sKaronNrvWait);
    }
}

void KaronNrvLava::execute(al::NerveKeeper* a1)
{
    Karon* host = (Karon*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::onDrawClipping(host);
        al::offCollide(host);
        if (!al::isSklAnimPlaying(host, "Down", 0) && !al::isSklAnimPlaying(host, "Break", 0)) al::tryStartAction(host, "Down");
        al::startHitReaction(host, "\227\156\212\342" /* 溶岩 */);
    }
    host->updateVelocity();
    if (!al::isGreaterStep(host, 0x3C)) return;
    host->kill();
}

void KaronNrvSearch::execute(al::NerveKeeper* a1)
{
    Karon* host = (Karon*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Search");
    host->updateVelocity();
    if (rp::isCollidedFloorCode2(host)) {
        al::setNerve(host, &sKaronNrvLava);
        return;
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKaronNrvChase);
}

void KaronNrvWander::execute(al::NerveKeeper* a1)
{
    Karon* host = (Karon*)a1->mHost;
    al::updateNerveState(host);
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (rp::isCollidedFloorCode2(host)) {
        al::setNerve(host, &sKaronNrvLava);
        return;
    }
    if (!rp::isPlayerStatueOnGround() && (!host->mAreaObjGroup || al::isInAreaObj(host->mAreaObjGroup, rp::getPlayerPos()))) {
        sead::Vector3f* vector3f = &al::getFront(host);
        if (al::isInSightFan(host, rp::getPlayerPos(), *vector3f, 500.0f, 70.0f, 80.0f) || al::isNear(host, rp::getPlayerPos(), 500.0f)) al::setNerve(host, &sKaronNrvTurn);
    }
}

void KaronNrvJumpOut::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((Karon*)a1->mHost, &sKaronNrvWander);
}

void KaronNrvRecovery::execute(al::NerveKeeper* a1)
{
    Karon* host = (Karon*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Recovery");
    host->updateVelocity();
    if (rp::isCollidedFloorCode2(host)) {
        al::setNerve(host, &sKaronNrvLava);
        return;
    }
    if (!al::isActionEnd(host)) return;
    al::invalidateDrawClipping(host);
    if (!rp::isPlayerStatueOnGround() && (!host->mAreaObjGroup || al::isInAreaObj(host->mAreaObjGroup, rp::getPlayerPos()))) {
        sead::Vector3f* vector3f = &al::getFront(host);
        if (al::isInSightFan(host, rp::getPlayerPos(), *vector3f, 500.0f, 70.0f, 80.0f) || al::isNear(host, rp::getPlayerPos(), 500.0f)) {
            al::setNerve(host, &sKaronNrvTurn);
            return;
        }
    }
    al::setNerve(host, &sKaronNrvWander);
}

void KaronNrvAttackHit::execute(al::NerveKeeper* a1)
{
    Karon* host = (Karon*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackHit");
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    if (!rp::isPlayerStatueOnGround() && (!host->mAreaObjGroup || al::isInAreaObj(host->mAreaObjGroup, rp::getPlayerPos()))) {
        sead::Vector3f* vector3f = &al::getFront(host);
        if (al::isInSightFan(host, rp::getPlayerPos(), *vector3f, 500.0f, 70.0f, 80.0f) || al::isNear(host, rp::getPlayerPos(), 500.0f)) {
            al::setNerve(host, &sKaronNrvTurn);
            return;
        }
    }
    al::setNerve(host, &sKaronNrvWait);
}

void KaronNrvReaction::execute(al::NerveKeeper* a1)
{
    Karon* host = (Karon*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Reaction");
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKaronNrvWait);
}
