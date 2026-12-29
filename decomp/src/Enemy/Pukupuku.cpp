#include "Enemy/Pukupuku.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/PukupukuGenerator.hpp"
#include "Enemy/PukupukuGeneratorParts.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PukupukuGeneratorNrvGenerate.hpp"
#include "Library/Nerve/PukupukuGeneratorNrvStandBy.hpp"
#include "Library/Nerve/PukupukuNrvBlowDown.hpp"
#include "Library/Nerve/PukupukuNrvMove.hpp"
#include "Library/Nerve/PukupukuNrvPressDown.hpp"
#include "Library/Nerve/PukupukuNrvStandBy.hpp"
#include "Library/Nerve/PukupukuNrvSwimReaction.hpp"
#include "Library/Nerve/PukupukuNrvTurn.hpp"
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
#include "Types.hpp"

void PukupukuGenerator::stopBySwitch()
{
    if (al::isNerve(this, &sPukupukuGeneratorNrvStandBy)) return;
    al::setNerve(this, &sPukupukuGeneratorNrvStandBy);
}

void PukupukuGenerator::startBySwitch()
{
    if (!al::isNerve(this, &sPukupukuGeneratorNrvStandBy)) return;
    al::setNerve(this, &sPukupukuGeneratorNrvGenerate);
}

bool Pukupuku::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v4;
    PukupukuNrvPressDown* pukupukuNrvPressDown;
    if (!al::isNerve(this, &sPukupukuNrvBlowDown) && !al::isNerve(this, &sPukupukuNrvPressDown) && !al::isNerve(this, &sPukupukuNrvSwimReaction)) {
        v4 = al::isSensorName(self, "Body");
        if (v4) {
            if (rp::isMsgPlayerHipDropAll(msg)) {
                pukupukuNrvPressDown = &sPukupukuNrvPressDown;
            } else {
                pukupukuNrvPressDown = (PukupukuNrvPressDown*)&sPukupukuNrvSwimReaction;
            }
            if (!rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, pukupukuNrvPressDown)) {
                v4 = rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sPukupukuNrvBlowDown);
                if (!v4) return v4;
            }
            return true;
        }
    } else {
        v4 = false;
    }
    return v4;
}

void Pukupuku::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sPukupukuNrvBlowDown) || al::isNerve(this, &sPukupukuNrvPressDown) || al::isNerve(this, &sPukupukuNrvSwimReaction) || !al::isSensorName(self, "Attack")) return;
    al::sendMsg41(other, self);
    al::sendMsgEnemyAttack(other, self);
}

void Pukupuku::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::tryGetArg0(&mMoveSpeed, info);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToStart(this);
    }
    if (!al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) {
        al::initNerve(this, &sPukupukuNrvMove, 2);
    } else {
        al::initNerve(this, &sPukupukuNrvStandBy, 2);
    }
    al::tryStartAction(this, "SwimWait");
    EnemyStateBlowDown* p = new EnemyStateBlowDown(this, NULL, "SwimBlowDown", true);
    mStateBlowDown = p;
    al::initNerveState(this, (al::NerveStateBase*)p, &sPukupukuNrvBlowDown, "state:BlowDown");
    rp::initItemCoin(this, info, 1);
    al::offCollide(this);
    makeActorAppeared();
}

Pukupuku::Pukupuku(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveSpeed = 10.0f;
    mStateBlowDown = NULL;
}

void PukupukuNrvTurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    Pukupuku* host = (Pukupuku*)a1->mHost;
    sead::Vector3f* vector3f = &al::getRailDir(host);
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    vector.z = vector3f->z;
    vector.x = x;
    vector.y = y;
    if (!al::isLoopRail(host)) vector.setMul(vector, -1.0f);
    al::turnQuatToDirection(host, vector, 7.0f);
    if (al::isGreaterStep(host, 0x17)) al::setNerve(host, &sPukupukuNrvMove);
}

void PukupukuNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Pukupuku* host = (Pukupuku*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void PukupukuNrvMove::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    Pukupuku* host = (Pukupuku*)a1->mHost;
    al::moveSyncRailTurn(host, host->mMoveSpeed);
    sead::Vector3f* vector3f = &al::getRailDir(host);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    vector.z = vector3f->z;
    vector.x = x5;
    vector.y = y;
    if (!al::isLoopRail(host)) vector.setMul(vector, -1.0f);
    al::turnQuatToDirection(host, vector, 7.0f);
    if (al::isRailReachedGoal(host)) al::setNerve(host, &sPukupukuNrvTurn);
}

void PukupukuNrvStandBy::execute(al::NerveKeeper* a1)
{
    Pukupuku* host = (Pukupuku*)a1->mHost;
    if (!al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) return;
    al::setNerve(host, &sPukupukuNrvMove);
}

void PukupukuNrvPressDown::execute(al::NerveKeeper* a1)
{
    Pukupuku* host = (Pukupuku*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::onCollide(host);
        al::tryStartAction(host, "PressDown");
    }
    if (!al::isActionEnd(host)) return;
    al::startHitReactionDeath(host);
    rp::appearCountUpCoin(host, al::getTrans(host));
    host->kill();
}

void PukupukuNrvSwimReaction::execute(al::NerveKeeper* a1)
{
    sead::Vector3f moveDir;
    sead::Vector3f frontDir;
    Pukupuku* host = (Pukupuku*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "SwimReaction");
    if (al::isActionEnd(host)) {
        sead::Vector3f* vector3f = &al::getRailDir(host);
        f32 x13 = vector3f->x;
        f32 y = vector3f->y;
        moveDir.z = vector3f->z;
        moveDir.x = x13;
        moveDir.y = y;
        if (!al::isLoopRail(host)) moveDir.setMul(moveDir, -1.0f);
        al::tryStartAction(host, "SwimWait");
        al::calcFrontDirByQuat(&frontDir, host);
        if (!al::isParallelDirection(moveDir, frontDir, 0.01f)) {
            al::setNerve(host, &sPukupukuNrvTurn);
            return;
        }
        al::setNerve(host, &sPukupukuNrvMove);
    }
}
