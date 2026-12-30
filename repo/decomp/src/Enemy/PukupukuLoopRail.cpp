#include "Enemy/PukupukuLoopRail.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/PukupukuLoopRailNrvBlowDown.hpp"
#include "Library/Nerve/PukupukuLoopRailNrvFlyEnd.hpp"
#include "Library/Nerve/PukupukuLoopRailNrvFlySign.hpp"
#include "Library/Nerve/PukupukuLoopRailNrvFlyWait.hpp"
#include "Library/Nerve/PukupukuLoopRailNrvHipDropDown.hpp"
#include "Library/Nerve/PukupukuLoopRailNrvPressDown.hpp"
#include "Library/Nerve/PukupukuLoopRailNrvSwimWait.hpp"
#include "Library/Nerve/PukupukuLoopRailNrvSwitchWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Rail/RailPointArg.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

bool PukupukuLoopRail::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool result;
    PukupukuLoopRailNrvHipDropDown* pressNerve;
    if (!al::isNerve(this, &sPukupukuLoopRailNrvBlowDown) && !al::isNerve(this, &sPukupukuLoopRailNrvHipDropDown) && !al::isNerve(this, &sPukupukuLoopRailNrvPressDown)) {
        result = al::isSensorName(self, "Body");
        if (result) {
            if (rp::isMsgPlayerHipDropAll(msg)) {
                pressNerve = &sPukupukuLoopRailNrvHipDropDown;
            } else {
                pressNerve = (PukupukuLoopRailNrvHipDropDown*)&sPukupukuLoopRailNrvPressDown;
            }
            if (!rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, pressNerve)) {
                result = rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState, &sPukupukuLoopRailNrvBlowDown);
                if (!result) return result;
            }
            return true;
        }
    } else {
        result = false;
    }
    return result;
}

void PukupukuLoopRail::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sPukupukuLoopRailNrvBlowDown) || al::isNerve(this, &sPukupukuLoopRailNrvHipDropDown) || al::isNerve(this, &sPukupukuLoopRailNrvPressDown) || !al::isSensorName(self, "Attack")) return;
    al::sendMsg41(other, self);
    al::sendMsgEnemyAttack(other, self);
}

void PukupukuLoopRail::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::tryGetArg0(&mMoveSpeed, info);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
        al::initRailClippingInfo(&mClippingTrans, this, 100.0f, 100.0f);
    }
    if (!al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) {
        al::initNerve(this, &sPukupukuLoopRailNrvFlyWait, 2);
    } else {
        al::initNerve(this, &sPukupukuLoopRailNrvSwitchWait, 2);
    }
    al::tryStartAction(this, "FlyWait");
    EnemyStateBlowDown* blowDownState = new EnemyStateBlowDown(this, NULL, NULL, false);
    mBlowDownState = blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sPukupukuLoopRailNrvBlowDown, "state:BlowDown");
    EnemyStatePressDown* hipDropDownState = new EnemyStatePressDown(this, NULL, NULL);
    mHipDropDownState = hipDropDownState;
    al::initNerveState(this, (al::NerveStateBase*)hipDropDownState, &sPukupukuLoopRailNrvHipDropDown, "state:HipDropDown");
    rp::initItemCoin(this, info, 1);
    al::offCollide(this);
    makeActorAppeared();
}

void PukupukuLoopRail::control()
{
    sead::Vector3f frontDir;
    if (!al::isNerve(this, &sPukupukuLoopRailNrvBlowDown) && !al::isNerve(this, &sPukupukuLoopRailNrvHipDropDown) && !al::isNerve(this, &sPukupukuLoopRailNrvPressDown)) {
        al::moveSyncRailLoop(this, mMoveSpeed);
        sead::Vector3f* railDir = &al::getRailDir(this);
        f32 x17 = railDir->x;
        f32 y = railDir->y;
        frontDir.z = railDir->z;
        frontDir.x = x17;
        frontDir.y = y;
        al::turnQuatToDirection(this, frontDir, 180.0f);
    }
}

PukupukuLoopRail::PukupukuLoopRail(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveSpeed = 10.0f;
    mBlowDownState = NULL;
    mHipDropDownState = NULL;
    mClippingTrans = *&sead::Vector3f::zero;
}

bool al::moveSyncRailLoop(al::LiveActor* actor, f32 speed)
{
    s32 isLooped;
    al::RailRider* railRider = actor->mRailKeeper->mRailRider;
    f32 coord = railRider->mCoord;
    railRider->mSpeed = speed;
    railRider->move();
    actor->mRailKeeper->mRailRider->isReachedEdge();
    if (!actor->mRailKeeper->mRailRider->isReachedEdge()) {
        isLooped = 0;
    } else {
        al::RailKeeper* railKeeper = actor->mRailKeeper;
        al::Rail* rail = railKeeper->mRail;
        if (!railKeeper->mRailRider->mIsGoingToEnd) {
            f32 totalLength3 = rail->getTotalLength();
            actor->mRailKeeper->mRailRider->setCoord(totalLength3 - (speed - coord));
        } else {
            f32 totalLength6 = rail->getTotalLength();
            actor->mRailKeeper->mRailRider->setCoord(coord + speed - totalLength6);
        }
        isLooped = 1;
    }
    al::setTrans(actor, actor->mRailKeeper->mRailRider->mPosition);
    if (isLooped != 0) al::resetPosition(actor);
    return isLooped;
}

void PukupukuLoopRailNrvFlyEnd::execute(al::NerveKeeper* a1)
{
    PukupukuLoopRail* host = (PukupukuLoopRail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "FlyEnd");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPukupukuLoopRailNrvSwimWait);
}

void PukupukuLoopRailNrvFlySign::execute(al::NerveKeeper* a1)
{
    PukupukuLoopRail* host = (PukupukuLoopRail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "FlySign");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPukupukuLoopRailNrvFlyWait);
}

void PukupukuLoopRailNrvFlyWait::execute(al::NerveKeeper* a1)
{
    PukupukuLoopRail* host = (PukupukuLoopRail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "FlyWait");
    if (al::getRailPointArg1(host, al::getRailPointNo(host)) != 1) return;
    al::setNerve(host, &sPukupukuLoopRailNrvFlyEnd);
}

void PukupukuLoopRailNrvBlowDown::execute(al::NerveKeeper* a1)
{
    PukupukuLoopRail* host = (PukupukuLoopRail*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mBlowDownState);
    host->kill();
}

void PukupukuLoopRailNrvSwimWait::execute(al::NerveKeeper* a1)
{
    PukupukuLoopRail* host = (PukupukuLoopRail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "SwimWait");
    if (al::getRailPointArg1(host, al::getRailPointNo(host)) != 0) return;
    al::setNerve(host, &sPukupukuLoopRailNrvFlySign);
}

void PukupukuLoopRailNrvPressDown::execute(al::NerveKeeper* a1)
{
    PukupukuLoopRail* host = (PukupukuLoopRail*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "PressDown");
    }
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    al::startHitReactionDeath(host);
    host->kill();
}

void PukupukuLoopRailNrvSwitchWait::execute(al::NerveKeeper* a1)
{
    PukupukuLoopRail* host = (PukupukuLoopRail*)a1->mHost;
    if (!al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) return;
    al::setNerve(host, &sPukupukuLoopRailNrvFlyWait);
}

void PukupukuLoopRailNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    PukupukuLoopRail* host = (PukupukuLoopRail*)a1->mHost;
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::updateNerveState(host)) return;
    host->kill();
}
