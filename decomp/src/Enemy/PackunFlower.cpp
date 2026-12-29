#include "Enemy/PackunFlower.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/PackunInk.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/Utsubo.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PackunFlowerNrvAttack.hpp"
#include "Library/Nerve/PackunFlowerNrvAttackEnd.hpp"
#include "Library/Nerve/PackunFlowerNrvBlowDown.hpp"
#include "Library/Nerve/PackunFlowerNrvFind.hpp"
#include "Library/Nerve/PackunFlowerNrvPressDown.hpp"
#include "Library/Nerve/PackunFlowerNrvSleep.hpp"
#include "Library/Nerve/PackunFlowerNrvTurn.hpp"
#include "Library/Nerve/PackunFlowerNrvWait.hpp"
#include "Library/Nerve/PackunInkNrvAttackSign.hpp"
#include "Library/Nerve/PackunInkNrvStandBy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

bool PackunFlower::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isNerve(this, &sPackunFlowerNrvPressDown) && !al::isNerve(this, &sPackunFlowerNrvBlowDown)) {
        if (rp::tryKillByMsg(msg, this)) {
            rp::appearCoinByMsg(this, msg);
            return true;
        }
        if ((al::isSensorName(self, "Body") || al::isSensorName(self, "Root")) && (rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, &sPackunFlowerNrvPressDown) || rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sPackunFlowerNrvBlowDown))) return true;
    }
    return false;
}

void PackunFlower::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isNerve(this, &sPackunFlowerNrvPressDown) && !al::isNerve(this, &sPackunFlowerNrvBlowDown)) {
        if (al::isSensorPlayer(other) && al::isSensorName(self, "Attack")) {
            al::sendMsg41(other, self);
            al::sendMsgEnemyAttack(other, self);
            return;
        }
        if (al::isSensorEnemy(other)) al::sendMsg41(other, self);
    }
}

void PackunFlower::initAfterPlacement()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f upDir;
    sead::Vector3f vector2;
    sead::Vector3f checkTrans;
    sead::Vector3f arrow;
    sead::Vector3f vector;
    f32 y;
    upDir.x = 0.0f;
    upDir.y = 1.0f;
    upDir.z = 0.0f;
    al::calcUpDirByQuat(&upDir, this);
    vector.setMul(upDir, -200.0f);
    arrow = vector;
    sead::Vector3f* vector3f = &al::getTrans(this);
    vector3.setMul(upDir, 50.0f);
    vector2 = vector3;
    vector4.setAdd(*vector3f, vector2);
    checkTrans = vector4;
    al::attachMtxConnectorToCollision(mMtxConnector, this, checkTrans, arrow);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    f32 x19 = vector3f2->x;
    y = vector3f2->y;
    mStartTrans.z = vector3f2->z;
    mStartTrans.x = x19;
    mStartTrans.y = y;
}

void PackunFlower::init(const al::ActorInitInfo& info)
{
    s32 isLightCalcAlways;
    const char* objectName;
    al::tryGetObjectName(&objectName, info);
    if (!al::isEqualString(objectName, "PackunFlowerDokan")) {
        al::initActorWithArchiveName(this, info, "PackunFlower", NULL);
    } else {
        mIsDokan = true;
        unk80 = 500.0f;
        al::initActorWithArchiveName(this, info, "PackunFlowerDokan", NULL);
    }
    mMtxConnector = new al::MtxConnector();
    al::initNerve(this, &sPackunFlowerNrvSleep, 1);
    al::tryGetArg0(&mIsLeaveTrace, info);
    if (mIsLeaveTrace) {
        PackunTrace* trace = new PackunTrace("PackunFlowerTrace");
        mTrace = trace;
        vcall<void>(trace, 0x4, (s32)&info);
    }
    isLightCalcAlways = 0;
    al::tryGetArg1(&isLightCalcAlways, info);
    if (isLightCalcAlways == 1) {
        al::setLightCalcAlways(this);
    } else {
        al::setLightCalcOnlyOnAppear(this);
    }
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sPackunFlowerNrvBlowDown, "state:Blow");
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::initSwitchDeadOn(&((al::IUseStageSwitch&)*this), info);
    rp::initItemCoin(this, info, 1);
    al::offCollide(this);
    al::trySyncStageSwitchAppear(this);
}

