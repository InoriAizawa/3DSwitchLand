#include "Enemy/Togezo.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/KuriboTowerReflect.hpp"
#include "Enemy/TogezoTypes.hpp"
#include "Enemy/Utsubo.hpp"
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
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/NrvTogezo__TogezoNrvAttack.hpp"
#include "Library/Nerve/NrvTogezo__TogezoNrvBlowDown.hpp"
#include "Library/Nerve/NrvTogezo__TogezoNrvChase.hpp"
#include "Library/Nerve/NrvTogezo__TogezoNrvSearch.hpp"
#include "Library/Nerve/NrvTogezo__TogezoNrvTurn.hpp"
#include "Library/Nerve/NrvTogezo__TogezoNrvWander.hpp"
#include "Library/Nerve/UtsuboNrvAttackSign.hpp"
#include "Library/Nerve/UtsuboNrvStandBy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

bool Togezo::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived = al::isSensorEnemyBody(self);
    if (isReceived) {
        if (al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 5.0f)) {
            isReceived = true;
        } else if (al::isNerve(this, &sTogezoNrvBlowDown)) {
            isReceived = false;
        } else {
            bool v4 = al::isMsg9(msg);
            EnemyStateBlowDown* stateBlowDown = mStateBlowDown;
            if (!v4) {
                isReceived = rp::tryReceiveMsgBlowDown(msg, other, self, stateBlowDown);
                if (!isReceived) return isReceived;
            } else {
                rp::startBlowDownByMsg(msg, other, self, stateBlowDown);
            }
            al::setNerve(this, &sTogezoNrvBlowDown);
            isReceived = true;
        }
    }
    return isReceived;
}

void Togezo::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isSensorPlayer(other) && al::isSensorEnemyAttack(self)) {
        al::sendMsg41(other, self);
        if (al::isNerve(this, &sTogezoNrvAttack) || al::isNerve(this, &sTogezoNrvBlowDown)) return;
        if (al::sendMsgEnemyAttack(other, self)) {
            al::setNerve(this, &sTogezoNrvAttack);
            return;
        }
    }
    if (al::isSensorEnemy(other) && al::isSensorEnemyBody(self)) al::sendMsgPushAndKillVelocityToTarget(this, self, other);
}

void Togezo::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Togezo", NULL);
    al::setColliderFilterSpecialPurpose(this, "\210\332\223\256\220\247\214\300" /* 移動制限 */);
    rp::initItemCoin(this, info, 1);
    al::initNerve(this, &sTogezoNrvWander, 3);
    void* stateWander = operator new(32);
    void* p2 = stateWander;
    if (p2) {
        new (p2) WalkerStateWander(this, al::getFrontPtr(this), &sTogezoWalkerStateParam, (WalkerStateWanderParam*)sTogezoWalkerStateWanderParam);
        stateWander = p2;
    }
    mStateWander = (WalkerStateWander*)stateWander;
    void* stateChase = operator new(0x24);
    void* p4 = stateChase;
    if (p4) {
        new (p4) WalkerStateChase(this, al::getFrontPtr(this), &sTogezoWalkerStateParam, (WalkerStateChaseParam*)sTogezoWalkerStateChaseParam, false);
        stateChase = p4;
    }
    mStateChase = (WalkerStateChase*)stateChase;
    mStateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    al::initNerveState(this, mStateWander, &sTogezoNrvWander, "[State] \234\160\234\152" /* [State] 徘徊 */);
    al::initNerveState(this, mStateChase, &sTogezoNrvChase, "[State] \222\307\202\242\202\251\202\257" /* [State] 追いかけ */);
    al::initNerveState(this, mStateBlowDown, &sTogezoNrvBlowDown, "[State] \220\201\202\301\224\362\202\321\216\200" /* [State] 吹っ飛び死 */);
    makeActorAppeared();
}

void Togezo::control()
{
    sead::Vector3f flatRate;
    sead::Vector3f fullRate;
    if (!al::isOnGround(this, 0)) {
        fullRate.x = 1.0f;
        fullRate.y = 1.0f;
        fullRate.z = 1.0f;
        al::setShadowSizeRateAll(this, fullRate);
    } else {
        flatRate.x = 1.0f;
        flatRate.y = 0.1f;
        flatRate.z = 1.0f;
        al::setShadowSizeRateAll(this, flatRate);
    }
    if (!rp::killByDeathAreaOrFloorCode(this)) return;
    kill();
}

Togezo::Togezo(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateWander = NULL;
    mStateChase = NULL;
    mStateBlowDown = NULL;
}

void Utsubo::startAttackSign()
{
    if (!al::isNerve(this, &sUtsuboNrvStandBy)) return;
    al::setNerve(this, &sUtsuboNrvAttackSign);
}

void NrvTogezo::TogezoNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Togezo* host = (Togezo*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void NrvTogezo::TogezoNrvSearch::execute(al::NerveKeeper* a1)
{
    Togezo* host = (Togezo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Search");
    rp::updateWalkerVelocity(host, &sTogezoWalkerStateParam);
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    al::turnVecToTarget(host, al::getFrontPtr(host), *vector3f, 6.0f);
    if (!al::isActionEnd(host)) return;
    if (!rp::isPlayerStatueOnGround()) {
        al::setNerve(host, &sTogezoNrvChase);
        return;
    }
    al::setNerve(host, &sTogezoNrvWander);
}

void NrvTogezo::TogezoNrvChase::execute(al::NerveKeeper* a1)
{
    Togezo* host = (Togezo*)a1->mHost;
    if (!al::updateNerveStateAndNextNerve(host, &sTogezoNrvWander)) return;
    sead::Vector3f* vector3f = &al::getTrans(host);
    host->mStateWander->setWanderCenter(*vector3f);
}

void NrvTogezo::TogezoNrvWander::execute(al::NerveKeeper* a1)
{
    Togezo* host = (Togezo*)a1->mHost;
    al::updateNerveState(host);
    if (rp::isPlayerStatueOnGround() || !rp::isFindPlayer(host, al::getFront(host), &sTogezoWalkerStateParam)) return;
    al::setNerve(host, &sTogezoNrvTurn);
}

void NrvTogezo::TogezoNrvTurn::execute(al::NerveKeeper* a1)
{
    Togezo* host = (Togezo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Turn");
    rp::updateWalkerVelocity(host, &sTogezoWalkerStateParam);
    if (rp::isPlayerStatueOnGround()) {
        al::setNerve(host, &sTogezoNrvWander);
        return;
    }
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    if (!al::turnVecToTarget(host, al::getFrontPtr(host), *vector3f, 6.0f)) return;
    al::setNerve(host, &sTogezoNrvSearch);
}

void NrvTogezo::TogezoNrvAttack::execute(al::NerveKeeper* a1)
{
    Togezo* host = (Togezo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackSuccess");
    rp::updateWalkerVelocity(host, &sTogezoWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sTogezoNrvWander);
}
