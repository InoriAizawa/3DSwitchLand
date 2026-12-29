#include "Enemy/TogeMetbo.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/KuriboTowerReflect.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/WalkerStateChaseTypes.hpp"
#include "Enemy/WalkerStateWander.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/TogeMetboNrvAttackEnd.hpp"
#include "Library/Nerve/TogeMetboNrvAttackFall.hpp"
#include "Library/Nerve/TogeMetboNrvAttackJump.hpp"
#include "Library/Nerve/TogeMetboNrvAttackSign.hpp"
#include "Library/Nerve/TogeMetboNrvBlowDown.hpp"
#include "Library/Nerve/TogeMetboNrvChase.hpp"
#include "Library/Nerve/TogeMetboNrvFall.hpp"
#include "Library/Nerve/TogeMetboNrvLand.hpp"
#include "Library/Nerve/TogeMetboNrvPressDown.hpp"
#include "Library/Nerve/TogeMetboNrvReactionFireBall.hpp"
#include "Library/Nerve/TogeMetboNrvRecover.hpp"
#include "Library/Nerve/TogeMetboNrvRecoverSign.hpp"
#include "Library/Nerve/TogeMetboNrvSearch.hpp"
#include "Library/Nerve/TogeMetboNrvSwoon.hpp"
#include "Library/Nerve/TogeMetboNrvTailDown.hpp"
#include "Library/Nerve/TogeMetboNrvTurn.hpp"
#include "Library/Nerve/TogeMetboNrvWander.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/RestartObj.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

bool TogeMetbo::isTramplable()
{
    bool v4;
    if (!al::isNerve(this, &sTogeMetboNrvAttackEnd) && !al::isNerve(this, &sTogeMetboNrvSwoon) && !al::isNerve(this, &sTogeMetboNrvTailDown)) {
        v4 = al::isNerve(this, &sTogeMetboNrvRecoverSign);
        if (!v4) return v4;
    }
    v4 = true;
    return v4;
}

bool TogeMetbo::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v = al::isSensorEnemyBody(self);
    if (v) {
        if (!al::isNerve(this, &sTogeMetboNrvPressDown) && !al::isNerve(this, &sTogeMetboNrvBlowDown)) {
            if (!rp::tryKillByMsg(msg, this)) {
                if (al::isMsgPlayerTailAttack(msg)) {
                    if ((!al::isNerve(this, &sTogeMetboNrvTailDown) || !al::isLessStep(this, 0xF)) && (al::isNerve(this, &sTogeMetboNrvAttackJump) || al::isNerve(this, &sTogeMetboNrvAttackFall) || isTramplable())) {
                        rp::startHitReactionAttackerByMsg(msg, self, other);
                        if (rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown)) goto LD1;
                    }
                    if (al::isNerve(this, &sTogeMetboNrvTailDown)) return false;
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    al::startHitReaction(this, "\202\265\202\301\202\333" /* しっぽ */);
                    al::setNerve(this, &sTogeMetboNrvTailDown);
                    v = true;
                    return v;
                }
                if (!isTramplable() && !al::isNerve(this, &sTogeMetboNrvRecover) && al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 5.0f)) return true;
                if (al::isNerve(this, &sTogeMetboNrvAttackJump) || al::isNerve(this, &sTogeMetboNrvAttackFall)) return false;
                if (!rp::isMsgPlayerTrample(msg, other, self) || !isTramplable()) {
                    if (rp::isMsgPlayerHipDropAll(msg)) {
                        if (al::isMsg9(msg)) {
                            rp::startBlowDownByMsg(msg, other, self, mStateBlowDown);
                            goto LD1;
                        }
                        if (isTramplable()) goto LA2;
                    }
                    if ((al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangReflect(msg) || al::isMsgKickStoneAttack(msg)) && !isTramplable()) {
                        rp::startHitReactionAttackerByMsg(msg, self, other);
                        if (al::isMsgPlayerBoomerangReflect(msg)) al::startHitReaction(this, "\203\165\201\133\203\201\203\211\203\223\222\265\202\313\225\324\202\265" /* ブーメラン跳ね返し */);
                        al::setNerve(this, &sTogeMetboNrvReactionFireBall);
                        return true;
                    }
                    if (al::isMsgPlayerBoomerangAttack(msg)) {
                        v = isTramplable();
                        if (!v) return v;
                    }
                    v = rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown);
                    if (!v) return v;
                    goto LD1;
                }
            LA2:;
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::setNerve(this, &sTogeMetboNrvPressDown);
                return true;
            LD1:;
                al::setNerve(this, &sTogeMetboNrvBlowDown);
            } else {
                rp::appearCoinByMsg(this, msg);
            }
            return true;
        }
        return false;
    }
    return v;
}