void PackunFlower::kill()
{
    al::tryOnSwitchDeadOn(&((al::IUseStageSwitch&)*this));
    al::LiveActor::kill();
}

void PackunFlower::control()
{
    sead::Quatf prevQuat;
    if (!al::isNerve(this, &sPackunFlowerNrvBlowDown) || !al::isGreaterEqualStep(this, 1)) {
        al::setTrans(this, mStartTrans);
        sead::Quatf* quatf = &al::getQuat(this);
        f32 x13 = quatf->x;
        f32 y = quatf->y;
        f32 z = quatf->z;
        prevQuat.w = quatf->w;
        prevQuat.x = x13;
        prevQuat.y = y;
        prevQuat.z = z;
        al::connectPoseQT(this, mMtxConnector);
        al::setQuat(this, prevQuat);
    }
}

void PackunFlowerNrvTurn::execute(al::NerveKeeper* a1)
{
    ((PackunFlower*)a1->mHost)->exeTurn();
}

PackunFlower::PackunFlower(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMtxConnector = NULL;
    mTrace = NULL;
    mStartTrans.x = 0.0f;
    mStartTrans.y = 0.0f;
    mStartTrans.z = 0.0f;
    mTurnSpeedRate = 1.0f;
    mIsLeaveTrace = true;
    mStateBlowDown = NULL;
    unk80 = 1000.0f;
    mIsDokan = false;
}

void al::setLightCalcAlways(al::LiveActor* actor)
{
    field<s32>(actor->mActorLightCtrl, 0x8) = 0;
}

void al::setLightCalcOnlyOnAppear(al::LiveActor* actor)
{
    field<s32>(actor->mActorLightCtrl, 0x8) = 1;
}

void PackunInk::startByStageSwitch()
{
    if (!al::isNerve(this, &sPackunInkNrvStandBy)) return;
    al::setNerve(this, &sPackunInkNrvAttackSign);
}

void PackunFlowerNrvBlowDown::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    PackunFlower* host = (PackunFlower*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::calcJointPos(&vector, host, "Jaw1");
        al::setTrans(host, vector);
        if (host->mIsLeaveTrace) {
            PackunTrace* trace = host->mTrace;
            trace->appear();
        }
    }
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void PackunFlowerNrvFind::execute(al::NerveKeeper* a1)
{
    PackunFlower* host = (PackunFlower*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Find");
        if (host->mIsDokan) al::hideShadow(host);
    }
    if (!al::isActionEnd(host)) return;
    if (host->mIsDokan) al::showShadow(host);
    al::setNerve(host, &sPackunFlowerNrvWait);
}

void PackunFlowerNrvWait::execute(al::NerveKeeper* a1)
{
    PackunFlower* host = (PackunFlower*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isNear(host, rp::getPlayerTrans(), 1000.0f) || rp::isPlayerStatueOnGround()) return;
    al::setNerve(host, &sPackunFlowerNrvTurn);
}

void PackunFlowerNrvSleep::execute(al::NerveKeeper* a1)
{
    PackunFlower* host = (PackunFlower*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Sleep");
    if (!al::isNear(host, rp::getPlayerTrans(), 1000.0f) || rp::isPlayerStatueOnGround()) return;
    al::setNerve(host, &sPackunFlowerNrvFind);
}

void PackunFlowerNrvAttack::execute(al::NerveKeeper* a1)
{
    PackunFlower* host = (PackunFlower*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Attack");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPackunFlowerNrvAttackEnd);
}

void PackunFlowerNrvPressDown::execute(al::NerveKeeper* a1)
{
    PackunFlower* host = (PackunFlower*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "PressDown");
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    if (host->mIsLeaveTrace) {
        PackunTrace* trace = host->mTrace;
        trace->appear();
    }
    al::startHitReactionDeath(host);
    host->kill();
}

void PackunFlowerNrvAttackEnd::execute(al::NerveKeeper* a1)
{
    PackunFlower* host = (PackunFlower*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterStep(host, 0x14)) return;
    al::setNerve(host, &sPackunFlowerNrvWait);
}
