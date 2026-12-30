#include "Enemy/Garigari.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Effect/EffectObjLiftLiner.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GarigariNrvFall.hpp"
#include "Library/Nerve/GarigariNrvRotateLoop.hpp"
#include "Library/Nerve/GarigariNrvRotateStart.hpp"
#include "Library/Nerve/GarigariNrvSwitchWait.hpp"
#include "Library/Nerve/GarigariNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Sound/SeStop.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BDB34;
extern s32 data_003BDB38;

bool Garigari::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f sideDir;
    sead::Vector3f offset;
    al::calcSideDirByQuat(&sideDir, al::getQuat(this));
    f32 offsetX = other->mPosition.x;
    f32 offsetY = other->mPosition.y;
    offset.z = other->mPosition.z;
    offset.x = offsetX;
    offset.y = offsetY;
    offset.setSub(offset, self->mPosition);
    f32 sideDistance = sideDir.x * offset.x + sideDir.y * offset.y + sideDir.z * offset.z;
    if (!(sideDistance > 0.0f)) sideDistance = -sideDistance;
    if (sideDistance >= 65.0f || (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangReflect(msg) && !al::isMsgKickKouraReflect(msg))) return false;
    rp::startHitReactionAttackerByMsg(msg, self, other);
    return true;
}

void Garigari::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f sideDir;
    sead::Vector3f offset;
    if (!mFlags.mIsDead && al::isSensorName(self, "Attack")) {
        al::calcSideDirByQuat(&sideDir, al::getQuat(this));
        f32 offsetX = other->mPosition.x;
        f32 offsetY = other->mPosition.y;
        offset.z = other->mPosition.z;
        offset.x = offsetX;
        offset.y = offsetY;
        offset.setSub(offset, self->mPosition);
        f32 sideDistance = sideDir.x * offset.x + sideDir.y * offset.y + sideDir.z * offset.z;
        if (!(sideDistance > 0.0f)) sideDistance = -sideDistance;
        if (sideDistance < 60.0f) {
            al::sendMsg41(other, self);
            al::sendMsg42(other, self);
            if (al::isSensorPlayer(other)) al::sendMsgEnemyAttack(other, self);
        }
    }
}

void GarigariNrvRotateLoop::execute(al::NerveKeeper* a1)
{
    sead::Vector3f moveDir;
    Garigari* host = (Garigari*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "RotateLoop");
        if (host->mCutStartFrame >= host->mCutEndFrame) {
            al::emitEffect(&((al::IUseEffectKeeper&)*host), "Cut", NULL);
            al::startLevelSeByName(&((al::IUseAudioKeeper&)*host), "SeEmLvGarigariCutting");
        }
        al::invalidateClipping(host);
    }
    if (al::isExistRail(host)) {
        al::moveSyncRailTurn(host, host->mMoveSpeed);
        sead::Vector3f* railDir = &al::getRailDir(host);
        f32 dirX = railDir->x;
        f32 dirY = railDir->y;
        moveDir.z = railDir->z;
        moveDir.x = dirX;
        moveDir.y = dirY;
        if (!al::isLoopRail(host)) moveDir.setMul(moveDir, -1.0f);
        al::turnQuatToDirection(host, moveDir, 5.0f);
        if (al::isRailReachedEnd(host)) {
            if (host->mCutStartFrame >= host->mCutEndFrame) {
                al::deleteEffect(&((al::IUseEffectKeeper&)*host), "Cut");
                al::stopSeByName(&((al::IUseAudioKeeper&)*host), "SeEmLvGarigariCutting", 0);
            }
            al::setNerve(host, &sGarigariNrvFall);
        }
    }
}

void Garigari::updateFallVelocity()
{
    sead::Vector3f gravityDir;
    sead::Vector3f accel;
    sead::Vector3f accelWork;
    al::isOnGround(this, 0);
    f32 gravityZ = -data_004305DC;
    f32 gravityY = -flt((s32)data_004305D8);
    gravityDir.x = -sead::Vector3f::ey.x;
    gravityDir.y = gravityY;
    gravityDir.z = gravityZ;
    accelWork.setMul(gravityDir, 2.4f);
    accel = accelWork;
    al::addVelocity(this, accel);
    al::scaleVelocity(this, 0.98f);
}

void Garigari::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functor;
    al::initActor(this, info);
    al::initNerve(this, &sGarigariNrvSwitchWait, 0);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchWriteB(&((al::IUseStageSwitch&)*this), info);
    s32 functorAdjust = data_003BDB38;
    functor.mFunction = data_003BDB34;
    functor.mFunctionAdjustment = functorAdjust;
    field<s32>(&functor, 0x0) = (s32)data_003D5E1C;
    functor.mObject = this;
    if (!al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functor) && al::isNerve(this, &sGarigariNrvSwitchWait)) al::setNerve(this, &sGarigariNrvWait);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToStart(this);
    }
    if (al::tryGetArg0(&mMoveSpeed, info)) mMoveSpeed *= 0.1f;
    if (al::isExistRail(info) && al::tryGetArg1(&mMoveTime, info)) {
        f32 railLength = al::calcRailCoordToEdge(this);
        mMoveSpeed = railLength / (f32)mMoveTime;
    }
    al::tryGetArg2(&mStartWaitTime, info);
    al::tryGetArg3(&mCutStartFrame, info);
    if (!al::tryGetArg4(&mCutEndFrame, info) || mCutEndFrame > mCutStartFrame) {
        makeActorAppeared();
        return;
    }
    al::LiveActor::kill();
}

void Garigari::control()
{
    s32 cutEndFrame = mCutEndFrame;
    if (mCutStartFrame < cutEndFrame && cutEndFrame >= mCutFrame && (al::isNerve(this, &sGarigariNrvRotateStart) || al::isNerve(this, &sGarigariNrvRotateLoop) || al::isNerve(this, &sGarigariNrvFall))) {
        if (mCutFrame == mCutStartFrame) {
            al::emitEffect(&((al::IUseEffectKeeper&)*this), "Cut", NULL);
            al::startLevelSeByName(&((al::IUseAudioKeeper&)*this), "SeEmLvGarigariCutting");
        }
        if (mCutFrame == mCutEndFrame) {
            al::deleteEffect(&((al::IUseEffectKeeper&)*this), "Cut");
            al::stopSeByName(&((al::IUseAudioKeeper&)*this), "SeEmLvGarigariCutting", 0);
        }
        mCutFrame++;
    }
}

Garigari::Garigari(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveSpeed = 10.0f;
    mStartWaitTime = 0;
    mMoveTime = -1;
    mCutStartFrame = 0;
    mCutEndFrame = -1;
    mCutFrame = 0;
}

void GarigariNrvSwitchWait::execute(al::NerveKeeper* a1)
{
    Garigari* host = (Garigari*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void GarigariNrvFall::execute(al::NerveKeeper* a1)
{
    Garigari* host = (Garigari*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "FallLoop");
        al::onStageSwitchB(&((al::IUseStageSwitch&)*host));
    }
    host->updateFallVelocity();
    if (!al::isGreaterStep(host, 0x1E)) return;
    host->kill();
}

void GarigariNrvRotateStart::execute(al::NerveKeeper* a1)
{
    Garigari* host = (Garigari*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "RotateStart");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGarigariNrvRotateLoop);
}

void GarigariNrvWait::execute(al::NerveKeeper* a1)
{
    Garigari* host = (Garigari*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterEqualStep(host, host->mStartWaitTime)) return;
    al::setNerve(host, &sGarigariNrvRotateStart);
}
