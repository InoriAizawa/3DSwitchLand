#include "Enemy/KuriboTailSearch.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyCounter.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/KuriboTailSearchFunctor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KuriboTailSearchNrvAttack.hpp"
#include "Library/Nerve/KuriboTailSearchNrvBlowDown.hpp"
#include "Library/Nerve/KuriboTailSearchNrvHipDropDown.hpp"
#include "Library/Nerve/KuriboTailSearchNrvJump.hpp"
#include "Library/Nerve/KuriboTailSearchNrvJumpSign.hpp"
#include "Library/Nerve/KuriboTailSearchNrvJumpWait.hpp"
#include "Library/Nerve/KuriboTailSearchNrvLand.hpp"
#include "Library/Nerve/KuriboTailSearchNrvPressDown.hpp"
#include "Library/Nerve/KuriboTailSearchNrvSwitchWait.hpp"
#include "Library/Nerve/KuriboTailSearchNrvTurn.hpp"
#include "Library/Nerve/KuriboTailSearchNrvWaitSpin.hpp"
#include "Library/Nerve/KuriboTailSearchNrvWalk.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern s32 data_003BBC64;
extern s32 data_003BBC68;

bool KuriboTailSearch::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    KuriboTailSearchNrvHipDropDown* kuriboTailSearchNrvHipDropDown;
    if (!al::isNerve(this, &sKuriboTailSearchNrvPressDown) && !al::isNerve(this, &sKuriboTailSearchNrvBlowDown) && !al::isNerve(this, &sKuriboTailSearchNrvHipDropDown) && al::isSensorName(self, "Body")) {
        if (!al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 0.01f)) {
            if (rp::isMsgPlayerHipDropAll(msg)) {
                kuriboTailSearchNrvHipDropDown = &sKuriboTailSearchNrvHipDropDown;
            } else {
                kuriboTailSearchNrvHipDropDown = (KuriboTailSearchNrvHipDropDown*)&sKuriboTailSearchNrvPressDown;
            }
            if (!rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, kuriboTailSearchNrvHipDropDown) && !rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState, &sKuriboTailSearchNrvBlowDown)) return false;
        }
        return true;
    }
    return false;
}

void KuriboTailSearch::startWaitSpin()
{
    al::setNerve(this, &sKuriboTailSearchNrvWaitSpin);
}

void KuriboTailSearch::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isNerve(this, &sKuriboTailSearchNrvPressDown) && !al::isNerve(this, &sKuriboTailSearchNrvBlowDown) && !al::isNerve(this, &sKuriboTailSearchNrvHipDropDown)) {
        if (al::isSensorPlayer(other)) {
            if (al::isSensorName(self, "Attack")) {
                al::sendMsg41(other, self);
                rp::sendMsgEnemyAttackUnlessTrampled(other, self);
            }
            if (al::isSensorName(self, "TailAttack") && al::isNerve(this, &sKuriboTailSearchNrvAttack)) rp::sendMsgEnemyAttackUnlessTrampled(other, self);
        }
        if (al::isSensorEnemy(other)) al::sendMsgPushAndKillVelocityToTarget(this, self, other);
    }
}

void KuriboTailSearch::limitVelocity()
{
    sead::Vector3f velocity;
    sead::Vector3f* currentVelocity = &al::getVelocity(this);
    f32 x5 = currentVelocity->x;
    f32 y = currentVelocity->y;
    f32 velocityZ = currentVelocity->z;
    velocity.z = velocityZ;
    velocity.x = x5;
    velocity.y = y;
    f32 speed = __builtin_sqrtf(x5 * x5 + y * y + velocityZ * velocityZ);
    if (speed > 30.0f) {
        if (speed > 0.0f) {
            f32 limitRate = 30.0f / speed;
            velocity.x = x5 * limitRate;
            velocity.y = y * limitRate;
            velocity.z = velocityZ * limitRate;
        }
        al::setVelocity(this, velocity);
    }
}

void KuriboTailSearch::init(const al::ActorInitInfo& info)
{
    al::FunctorBase appearFunctor;
    al::initActorWithArchiveName(this, info, "KuriboTailSearch", NULL);
    if (!al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) {
        al::initNerve(this, &sKuriboTailSearchNrvWalk, 2);
    } else {
        al::initNerve(this, &sKuriboTailSearchNrvSwitchWait, 2);
    }
    EnemyStateBlowDown* blowDownState = new EnemyStateBlowDown(this, NULL, NULL, false);
    mBlowDownState = blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sKuriboTailSearchNrvBlowDown, "state:Blow");
    EnemyStatePressDown* hipDropDownState = new EnemyStatePressDown(this, NULL, NULL);
    mHipDropDownState = hipDropDownState;
    al::initNerveState(this, (al::NerveStateBase*)hipDropDownState, &sKuriboTailSearchNrvHipDropDown, "state:HipDropDown");
    rp::initItemCoin(this, info, 1);
    rp::initItemSuperLeaf(this, info);
    al::setColliderFilterSpecialPurpose(this, "\210\332\223\256\220\247\214\300" /* 移動制限 */);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    s32 v22 = data_003BBC68;
    appearFunctor.mFunction = data_003BBC64;
    appearFunctor.mFunctionAdjustment = v22;
    field<s32>(&appearFunctor, 0x0) = (s32)data_003D5C7C;
    appearFunctor.mObject = this;
    if (!al::listenStageSwitchOnAppear(&((al::IUseStageSwitch&)*this), appearFunctor)) {
        makeActorAppeared();
        return;
    }
    makeActorDead();
}

