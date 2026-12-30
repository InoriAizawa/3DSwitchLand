#include "Enemy/Choropu.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/RailPointList.hpp"
#include "Enemy/RailPointQueue.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/AddVelocityAgainstGravity.hpp"
#include "Library/Nerve/ChoropuNrvAppear.hpp"
#include "Library/Nerve/ChoropuNrvAttackHit.hpp"
#include "Library/Nerve/ChoropuNrvBlowDown.hpp"
#include "Library/Nerve/ChoropuNrvFall.hpp"
#include "Library/Nerve/ChoropuNrvLand.hpp"
#include "Library/Nerve/ChoropuNrvPressDown.hpp"
#include "Library/Nerve/ChoropuNrvTurn.hpp"
#include "Library/Nerve/ChoropuNrvWalk.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/NoteObj.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

bool Choropu::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!mFlags.mIsDead && !al::isNerve(this, &sChoropuNrvPressDown) && !al::isNerve(this, &sChoropuNrvBlowDown)) {
        isReceived = al::isSensorName(self, "Body");
        if (isReceived) {
            if (!rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, &sChoropuNrvPressDown)) {
                isReceived = rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sChoropuNrvBlowDown);
                if (!isReceived) return isReceived;
            }
            return true;
        }
    } else {
        isReceived = false;
    }
    return isReceived;
}

void Choropu::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sChoropuNrvPressDown) && !al::isNerve(this, &sChoropuNrvBlowDown) && al::isSensorName(self, "Attack") && al::isSensorPlayer(other)) {
        al::sendMsg41(other, self);
        if (al::sendMsgEnemyAttack(other, self) && !al::isNerve(this, &sChoropuNrvAttackHit)) al::setNerve(this, &sChoropuNrvAttackHit);
    }
}

void Choropu::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    if (!al::isExistRail(info)) {
        makeActorDead();
        return;
    }
    mRailPoints = new RailPointList(this, 0);
    al::initRailClippingInfo(&mClippingTrans, this, 100.0f, 100.0f);
    al::initNerve(this, &sChoropuNrvWalk, 1);
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sChoropuNrvBlowDown, "state:BlowDown");
    al::setSyncRailToNearestPos(this);
    rp::initItemCoin(this, info, 1);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

void Choropu::appear()
{
    al::LiveActor::appear();
    if (al::isNerve(this, &sChoropuNrvAppear)) return;
    al::setNerve(this, &sChoropuNrvAppear);
}

void ChoropuNrvTurn::execute(al::NerveKeeper* a1)
{
    ((Choropu*)a1->mHost)->exeTurn();
}

