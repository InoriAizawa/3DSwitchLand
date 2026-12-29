#include "Enemy/PukupukuFromGenerator.hpp"

#include "Effect/EffectObjLiftLiner.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/PukupukuGenerator.hpp"
#include "Enemy/PukupukuGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/PukupukuFromGeneratorNrvAppear.hpp"
#include "Library/Nerve/PukupukuFromGeneratorNrvBlowDown.hpp"
#include "Library/Nerve/PukupukuFromGeneratorNrvDisappear.hpp"
#include "Library/Nerve/PukupukuFromGeneratorNrvHipDropDown.hpp"
#include "Library/Nerve/PukupukuFromGeneratorNrvMove.hpp"
#include "Library/Nerve/PukupukuFromGeneratorNrvPressDown.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PukupukuGenerator::appearCoinByBlowDown(al::LiveActor* actor, EnemyStateBlowDown* state)
{
    if (mCoinNum < 3) {
        rp::appearCoinByBlowDown(this, al::getTrans(actor), state);
        mCoinNum++;
    }
}

bool PukupukuFromGenerator::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v4;
    PukupukuFromGeneratorNrvHipDropDown* pukupukuFromGeneratorNrvHipDropDown;
    if (!al::isNerve(this, &sPukupukuFromGeneratorNrvPressDown) && !al::isNerve(this, &sPukupukuFromGeneratorNrvBlowDown) && !al::isNerve(this, &sPukupukuFromGeneratorNrvHipDropDown)) {
        v4 = al::isSensorName(self, "Body");
        if (v4) {
            if (rp::isMsgPlayerHipDropAll(msg)) {
                pukupukuFromGeneratorNrvHipDropDown = &sPukupukuFromGeneratorNrvHipDropDown;
            } else {
                pukupukuFromGeneratorNrvHipDropDown = (PukupukuFromGeneratorNrvHipDropDown*)&sPukupukuFromGeneratorNrvPressDown;
            }
            if (!rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, pukupukuFromGeneratorNrvHipDropDown)) {
                v4 = rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sPukupukuFromGeneratorNrvBlowDown);
                if (!v4) return v4;
            }
            return true;
        }
    } else {
        v4 = false;
    }
    return v4;
}

void PukupukuFromGenerator::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sPukupukuFromGeneratorNrvPressDown) || al::isNerve(this, &sPukupukuFromGeneratorNrvBlowDown) || al::isNerve(this, &sPukupukuFromGeneratorNrvHipDropDown) || !al::isSensorName(self, "Attack")) return;
    al::sendMsg41(other, self);
    al::sendMsgEnemyAttack(other, self);
}

void PukupukuFromGenerator::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Pukupuku", "FromGenerator");
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToStart(this);
    }
    al::initNerve(this, &sPukupukuFromGeneratorNrvAppear, 2);
    EnemyStateBlowDown* p = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = p;
    al::initNerveState(this, (al::NerveStateBase*)p, &sPukupukuFromGeneratorNrvBlowDown, "state:Blow");
    EnemyStatePressDown* p2 = new EnemyStatePressDown(this, NULL, NULL);
    mStatePressDown = p2;
    al::initNerveState(this, (al::NerveStateBase*)p2, &sPukupukuFromGeneratorNrvHipDropDown, "state:HipDropDown");
    al::offCollide(this);
    makeActorDead();
}

PukupukuFromGenerator::PukupukuFromGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveSpeed = 10.0f;
    mStateBlowDown = NULL;
    mStatePressDown = NULL;
    mGenerator = NULL;
}

void PukupukuFromGeneratorNrvBlowDown::execute(al::NerveKeeper* a1)
{
    PukupukuFromGenerator* host = (PukupukuFromGenerator*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    host->mGenerator->appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void PukupukuFromGeneratorNrvAppear::execute(al::NerveKeeper* a1)
{
    PukupukuFromGenerator* host = (PukupukuFromGenerator*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::turnQuatToDirection(host, al::getRailDir(host), 180.0f);
        al::tryStartAction(host, "Appear");
        if (!host->mFlags.mIsCollideOff) al::offCollide(host);
    }
    al::moveSyncRail(host, host->mMoveSpeed);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPukupukuFromGeneratorNrvMove);
}

void PukupukuFromGeneratorNrvMove::execute(al::NerveKeeper* a1)
{
    PukupukuFromGenerator* host = (PukupukuFromGenerator*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startHitReactionAppear(host);
        al::turnQuatToDirection(host, al::getRailDir(host), 180.0f);
        al::tryStartAction(host, "FlyWait");
    }
    al::moveSyncRail(host, host->mMoveSpeed);
    if (!al::isRailReachedEnd(host)) return;
    al::setNerve(host, &sPukupukuFromGeneratorNrvDisappear);
}

void PukupukuFromGeneratorNrvDisappear::execute(al::NerveKeeper* a1)
{
    PukupukuFromGenerator* host = (PukupukuFromGenerator*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Disappear");
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void PukupukuFromGeneratorNrvPressDown::execute(al::NerveKeeper* a1)
{
    PukupukuFromGenerator* host = (PukupukuFromGenerator*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "PressDown");
    }
    if (!al::isActionEnd(host)) return;
    host->mGenerator->appearCoin(host);
    al::startHitReactionDeath(host);
    host->kill();
}

void PukupukuFromGeneratorNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    PukupukuFromGenerator* host = (PukupukuFromGenerator*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    host->mGenerator->appearCoin(host);
    host->kill();
}
