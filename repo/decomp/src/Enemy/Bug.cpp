#include "Enemy/Bug.hpp"

#include "Boss/BunbunParam.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/Collider.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Library/Nerve/BugNrvAttackHit.hpp"
#include "Library/Nerve/BugNrvBlowDown.hpp"
#include "Library/Nerve/BugNrvFind.hpp"
#include "Library/Nerve/BugNrvHipDropDown.hpp"
#include "Library/Nerve/BugNrvMoveEnd.hpp"
#include "Library/Nerve/BugNrvMoveFar.hpp"
#include "Library/Nerve/BugNrvMoveNear.hpp"
#include "Library/Nerve/BugNrvPressDown.hpp"
#include "Library/Nerve/BugNrvTurn.hpp"
#include "Library/Nerve/BugNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void al::walkAndTurnToTarget(al::LiveActor* actor, const sead::Vector3f& target, f32 accel, f32 gravity, f32 friction, f32 turnDegree)
{
    sead::Vector3f vector;
    sead::Vector3f toTarget;
    vector.setSub(target, al::getTrans(actor));
    toTarget = vector;
    al::walkAndTurnToDirection(actor, al::getFrontPtr(actor), toTarget, accel, gravity, friction, turnDegree);
}

// Whether the collider moves along with the floor below it.
void al::setColliderFollowFloor(al::LiveActor* actor, bool isFollow)
{
    al::Collider* collider = actor->mCollider;
    collider->mFlags = isFollow | collider->mFlags & ~1;
}

bool Bug::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    BugNrvHipDropDown* bugNrvHipDropDown;
    if (!al::isNerve(this, &sBugNrvPressDown) && !al::isNerve(this, &sBugNrvBlowDown) && !al::isNerve(this, &sBugNrvHipDropDown) && !al::isNerve(this, &sBugNrvAttackHit)) {
        if (rp::tryKillByMsg(msg, this)) {
            rp::appearCoinByMsg(this, msg);
            return true;
        }
        if (!al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 3.0f)) {
            if (!al::isSensorName(self, "Body")) return false;
            if (rp::isMsgPlayerHipDropAll(msg)) {
                bugNrvHipDropDown = &sBugNrvHipDropDown;
            } else {
                bugNrvHipDropDown = (BugNrvHipDropDown*)&sBugNrvPressDown;
            }
            if (!rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, bugNrvHipDropDown) && !rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sBugNrvBlowDown)) return false;
        }
        return true;
    }
    return false;
}

void Bug::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isNerve(this, &sBugNrvPressDown) && !al::isNerve(this, &sBugNrvBlowDown) && !al::isNerve(this, &sBugNrvHipDropDown) && !al::isNerve(this, &sBugNrvAttackHit)) {
        if (!al::isSensorPlayer(other) || !al::isSensorName(self, "Attack")) {
            if (al::isSensorEnemy(other)) al::sendMsgPushAndKillVelocityToTarget(this, self, other);
        } else {
            al::sendMsg41(other, self);
            if (al::sendMsgEnemyAttack(other, self)) al::setNerve(this, &sBugNrvAttackHit);
        }
    }
}

void Bug::init(const al::ActorInitInfo& info)
{
    s32 shadowLength;
    sead::Vector3f shadowSize;
    f32 y;
    al::initActor(this, info);
    al::initNerve(this, &sBugNrvWait, 2);
    al::moveTransLocalAxis(this, 1, 80.0f);
    sead::Vector3f* vector3f = &al::getTrans(this);
    mInitPosition.x = vector3f->x;
    mInitPosition.y = vector3f->y;
    mInitPosition.z = vector3f->z;
    void* param = operator new(0xC);
    if (param) {
        void* p2 = param;
        field<s32>(p2, 0x0) = (s32)al::getActorParam(this, "Wait");
        field<s32>(p2, 0x4) = (s32)al::getActorParam(this, "MoveFar");
        param = p2;
        field<s32>(p2, 0x8) = (s32)al::getActorParam(this, "MoveNear");
    }
    mParam = (BugParam*)param;
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sBugNrvBlowDown, "state::BlowDown");
    EnemyStatePressDown* statePressDown = new EnemyStatePressDown(this, NULL, NULL);
    mStatePressDown = statePressDown;
    al::initNerveState(this, (al::NerveStateBase*)statePressDown, &sBugNrvHipDropDown, "state:HipDropDown");
    rp::initItemCoin(this, info, 1);
    al::setColliderFollowFloor(this, false);
    shadowLength = -1;
    if (al::tryGetArg0(&shadowLength, info)) {
        sead::Vector3f* currentShadowSize = al::getShadowSize(this, 0);
        f32 x37 = currentShadowSize->x;
        y = currentShadowSize->y;
        shadowSize.z = currentShadowSize->z;
        shadowSize.x = x37;
        shadowSize.y = y;
        shadowSize.y = (f32)shadowLength;
        al::setShadowSize(this, shadowSize, 0);
    }
    makeActorAppeared();
}

Bug::Bug(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mWaitPosition.x = 0.0f;
    mWaitPosition.y = 0.0f;
    mWaitPosition.z = 0.0f;
    mMoveTime = 0x12C;
    mInitPosition.x = 0.0f;
    mInitPosition.y = 0.0f;
    mInitPosition.z = 0.0f;
    mParam = NULL;
    mStateBlowDown = NULL;
    mStatePressDown = NULL;
}