void ChoropuNrvWalk::execute(al::NerveKeeper* a1)
{
    sead::Vector3f velocity;
    sead::Vector3f moveDir;
    sead::Vector3f toPointWork;
    sead::Vector3f velocityWork;
    f32 speedRate;
    Choropu* host = (Choropu*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Walk");
    if (al::isExistRail(host)) {
        bool isNearRailPoint = host->mRailPoints->isNearPoint(host, 10.0f);
        RailPointList* railPoints = host->mRailPoints;
        if (!isNearRailPoint) {
            sead::Vector3f* railPoint = railPoints->getCurrentPoint();
            toPointWork.setSub(*railPoint, al::getTrans(host));
            moveDir = toPointWork;
            al::verticalizeVec(&moveDir, al::getGravity(host), moveDir);
            f32 toPointX = moveDir.x;
            f32 toPointY = moveDir.y;
            f32 toPointZ = moveDir.z;
            f32 pointDistance = __builtin_sqrtf(toPointX * toPointX + toPointY * toPointY + toPointZ * toPointZ);
            if (al::normalizeOrZero(&moveDir)) return;
            if (!host->mRailPoints->isEdgePoint() || pointDistance >= 50.0f) {
                speedRate = al::calcNerveRate(host, 0x14);
            } else {
                f32 dirX = moveDir.x;
                f32 dirY = moveDir.y;
                f32 dirZ = moveDir.z;
                speedRate = __builtin_sqrtf(dirX * dirX + dirY * dirY + dirZ * dirZ) * 0.02f;
            }
            f32 speed = speedRate * 8.0f;
            if (speed < 3.0f) {
                speed = 3.0f;
            } else if (speed > pointDistance) {
                speed = pointDistance;
            }
            sead::Vector3f* front = &al::getFront(host);
            f32 frontDot = moveDir.x * front->x + moveDir.y * front->y + moveDir.z * front->z;
            if (frontDot > cosF(0.2617994f)) {
                velocityWork.setMul(moveDir, speed);
                velocity = velocityWork;
                al::setVelocity(host, velocity);
            }
            rp::turnToTargetDegree(host, *host->mRailPoints->getCurrentPoint(), 10.0f);
        } else {
            railPoints->next();
        }
        if (!al::isOnGround(host, 0)) {
            al::addVelocityToGravity(host, 2.8f);
            al::scaleVelocity(host, 0.98f);
            return;
        }
        al::addVelocityToGravity(host, 0.5f);
        al::scaleVelocity(host, 0.86f);
    }
}

Choropu::Choropu(const sead::SafeString& name)
    : al::LiveActor(name.cstr())
{
    f32 zeroX = sead::Vector3f::zero.x;
    f32 zeroY = sead::Vector3f::zero.y;
    f32 zeroZ = sead::Vector3f::zero.z;
    mStateBlowDown = NULL;
    mRailPoints = NULL;
    mClippingTrans.x = zeroX;
    mClippingTrans.y = zeroY;
    mClippingTrans.z = zeroZ;
}

bool RailPointList::isNearPoint(al::LiveActor* actor, f32 distance)
{
    sead::Vector3f toPointH;
    sead::Vector3f toPoint;
    sead::Vector3f toPointWork;
    sead::Vector3f* point;
    if (mIsReturn) {
        point = &mReturnPos;
    } else {
        RailPointQueue* queue = mQueue;
        s32 pointIndex = mPointIndex;
        if ((u32)queue->mNum <= (u32)pointIndex) {
            point = NULL;
        } else {
            s32 capacity = queue->mCapacity;
            sead::Vector3f* points = queue->mPoints;
            s32 queueIndex = pointIndex + queue->mFirst;
            if (capacity <= queueIndex) queueIndex -= capacity;
            point = &points[queueIndex];
        }
    }
    toPointWork.setSub(*point, al::getTrans(actor));
    toPoint = toPointWork;
    al::verticalizeVec(&toPointH, al::getGravity(actor), toPoint);
    f32 toPointX = toPointH.x;
    f32 y = toPointH.y;
    f32 toPointZ = toPointH.z;
    return __builtin_sqrtf(toPointX * toPointX + y * y + toPointZ * toPointZ) < distance ? 1 : 0;
}

bool RailPointList::isEdgePoint()
{
    if (!al::isClosedRail(mHost)) {
        if (mPointIndex != 0) {
            s32 pointNum = al::getRailPointNum(mHost);
            if (pointNum - 1 != mPointIndex) return false;
        }
        return true;
    }
    return false;
}

void ChoropuNrvFall::execute(al::NerveKeeper* a1)
{
    Choropu* host = (Choropu*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Fall");
    if (!al::isOnGround(host, 0)) {
        al::addVelocityToGravity(host, 2.8f);
        al::scaleVelocity(host, 0.98f);
    } else {
        al::addVelocityToGravity(host, 0.5f);
        al::scaleVelocity(host, 0.86f);
    }
    if (!al::isOnGround(host, 0)) return;
    al::tryStartAction(host, "Land");
    al::setNerve(host, &sChoropuNrvLand);
}

void ChoropuNrvLand::execute(al::NerveKeeper* a1)
{
    Choropu* host = (Choropu*)a1->mHost;
    if (!al::isOnGround(host, 0)) {
        al::addVelocityToGravity(host, 2.8f);
        al::scaleVelocity(host, 0.98f);
    } else {
        al::addVelocityToGravity(host, 0.5f);
        al::scaleVelocity(host, 0.86f);
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sChoropuNrvTurn);
}

void ChoropuNrvAppear::execute(al::NerveKeeper* a1)
{
    Choropu* host = (Choropu*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Appear");
        al::setVelocityZero(host);
        al::addVelocityAgainstGravity(host, 30.0f);
    }
    if (!al::isOnGround(host, 0)) {
        al::addVelocityToGravity(host, 2.8f);
        al::scaleVelocity(host, 0.98f);
    } else {
        al::addVelocityToGravity(host, 0.5f);
        al::scaleVelocity(host, 0.86f);
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sChoropuNrvFall);
}

void ChoropuNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Choropu* host = (Choropu*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    if (!al::isMsgPlayerInvincibleAttack(host->mStateBlowDown->mMsg)) {
        rp::appearPopCoinAbove(host);
    } else {
        rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    }
    host->kill();
}

void ChoropuNrvAttackHit::execute(al::NerveKeeper* a1)
{
    Choropu* host = (Choropu*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "AttackHit");
    }
    if (!al::isOnGround(host, 0)) {
        al::addVelocityToGravity(host, 2.8f);
        al::scaleVelocity(host, 0.98f);
    } else {
        al::addVelocityToGravity(host, 0.5f);
        al::scaleVelocity(host, 0.86f);
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sChoropuNrvWalk);
}

void ChoropuNrvPressDown::execute(al::NerveKeeper* a1)
{
    Choropu* host = (Choropu*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "PressDown");
    }
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    al::startHitReactionDeath(host);
    host->kill();
}
