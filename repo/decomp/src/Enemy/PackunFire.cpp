#include "Enemy/PackunFire.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyCounter.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/FireBallTypes.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/HitSensor/SensorPlayerOnly.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/PackunFireNrvAttack.hpp"
#include "Library/Nerve/PackunFireNrvAttackSign.hpp"
#include "Library/Nerve/PackunFireNrvBlowDown.hpp"
#include "Library/Nerve/PackunFireNrvPressDown.hpp"
#include "Library/Nerve/PackunFireNrvTurn.hpp"
#include "Library/Nerve/PackunFireNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

bool PackunFire::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (al::isNerve(this, &sPackunFireNrvPressDown) || al::isNerve(this, &sPackunFireNrvBlowDown) || (!al::isSensorName(self, "Body") && !al::isSensorName(self, "Root")) || (!rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, &sPackunFireNrvPressDown) && !rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState, &sPackunFireNrvBlowDown))) return false;
    return true;
}

void PackunFire::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isNerve(this, &sPackunFireNrvPressDown) && !al::isNerve(this, &sPackunFireNrvBlowDown)) {
        if (al::isSensorPlayerOnly(other) && al::isSensorName(self, "Attack")) {
            al::sendMsg41(other, self);
            rp::sendMsgEnemyAttackUnlessTrampled(other, self);
            return;
        }
        if (al::isSensorEnemy(other)) al::sendMsg41(other, self);
    }
}

void PackunFire::initAfterPlacement()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f up;
    sead::Vector3f startOffset;
    sead::Vector3f arrowStart;
    sead::Vector3f arrow;
    sead::Vector3f vector;
    f32 y;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    al::calcUpDirByQuat(&up, this);
    vector.setMul(up, -200.0f);
    arrow = vector;
    sead::Vector3f* trans = &al::getTrans(this);
    vector2.setMul(up, 50.0f);
    startOffset = vector2;
    vector3.setAdd(*trans, startOffset);
    arrowStart = vector3;
    al::attachMtxConnectorToCollision(mMtxConnector, this, arrowStart, arrow);
    sead::Vector3f* initTrans = &al::getTrans(this);
    f32 x19 = initTrans->x;
    y = initTrans->y;
    mInitTrans.z = initTrans->z;
    mInitTrans.x = x19;
    mInitTrans.y = y;
}

void PackunFire::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "PackunFire", NULL);
    al::initNerve(this, &sPackunFireNrvWait, 1);
    FireBall* fireBall_ = new FireBall("\211\212\202\314\222\145" /* 炎の弾 */);
    mFireBall = fireBall_;
    vcall<void>(fireBall_, 0x4, (s32)&info);
    al::tryGetArg0(&mIsUseTrace, info);
    if (mIsUseTrace) {
        PackunTrace* traceModel = new PackunTrace("PackunFlowerTrace");
        mTraceModel = traceModel;
        vcall<void>(traceModel, 0x4, (s32)&info);
    }
    mMtxConnector = new al::MtxConnector();
    EnemyStateBlowDown* blowDownState = new EnemyStateBlowDown(this, NULL, NULL, false);
    mBlowDownState = blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sPackunFireNrvBlowDown, "state:BlowDown");
    rp::initItemCoin(this, info, 1);
    rp::initItemFireFlower(this, info);
    al::offCollide(this);
    makeActorAppeared();
}

void PackunFire::control()
{
    if (al::isNerve(this, &sPackunFireNrvBlowDown)) return;
    al::setTrans(this, mInitTrans);
    al::connectPoseQT(this, mMtxConnector);
}

void PackunFireNrvBlowDown::execute(al::NerveKeeper* a1)
{
    ((PackunFire*)a1->mHost)->exeBlowDown();
}

void PackunFire::setEnemyCounter(EnemyCounter* counter)
{
    mEnemyCounter = counter;
}

PackunFire::PackunFire(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mFireBall = NULL;
    mMtxConnector = NULL;
    mTraceModel = NULL;
    mInitTrans.x = 0.0f;
    mInitTrans.y = 0.0f;
    mInitTrans.z = 0.0f;
    mIsUseTrace = true;
    mBlowDownState = NULL;
    mEnemyCounter = NULL;
}

sead::Vector3f* al::calcJointOffsetPos(sead::Vector3f* pos, const sead::Vector3f& offset, al::LiveActor* actor, const char* jointName)
{
    transformVector(pos, actor->mModelKeeper->getJointMtxPtr(jointName), (sead::Vector3f*)&offset);
    return pos;
}

void PackunFireNrvWait::execute(al::NerveKeeper* a1)
{
    PackunFire* host = (PackunFire*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (rp::isPlayerStatueOnGround()) return;
    al::setNerve(host, &sPackunFireNrvTurn);
}

void PackunFireNrvAttack::execute(al::NerveKeeper* a1)
{
    sead::Vector3f headPos;
    sead::Vector3f front;
    PackunFire* host = (PackunFire*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Attack");
        al::calcJointOffsetPos(&headPos, sPackunFireHeadOffset, host, "Head");
        al::calcFrontDirByQuat(&front, host);
        host->mFireBall->shoot(headPos, front, 15.0f);
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPackunFireNrvWait);
}

void PackunFireNrvTurn::execute(al::NerveKeeper* a1)
{
    PackunFire* host = (PackunFire*)a1->mHost;
    if (rp::isPlayerStatueOnGround()) {
        al::setNerve(host, &sPackunFireNrvWait);
        return;
    }
    al::turnToTarget(host, rp::getPlayerPos(), 6.0f);
    if (!al::isGreaterStep(host, 0x2D)) return;
    al::setNerve(host, &sPackunFireNrvAttackSign);
}

void PackunFireNrvPressDown::execute(al::NerveKeeper* a1)
{
    PackunFire* host = (PackunFire*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "PressDown");
    EnemyCounter* enemyCounter = host->mEnemyCounter;
    if (!enemyCounter || !enemyCounter->mIsItemMemberNext) rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    if (host->mIsUseTrace) {
        PackunTrace* traceModel = host->mTraceModel;
        traceModel->appear();
    }
    al::startHitReactionDeath(host);
    EnemyCounter* enemyCounter2 = host->mEnemyCounter;
    if (enemyCounter2 && enemyCounter2->mIsItemMemberNext) {
        sead::Quatf* quat = &al::getQuat(host);
        rp::appearItemFireFlower(host, al::getTrans(host), *quat);
        al::startHitReaction(host, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    }
    host->kill();
}

void PackunFireNrvAttackSign::execute(al::NerveKeeper* a1)
{
    PackunFire* host = (PackunFire*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackSign");
    f32 turnDegree = (1.0f - al::calcNerveRate(host, 0x2D)) * 6.0f;
    al::turnToTarget(host, rp::getPlayerPos(), turnDegree);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPackunFireNrvAttack);
}
