#include "Enemy/Fugumannen.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/FugumannenFromGenerator.hpp"
#include "Enemy/FugumannenGenerator.hpp"
#include "Enemy/FugumannenTypes.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCountUpCoinThree.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/FugumannenFromGeneratorNrvAppear.hpp"
#include "Library/Nerve/FugumannenGeneratorNrvGenerate.hpp"
#include "Library/Nerve/FugumannenGeneratorNrvSwitchWait.hpp"
#include "Library/Nerve/FugumannenGeneratorNrvWait.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/NrvFugumannen__FugumannenNrvBlowDown.hpp"
#include "Library/Nerve/NrvFugumannen__FugumannenNrvMove.hpp"
#include "Library/Nerve/NrvFugumannen__FugumannenNrvMove2.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Rail/RailRiderIsReachedGoal.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

bool Fugumannen::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!al::isNerve(this, &sFugumannenNrvBlowDown) && !al::isSensorName(self, "Attack")) {
        if (rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState, &sFugumannenNrvBlowDown)) {
            isReceived = true;
        } else {
            isReceived = al::isMsg9(msg);
            if (isReceived) {
                rp::startBlowDownByMsg(msg, other, self, mBlowDownState);
                al::setNerve(this, &sFugumannenNrvBlowDown);
                return true;
            }
        }
    } else {
        isReceived = false;
    }
    return isReceived;
}

void Fugumannen::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sFugumannenNrvBlowDown) || !al::isSensorName(self, "Attack")) return;
    al::sendMsg41(other, self);
    al::sendMsgEnemyAttack(other, self);
}

void Fugumannen::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::tryGetArg0(&mMoveSpeed, info);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToStart(this);
    }
    al::initNerve(this, &sFugumannenNrvMove, 1);
    EnemyStateBlowDown* blowDownState = new EnemyStateBlowDown(this, NULL, "SwimBlowDown", true);
    mBlowDownState = blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sFugumannenNrvBlowDown, "state:BlowDown");
    al::tryStartAction(this, "SwimWait");
    rp::initItemPopCoin(this, info, 3);
    rp::initItemCountUpCoin(this, info, 3);
    al::offCollide(this);
    makeActorAppeared();
}

Fugumannen::Fugumannen(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveSpeed = 10.0f;
    mBlowDownState = NULL;
}

void FugumannenGenerator::stopBySwitch()
{
    if (al::isNerve(this, &sFugumannenGeneratorNrvSwitchWait)) return;
    al::setNerve(this, &sFugumannenGeneratorNrvSwitchWait);
}

void FugumannenGenerator::startBySwitch()
{
    if (!al::isNerve(this, &sFugumannenGeneratorNrvSwitchWait)) return;
    al::setNerve(this, &sFugumannenGeneratorNrvGenerate);
}

void FugumannenFromGenerator::appearFromGenerator()
{
    al::onDrawClipping(this);
    al::setSyncRailToStart(this);
    al::setNerve(this, &sFugumannenFromGeneratorNrvAppear);
    appear();
}

void NrvFugumannen::FugumannenNrvMove2::execute(al::NerveKeeper* a1)
{
    sead::Vector3f moveDir;
    Fugumannen* host = (Fugumannen*)a1->mHost;
    sead::Vector3f* railDir = &al::getRailDir(host);
    f32 x = railDir->x;
    f32 y = railDir->y;
    moveDir.z = railDir->z;
    moveDir.x = x;
    moveDir.y = y;
    if (!al::isLoopRail(host)) moveDir.setMul(moveDir, -1.0f);
    al::turnQuatToDirection(host, moveDir, 4.0f);
    if (al::isGreaterStep(host, 0x2D)) al::setNerve(host, &sFugumannenNrvMove);
}

void NrvFugumannen::FugumannenNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Fugumannen* host = (Fugumannen*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCountUpCoinThreeByBlowDown(host, host->mBlowDownState);
    host->kill();
}

void NrvFugumannen::FugumannenNrvMove::execute(al::NerveKeeper* a1)
{
    sead::Vector3f moveDir;
    Fugumannen* host = (Fugumannen*)a1->mHost;
    al::moveSyncRailTurn(host, host->mMoveSpeed);
    sead::Vector3f* railDir = &al::getRailDir(host);
    f32 x5 = railDir->x;
    f32 y = railDir->y;
    moveDir.z = railDir->z;
    moveDir.x = x5;
    moveDir.y = y;
    if (!al::isLoopRail(host)) moveDir.setMul(moveDir, -1.0f);
    al::turnQuatToDirection(host, moveDir, 4.0f);
    if (al::isRailReachedGoal(host)) al::setNerve(host, &sFugumannenNrvMove2);
}

void FugumannenGeneratorNrvGenerate::execute(al::NerveKeeper* a1)
{
    FugumannenGenerator* host = (FugumannenGenerator*)a1->mHost;
    al::LiveActor* deadActor = host->mFugumannenGroup->getDeadActor();
    if (deadActor) {
        field<f32>(deadActor, 0x60) = host->mMoveSpeed;
        ((FugumannenFromGenerator*)deadActor)->appearFromGenerator();
    }
    al::setNerve(host, &sFugumannenGeneratorNrvWait);
}

void FugumannenGeneratorNrvSwitchWait::execute(al::NerveKeeper* a1)
{
    FugumannenGenerator* host = (FugumannenGenerator*)a1->mHost;
    if (!al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) return;
    al::setNerve(host, &sFugumannenGeneratorNrvGenerate);
}