void KuriboTailSearch::setEnemyCounter(EnemyCounter* counter)
{
    mEnemyCounter = counter;
}

KuriboTailSearch::KuriboTailSearch(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mJumpSpeedH = 0.0f;
    mJumpSpeedV = 0.0f;
    mBlowDownState = NULL;
    mHipDropDownState = NULL;
    mEnemyCounter = NULL;
}

void KuriboTailSearchNrvBlowDown::execute(al::NerveKeeper* a1)
{
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    EnemyCounter* enemyCounter = host->mEnemyCounter;
    if (!enemyCounter || !enemyCounter->mIsItemMemberNext) {
        rp::appearCoinByBlowDown(host, host->mBlowDownState);
    } else {
        sead::Quatf* quat = &al::getQuat(host);
        rp::appearItemSuperLeaf(host, al::getTrans(host), *quat);
        al::startHitReaction(host, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    }
    host->kill();
}

void KuriboTailSearchNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f frontDir;
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::calcFrontDir(&frontDir, host);
        al::setVelocityBlowDir(host, frontDir, host->mJumpSpeedH, host->mJumpSpeedV);
        al::tryStartAction(host, "Jump");
    }
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKuriboTailSearchNrvJumpWait);
}

void KuriboTailSearchNrvWalk::execute(al::NerveKeeper* a1)
{
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Walk");
    host->updateVelocity();
    if (al::isNear(host, rp::getPlayerTrans(), 1000.0f) && !rp::isPlayerStatueOnGround()) {
        al::setNerve(host, &sKuriboTailSearchNrvTurn);
        return;
    }
    if (!al::isGreaterEqualStep(host, 0x28)) return;
    al::setNerve(host, &sKuriboTailSearchNrvWaitSpin);
}

void KuriboTailSearchNrvAttack::execute(al::NerveKeeper* a1)
{
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Attack");
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKuriboTailSearchNrvWalk);
}

void KuriboTailSearchNrvTurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f toPlayer;
    sead::Vector3f dirToPlayer;
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Walk");
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    toPlayer.setSub(*playerPos, al::getTrans(host));
    dirToPlayer = toPlayer;
    al::normalizeOrDirZ(&dirToPlayer);
    al::turnQuatToDirection(host, dirToPlayer, 12.0f);
    host->updateVelocity();
    if (!rp::isPlayerStatueOnGround()) {
        if (al::isGreaterEqualStep(host, 0xE)) al::setNerve(host, &sKuriboTailSearchNrvJumpSign);
    } else {
        al::setNerve(host, &sKuriboTailSearchNrvWalk);
    }
}

void KuriboTailSearchNrvJumpSign::execute(al::NerveKeeper* a1)
{
    sead::Vector3f toPlayer;
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* playerPos = &rp::getPlayerTrans();
        toPlayer.setSub(*playerPos, al::getTrans(host));
        f32 x9 = toPlayer.x;
        f32 y = toPlayer.y;
        f32 z = toPlayer.z;
        f32 distance = __builtin_sqrtf(x9 * x9 + y * y + z * z);
        if (distance < 100.0f) {
            distance = 100.0f;
        } else if (distance > 350.0f) {
            distance = 350.0f;
        }
        host->mJumpSpeedV = 24.05f;
        host->mJumpSpeedH = distance * 0.027027028f;
        al::tryStartAction(host, "JumpSign");
    }
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKuriboTailSearchNrvJump);
}

void KuriboTailSearchNrvJumpWait::execute(al::NerveKeeper* a1)
{
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    if (!rp::killByDeathAreaOrFloorCode(host)) {
        if (al::isFirstStep(host)) al::tryStartAction(host, "JumpWait");
        host->updateVelocity();
        if (al::isOnGround(host, 0)) al::setNerve(host, &sKuriboTailSearchNrvLand);
    }
}

void KuriboTailSearchNrvWaitSpin::execute(al::NerveKeeper* a1)
{
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "WaitSpin");
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKuriboTailSearchNrvWalk);
}

void KuriboTailSearchNrvPressDown::execute(al::NerveKeeper* a1)
{
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "PressDown");
    }
    EnemyCounter* enemyCounter = host->mEnemyCounter;
    if (!enemyCounter || !enemyCounter->mIsItemMemberNext) rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    al::startHitReactionDeath(host);
    EnemyCounter* enemyCounter2 = host->mEnemyCounter;
    if (enemyCounter2 && enemyCounter2->mIsItemMemberNext) {
        sead::Quatf* quat = &al::getQuat(host);
        rp::appearItemSuperLeaf(host, al::getTrans(host), *quat);
        al::startHitReaction(host, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    }
    host->kill();
}

void KuriboTailSearchNrvSwitchWait::execute(al::NerveKeeper* a1)
{
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    if (!al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) return;
    al::setNerve(host, &sKuriboTailSearchNrvTurn);
}

void KuriboTailSearchNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    EnemyCounter* enemyCounter = host->mEnemyCounter;
    if (!enemyCounter || !enemyCounter->mIsItemMemberNext) rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::updateNerveState(host)) return;
    EnemyCounter* enemyCounter2 = host->mEnemyCounter;
    if (enemyCounter2 && enemyCounter2->mIsItemMemberNext) {
        sead::Quatf* quat = &al::getQuat(host);
        rp::appearItemSuperLeaf(host, al::getTrans(host), *quat);
        al::startHitReaction(host, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    }
    host->kill();
}