void TogeMetbo::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isNerve(this, &sTogeMetboNrvPressDown) && !al::isNerve(this, &sTogeMetboNrvBlowDown)) {
        if (al::isSensorPlayer(other) && al::isSensorEnemyAttack(self)) {
            if (!al::isNerve(this, &sTogeMetboNrvSwoon)) {
                al::sendMsg41(other, self);
            } else {
                al::sendMsg42(other, self);
            }
            if (isTramplable()) return;
            if (al::sendMsgEnemyAttack(other, self)) {
                if (al::isNerve(this, &sTogeMetboNrvAttackJump) || al::isNerve(this, &sTogeMetboNrvAttackFall)) return;
                al::setNerve(this, &sTogeMetboNrvWander);
                return;
            }
        }
        if (al::isSensorEnemy(other) && al::isSensorEnemyBody(self)) al::sendMsgPushAndKillVelocityToTarget(this, self, other);
    }
}

void TogeMetboNrvAttackJump::execute(al::NerveKeeper* a1)
{
    ((TogeMetbo*)a1->mHost)->exeAttackJump();
}

void TogeMetbo::init(const al::ActorInitInfo& info)
{
    s32 isLargeShadow[2];
    al::initActorWithArchiveName(this, info, "TogeMetbo", NULL);
    al::setColliderFilterSpecialPurpose(this, "\210\332\223\256\220\247\214\300" /* 移動制限 */);
    rp::initItemCoin(this, info, 1);
    field<u8>(isLargeShadow, 0x0) = 0;
    al::tryGetArg0((bool*)isLargeShadow, info);
    if (field<u8>(isLargeShadow, 0x0) != 0) al::setShadowSizeRateAll(this, sTogeMetboShadowSizeRate);
    al::initNerve(this, &sTogeMetboNrvWander, 3);
    void* p = operator new(32);
    void* p2 = p;
    if (p2) {
        new (p2) WalkerStateWander(this, al::getFrontPtr(this), &sTogeMetboWalkerStateParam, &sTogeMetboWalkerStateWanderParam);
        p = p2;
    }
    mStateWander = (WalkerStateWander*)p;
    void* p3 = operator new(0x24);
    void* p4 = p3;
    if (p4) {
        new (p4) WalkerStateChase(this, al::getFrontPtr(this), &sTogeMetboWalkerStateParam, &sTogeMetboWalkerStateChaseParam, false);
        p3 = p4;
    }
    mStateChase = (WalkerStateChase*)p3;
    mStateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    al::initNerveState(this, mStateWander, &sTogeMetboNrvWander, "[State] \234\160\234\152" /* [State] 徘徊 */);
    al::initNerveState(this, mStateChase, &sTogeMetboNrvChase, "[State] \222\307\202\242\202\251\202\257" /* [State] 追いかけ */);
    al::initNerveState(this, mStateBlowDown, &sTogeMetboNrvBlowDown, "[State] \220\201\202\301\224\362\202\321\216\200" /* [State] 吹っ飛び死 */);
    al::trySyncStageSwitchAppear(this);
}

void TogeMetbo::kill()
{
    al::startHitReactionDeath(this);
    al::LiveActor::kill();
}

void TogeMetbo::control()
{
    if (!rp::killByDeathAreaOrFloorCode(this)) return;
    kill();
}

TogeMetbo::TogeMetbo(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateWander = NULL;
    mStateChase = NULL;
    mStateBlowDown = NULL;
}

void TogeMetboNrvFall::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Fall");
    rp::updateWalkerVelocity(host, &sTogeMetboWalkerStateParam);
    if (!al::isOnGround(host, 0)) return;
    al::setNerve(host, &sTogeMetboNrvLand);
}

void TogeMetboNrvSearch::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Search");
    rp::updateWalkerVelocity(host, &sTogeMetboWalkerStateParam);
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    sead::Vector3f* vector3f2 = al::getFrontPtr(host);
    al::turnVecToTarget(host, vector3f2, *vector3f, sTogeMetboWalkerStateChaseParam.mTurnSpeedDegree);
    if (!al::isActionEnd(host)) return;
    if (!rp::isPlayerStatueOnGround()) {
        al::setNerve(host, &sTogeMetboNrvChase);
        return;
    }
    al::setNerve(host, &sTogeMetboNrvWander);
}