void BugNrvFind::execute(al::NerveKeeper* a1)
{
    sead::Vector3f nextTrans;
    Bug* host = (Bug*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "Find");
    }
    sead::Vector3f* vector3f = &al::getTrans(host);
    f32 x13 = vector3f->x;
    f32 y = vector3f->y;
    nextTrans.z = vector3f->z;
    nextTrans.x = x13;
    nextTrans.y = y;
    f32 y2 = host->mInitPosition.y;
    nextTrans.y = y2 + (y - y2) * 0.9f;
    al::setTrans(host, nextTrans);
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    al::turnVecToTarget(host, al::getFrontPtr(host), *playerTrans, 8.0f);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sBugNrvMoveFar);
}

void BugNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f nextTrans;
    f32 y;
    Bug* host = (Bug*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* vector3f = &al::getTrans(host);
        host->mWaitPosition.x = vector3f->x;
        host->mWaitPosition.y = vector3f->y;
        host->mWaitPosition.z = vector3f->z;
        host->mMoveTime = 0x12C;
        al::tryStartAction(host, "Wait");
    }
    al::ActorParamMove* waitMove = host->mParam->mWaitMove;
    al::walkAndTurnToTarget(host, host->mWaitPosition, waitMove->mMoveAccel, waitMove->mGravity, waitMove->mMoveFriction, waitMove->mTurnSpeedDegree);
    sead::Vector3f* vector3f2 = &al::getTrans(host);
    f32 x13 = vector3f2->x;
    y = vector3f2->y;
    nextTrans.z = vector3f2->z;
    nextTrans.x = x13;
    nextTrans.y = y;
    f32 y2 = host->mInitPosition.y;
    nextTrans.y = y2 + (y - y2) * 0.9f;
    al::setTrans(host, nextTrans);
    if (!al::isNear(host, rp::getPlayerPos(), 800.0f) || rp::isPlayerStatueOnGround()) return;
    al::setNerve(host, &sBugNrvTurn);
}

void BugNrvTurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f nextTrans;
    Bug* host = (Bug*)a1->mHost;
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    al::turnVecToTarget(host, al::getFrontPtr(host), *playerTrans, 8.0f);
    al::scaleVelocity(host, 0.1f);
    sead::Vector3f* vector3f2 = &al::getTrans(host);
    f32 x13 = vector3f2->x;
    f32 y = vector3f2->y;
    nextTrans.z = vector3f2->z;
    nextTrans.x = x13;
    nextTrans.y = y;
    f32 y2 = host->mInitPosition.y;
    nextTrans.y = y2 + (y - y2) * 0.9f;
    al::setTrans(host, nextTrans);
    sead::Vector3f* vector3f3 = &al::getFront(host);
    if (al::isInSightFan(host, rp::getPlayerPos(), *vector3f3, 1000.0f, 5.0f, 45.0f)) {
        al::setNerve(host, &sBugNrvFind);
        return;
    }
    if (al::isNear(host, rp::getPlayerPos(), 1000.0f) && !rp::isPlayerStatueOnGround()) return;
    al::setNerve(host, &sBugNrvWait);
}

void BugNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Bug* host = (Bug*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void BugNrvMoveFar::execute(al::NerveKeeper* a1)
{
    sead::Vector3f nextTrans;
    Bug* host = (Bug*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Walk");
    rp::walkAndTurnToPlayer(host, host->mParam->mFarMove);
    sead::Vector3f* vector3f = &al::getTrans(host);
    f32 x13 = vector3f->x;
    f32 y = vector3f->y;
    nextTrans.z = vector3f->z;
    nextTrans.x = x13;
    nextTrans.y = y;
    f32 y2 = host->mInitPosition.y;
    nextTrans.y = y2 + (y - y2) * 0.9f;
    al::setTrans(host, nextTrans);
    host->mMoveTime--;
    if (!al::isNear(host, rp::getPlayerPos(), 1200.0f) || host->mMoveTime <= 0 || rp::isPlayerStatueOnGround()) {
        al::setNerve(host, &sBugNrvMoveEnd);
        return;
    }
    if (!al::isNear(host, rp::getPlayerPos(), 350.0f)) return;
    al::setNerve(host, &sBugNrvMoveNear);
}

void BugNrvAttackHit::execute(al::NerveKeeper* a1)
{
    sead::Vector3f nextTrans;
    Bug* host = (Bug*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "AttackHit");
    }
    sead::Vector3f* vector3f = &al::getTrans(host);
    f32 x13 = vector3f->x;
    f32 y = vector3f->y;
    nextTrans.z = vector3f->z;
    nextTrans.x = x13;
    nextTrans.y = y;
    f32 y2 = host->mInitPosition.y;
    nextTrans.y = y2 + (y - y2) * 0.9f;
    al::setTrans(host, nextTrans);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sBugNrvWait);
}

void BugNrvPressDown::execute(al::NerveKeeper* a1)
{
    Bug* host = (Bug*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "PressDown");
    }
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    al::startHitReactionDeath(host);
    host->kill();
}

void BugNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    Bug* host = (Bug*)a1->mHost;
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::updateNerveState(host)) return;
    host->kill();
}
