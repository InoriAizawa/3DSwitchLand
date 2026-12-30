#include "Enemy/PataKuribo.hpp"

#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyMsgUtil.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/PataKuriboNrvBlowDown.hpp"
#include "Library/Nerve/PataKuriboNrvHipDropDown.hpp"
#include "Library/Nerve/PataKuriboNrvMove.hpp"
#include "Library/Nerve/PataKuriboNrvPressDown.hpp"
#include "Library/Nerve/PataKuriboNrvTurn.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

bool PataKuribo::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v;
    if (!al::isMsgPlayerTrample(msg)) {
        if (!rp::isMsgPlayerHipDropAll(msg)) {
            if (!rp::isMsgBlowDown(msg)) {
                v = rp::tryKillByMsg(msg, this);
                if (!v) return v;
                rp::appearCoinByMsg(this, msg);
            } else {
                if (al::isNerve(this, &sPataKuriboNrvPressDown) || al::isNerve(this, &sPataKuriboNrvBlowDown) || al::isNerve(this, &sPataKuriboNrvHipDropDown)) return false;
                rp::startBlowDownByMsg(msg, other, self, mBlowDownState);
                al::setNerve(this, &sPataKuriboNrvBlowDown);
            }
            return true;
        }
        if (!al::isNerve(this, &sPataKuriboNrvPressDown) && !al::isNerve(this, &sPataKuriboNrvBlowDown) && !al::isNerve(this, &sPataKuriboNrvHipDropDown)) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::setNerve(this, &sPataKuriboNrvHipDropDown);
            return true;
        }
    } else if (!al::isNerve(this, &sPataKuriboNrvPressDown) && !al::isNerve(this, &sPataKuriboNrvBlowDown) && !al::isNerve(this, &sPataKuriboNrvHipDropDown)) {
        rp::startHitReactionAttackerByMsg(msg, self, other);
        al::setNerve(this, &sPataKuriboNrvPressDown);
        v = true;
        return v;
    }
    return false;
}

void PataKuribo::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sPataKuriboNrvPressDown) || al::isNerve(this, &sPataKuriboNrvBlowDown) || al::isNerve(this, &sPataKuriboNrvHipDropDown) || !al::isSensorName(self, "Attack") || rp::trySendMsgPush(self, other)) return;
    al::sendMsgEnemyAttack(other, self);
}

void PataKuribo::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initNerve(this, &sPataKuriboNrvMove, 2);
    mKeyPoseKeeper = al::createKeyPoseKeeper(info);
    rp::initItemCoin(this, info, 1);
    al::tryStartAction(this, "Fly");
    EnemyStateBlowDown* blowDownState = new EnemyStateBlowDown(this, NULL, NULL, false);
    mBlowDownState = blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sPataKuriboNrvBlowDown, "state:BlowDown");
    EnemyStatePressDown* hipDropDownState = new EnemyStatePressDown(this, NULL, NULL);
    mHipDropDownState = hipDropDownState;
    al::initNerveState(this, (al::NerveStateBase*)hipDropDownState, &sPataKuriboNrvHipDropDown, "state:HipDropDown");
    al::trySyncStageSwitchAppear(this);
    al::offCollide(this);
}

PataKuribo::PataKuribo(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mKeyPoseKeeper = NULL;
    mBlowDownState = NULL;
    mHipDropDownState = NULL;
    mMoveStep = 0;
}

s32 al::calcKeyMoveTime(al::KeyPoseKeeper* keeper, f32 speed)
{
    al::KeyPose* keyPose = keeper->getCurrentKeyPose();
    sead::Vector3f* nextTrans = &keeper->getNextKeyPose()->mTrans;
    f32 diffX = keyPose->mTrans.x - nextTrans->x;
    f32 diffY = keyPose->mTrans.y - nextTrans->y;
    f32 diffZ = keyPose->mTrans.z - nextTrans->z;
    s32 moveTime = toInt(__builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ) / speed);
    if (moveTime <= 0) moveTime = 1;
    return moveTime;
}

void PataKuriboNrvMove::execute(al::NerveKeeper* a1)
{
    PataKuribo* host = (PataKuribo*)a1->mHost;
    if (al::isFirstStep(host)) host->mMoveStep = al::calcKeyMoveTime(host->mKeyPoseKeeper, 7.0f);
    al::turnToTarget(host, al::getNextKeyTrans(host->mKeyPoseKeeper), 7.0f);
    f32 moveRate = al::calcNerveSmoothRate(host, host->mMoveStep);
    sead::Vector3f* transPtr = al::getTransPtr(host);
    al::calcLerpKeyTrans(transPtr, host->mKeyPoseKeeper, moveRate);
    if (!al::isGreaterEqualStep(host, host->mMoveStep)) return;
    al::setNerve(host, &sPataKuriboNrvTurn);
    host->mKeyPoseKeeper->next();
}

void PataKuriboNrvTurn::execute(al::NerveKeeper* a1)
{
    PataKuribo* host = (PataKuribo*)a1->mHost;
    al::turnToTarget(host, al::getNextKeyTrans(host->mKeyPoseKeeper), 7.0f);
    if (!al::isGreaterStep(host, 0x1C)) return;
    al::setNerve(host, &sPataKuriboNrvMove);
}

void PataKuriboNrvBlowDown::execute(al::NerveKeeper* a1)
{
    PataKuribo* host = (PataKuribo*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mBlowDownState);
    host->kill();
}

void PataKuriboNrvPressDown::execute(al::NerveKeeper* a1)
{
    PataKuribo* host = (PataKuribo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "PressDown");
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    al::startHitReactionDeath(host);
    host->kill();
}

void PataKuriboNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    PataKuribo* host = (PataKuribo*)a1->mHost;
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::updateNerveState(host)) return;
    host->kill();
}