void TogeMetboNrvLand::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Land");
    rp::updateWalkerVelocity(host, &sTogeMetboWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sTogeMetboNrvWander);
}

void TogeMetboNrvChase::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (!rp::isPlayerStatueOnGround() && rp::isNearPlayerTrans(host, 250.0f)) {
        al::setNerve(host, &sTogeMetboNrvAttackSign);
        return;
    }
    if (al::updateNerveStateAndNextNerve(host, &sTogeMetboNrvWander)) {
        sead::Vector3f* vector3f = &al::getTrans(host);
        host->mStateWander->setWanderCenter(*vector3f);
        return;
    }
    if (al::isOnGround(host, 3)) return;
    al::setNerve(host, &sTogeMetboNrvFall);
}

void TogeMetboNrvSwoon::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Swoon");
    rp::updateWalkerVelocity(host, &sTogeMetboWalkerStateParam);
    if (!al::isStep(host, 0x3C)) return;
    al::setNerve(host, &sTogeMetboNrvRecoverSign);
}

void TogeMetboNrvWander::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    al::updateNerveState(host);
    if (!rp::isPlayerStatueOnGround() && rp::isFindPlayer(host, al::getFront(host), &sTogeMetboWalkerStateParam)) {
        al::setNerve(host, &sTogeMetboNrvTurn);
        return;
    }
    if (al::isOnGround(host, 3)) return;
    al::setNerve(host, &sTogeMetboNrvFall);
}

void TogeMetboNrvRecover::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Recover");
    rp::updateWalkerVelocity(host, &sTogeMetboWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::validateClipping(host);
    al::setNerve(host, &sTogeMetboNrvWander);
}

void TogeMetboNrvBlowDown::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void TogeMetboNrvTailDown::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "TailDown");
    rp::updateWalkerVelocity(host, &sTogeMetboWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::tryStartAction(host, "AttackEnd");
    al::setNerve(host, &sTogeMetboNrvAttackEnd);
}

void TogeMetboNrvAttackEnd::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* vector3f = al::getVelocityPtr(host);
        vector3f->x = 0.0f;
        vector3f->y = 0.0f;
        vector3f->z = 0.0f;
    }
    rp::updateWalkerVelocity(host, &sTogeMetboWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sTogeMetboNrvSwoon);
}

void TogeMetboNrvPressDown::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "PressDown");
    rp::updateWalkerVelocity(host, &sTogeMetboWalkerStateParam);
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void TogeMetboNrvAttackFall::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackFall");
    sead::Vector3f* vector3f = al::getVelocityPtr(host);
    vector3f->x *= 0.98f;
    f32* p = &al::getVelocityPtr(host)->y;
    *p -= 5.0f;
    f32* p2 = &al::getVelocityPtr(host)->z;
    *p2 *= 0.98f;
    if (!al::isCollidedGround(host)) return;
    al::tryStartAction(host, "AttackEnd");
    al::setNerve(host, &sTogeMetboNrvAttackEnd);
}

void TogeMetboNrvAttackSign::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "AttackSign");
        al::invalidateClipping(host);
    }
    rp::updateWalkerVelocity(host, &sTogeMetboWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sTogeMetboNrvAttackJump);
}

void TogeMetboNrvRecoverSign::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "RecoverSign");
    rp::updateWalkerVelocity(host, &sTogeMetboWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sTogeMetboNrvRecover);
}

void TogeMetboNrvTurn::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Walk");
    rp::updateWalkerVelocity(host, &sTogeMetboWalkerStateParam);
    if (rp::isPlayerStatueOnGround()) {
        al::setNerve(host, &sTogeMetboNrvWander);
        return;
    }
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    if (!al::turnVecToTarget(host, al::getFrontPtr(host), *vector3f, sTogeMetboWalkerStateChaseParam.mTurnSpeedDegree)) return;
    al::setNerve(host, &sTogeMetboNrvSearch);
}

void TogeMetboNrvReactionFireBall::execute(al::NerveKeeper* a1)
{
    TogeMetbo* host = (TogeMetbo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "ReactionFireBall");
    rp::updateWalkerVelocity(host, &sTogeMetboWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sTogeMetboNrvWander);
}
