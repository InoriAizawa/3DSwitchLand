#include "MapObj/SpikeStick.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Enemy/EnemyAttackCylinder.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KillerGeneratorParts.hpp"
#include "Enemy/TeresaParts.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/KeyPose/KeyPoseCurrentTrans.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/SpikeStickNrvMoveFront.hpp"
#include "Library/Nerve/SpikeStickNrvWaitFront.hpp"
#include "Library/Nerve/SpikeStickNrvWaitOnSwitchA.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "MapObj/SpikeStickFunctor.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern u8 data_003BF348[];

bool SpikeStick::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f vector;
    if (al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangBreak(msg) || al::isMsgKickKouraBreak(msg)) {
        if (al::isSensorName(self, "Cylinder")) {
            al::calcUpDirByQuat(&vector, this);
            if (!al::isHitCylinderSensor(other, self, vector, 150.0f)) return false;
        }
        if (al::isMsgPlayerFireBallAttack(msg)) al::startHitReaction(this, "\203\164\203\100\203\103\203\101\203\173\201\133\203\213\203\161\203\142\203\147" /* ファイアボールヒット */, &other->mPosition);
        return true;
    }
    return false;
}

void SpikeStick::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    bool isInvincible;
    if (!al::isNerve(this, &sSpikeStickNrvWaitOnSwitchA) && !al::isSensorName(self, "Cylinder")) {
        if (!al::isSensorName(self, "Head") || al::isNerve(this, &sSpikeStickNrvMoveFront) || al::isNerve(this, &sSpikeStickNrvWaitFront)) al::sendMsgEnemyAttack(other, self);
        al::sendMsg43(other, self);
        if (rp::isPlayerBodySensor(other) && al::isNerve(this, &sSpikeStickNrvMoveFront)) {
            if (!rp::isPlayerInvincible()) {
                isInvincible = rp::isPlayerFigureRaccoonDogWhite();
                if (!isInvincible) goto L38;
            }
            isInvincible = true;
        L38:;
            if (!mIsStopAtPlayer) {
                if (!isInvincible) return;
            } else if (!isInvincible) {
                goto L5F;
            }
            if (!mIsCollideAtStop) {
                al::calcActorMtx(&mStopEffectMtx, this);
                vector.setMul(sSpikeStickStopEffectOffset, al::getScaleX(this));
                vector3 = vector;
                transformVector(&vector2, &mStopEffectMtx, &vector3);
                mStopEffectMtx.m[0][3] = vector2.x;
                mStopEffectMtx.m[1][3] = vector2.y;
                mStopEffectMtx.m[2][3] = vector2.z;
                al::startHitReaction(this, "\217\325\223\313" /* 衝突 */);
            }
        L5F:;
            mKeyPoseKeeper->next();
            al::startNerveAction(this, "WaitFront");
        }
    }
}

void SpikeStick::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector5;
    f32 tipShadowLength;
    sead::Vector3f vector4;
    f32 shadowLength;
    sead::Vector3f vector3;
    al::FunctorBase functorBase;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::initNerveAction(this, "WaitBack", &sSpikeStickNerveActionCollector, 0);
    al::tryGetArg5(&mIsStopAtPlayer, info);
    al::tryGetArg6(&mIsCollideAtStop, info);
    al::tryGetArg7(&mMoveSignDistance, info);
    al::initActor(this, info);
    mKeyPoseKeeper = al::createKeyPoseKeeper(info);
    al::setHitSensorPosPtr(this, "Body", &mBodySensorPos);
    f32 x14 = al::getSensorRadius(this, "Body");
    al::setSensorRadius(this, "Body", x14 * al::getScaleX(this));
    f32 x18 = al::getSensorRadius(this, "Head");
    al::setSensorRadius(this, "Head", x18 * al::getScaleX(this));
    sead::Vector3f* vector3f = &al::getSensorFollowPosOffset(this, "Head");
    vector.setMul(*vector3f, al::getScaleX(this));
    f32 y = vector.y;
    f32 z = vector.z;
    vector2.x = vector.x;
    vector2.y = y;
    vector2.z = z;
    al::setSensorFollowPosOffset(this, "Head", vector2);
    copy<2>(&functorBase.mFunction, (void*)data_003BF348);
    field<s32>(&functorBase, 0x0) = (s32)data_003D5A8C;
    functorBase.mObject = this;
    if (al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase)) {
        al::invalidateHitSensors(this);
        al::startNerveAction(this, "WaitOnSwitchA");
    }
    al::setShadowBaseMtx(this, &mShadowMtx, "Body");
    al::setShadowBaseMtx(this, &mShadowMtx, "Tip");
    shadowLength = 800.0f;
    if (al::tryGetArg8(&shadowLength, info)) {
        sead::Vector3f* vector3f2 = al::getShadowSize(this, "Body");
        f32 x37 = vector3f2->x;
        f32 y2 = vector3f2->y;
        vector3.z = vector3f2->z;
        vector3.x = x37;
        vector3.y = y2;
        vector3.y = shadowLength;
        al::setShadowSize(this, "Body", vector3);
    }
    tipShadowLength = 800.0f;
    if (al::tryGetArg8(&tipShadowLength, info)) {
        sead::Vector3f* vector3f3 = al::getShadowSize(this, "Tip");
        f32 x39 = vector3f3->x;
        f32 y3 = vector3f3->y;
        vector4.z = vector3f3->z;
        vector4.x = x39;
        vector4.y = y3;
        vector4.y = tipShadowLength;
        al::setShadowSize(this, "Tip", vector4);
    }
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "StopInvincible", &mStopEffectMtx);
    f32 x44 = al::getClippingRadius(this);
    al::setClippingInfo(this, &mClippingCenter, x44 * al::getScaleX(this));
    f32 x49 = al::getClippingRadius(this);
    vector5.x = 0.0f;
    vector5.y = x49;
    vector5.z = 0.0f;
    al::calcLocalOffsetTrans(&mClippingCenter, this, vector5);
    f32 x55 = al::lerpValue(0.0f, -0.5f, 0.0f);
    sead::Quatf* quatf = al::getQuatPtr(this);
    al::calcSlerpKeyQuat(quatf, mKeyPoseKeeper, x55);
    al::trySyncStageSwitchAppear(this);
}

void SpikeStick::control()
{
    s32 b5c[16];
    if (!al::isNerve(this, &sSpikeStickNrvWaitOnSwitchA)) {
        sead::Matrix34f* matrix34f = getBaseMtx();
        ((sead::Vector3f*)((s32)b5c + 0x18))->setMul(sSpikeStickBodyEndOffset, al::getScaleX(this));
        copy<3>(b5c, (void*)((s32)b5c + 0x18));
        transformVector((sead::Vector3f*)((s32)b5c + 0x30), matrix34f, (sead::Vector3f*)b5c);
        sead::Vector3f* vector3f = &al::getTrans(this);
        al::calcClosestSegmentPoint(&mBodySensorPos, rp::getPlayerPos(), *vector3f, *(sead::Vector3f*)((s32)b5c + 0x30));
    }
    f32 x19 = al::getClippingRadius(this);
    field<f32>(b5c, 0x4) = 0.0f;
    field<f32>(b5c, 0x8) = x19;
    field<f32>(b5c, 0xC) = 0.0f;
    al::calcLocalOffsetTrans(&mClippingCenter, this, *(sead::Vector3f*)((s32)b5c + 4));
    al::calcUpDir((sead::Vector3f*)((s32)b5c + 0x24), this);
    if (!al::isParallelDirection(*(sead::Vector3f*)((s32)b5c + 0x24), sead::Vector3f::ey, 0.01f)) al::makeMtxFrontUpPos(&mShadowMtx, *(sead::Vector3f*)((s32)b5c + 0x24), sead::Vector3f::ey, al::getTrans(this));
}

SpikeStick::SpikeStick(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mKeyPoseKeeper = NULL;
    mMoveTime = 0x3C;
    mMoveSignDistance = 200.0f;
    mMoveSignRate = 0.0f;
    mIsCollideAtStop = false;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mBodySensorPos.x = sead::Vector3f::zero.x;
    mBodySensorPos.y = y;
    mBodySensorPos.z = z;
    mIsStopAtPlayer = false;
    f32 z2 = sead::Vector3f::zero.z;
    copy<2>(&mMoveBackStartTrans, (void*)&sead::Vector3f::zero);
    mMoveBackStartTrans.z = z2;
    mMoveBackStartRate = 0.0f;
    mClippingCenter.x = 0.0f;
    mClippingCenter.y = 0.0f;
    mClippingCenter.z = 0.0f;
    makeIdentity(&mShadowMtx);
    makeIdentity(&mStopEffectMtx);
}

const char* SpikeStickNrvMoveFront::vf08()
{
    return "MoveFront";
}

void SpikeStickNrvMoveFront::execute(al::NerveKeeper* a1)
{
    SpikeStick* host = (SpikeStick*)a1->mHost;
    if (al::isFirstStep(host)) host->mMoveTime = host->calcMoveTime(al::getCurrentKeyTrans(host->mKeyPoseKeeper));
    f32 easeInRate = al::calcNerveEaseInRate(host, host->mMoveTime);
    f32 moveSignRate = host->mMoveSignRate;
    f32 moveRate = easeInRate;
    sead::Vector3f* vector3f = al::getTransPtr(host);
    al::calcLerpKeyTrans(vector3f, host->mKeyPoseKeeper, moveSignRate + (1.0f - moveSignRate) * moveRate);
    f32 rotateRate = al::lerpValue(moveRate, 0.0f, 1.0f);
    sead::Quatf* quatf = al::getQuatPtr(host);
    al::calcSlerpKeyQuat(quatf, host->mKeyPoseKeeper, rotateRate);
    host->mMoveBackStartRate = 1.0f - moveRate;
    if (!al::isStep(host, host->mMoveTime)) return;
    host->mKeyPoseKeeper->next();
    al::startNerveAction(host, "WaitFront");
}

const char* SpikeStickNrvWaitFront::vf08()
{
    return "WaitFront";
}

void SpikeStickNrvWaitFront::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    SpikeStick* host = (SpikeStick*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startHitReaction(host, "\222\342\216\176" /* 停止 */);
        if (host->mIsCollideAtStop) {
            al::calcActorMtx(&host->mStopEffectMtx, host);
            vector.setMul(sSpikeStickStopEffectOffset, al::getScaleX(host));
            vector3 = vector;
            transformVector(&vector2, &host->mStopEffectMtx, &vector3);
            host->mStopEffectMtx.m[0][3] = vector2.x;
            host->mStopEffectMtx.m[1][3] = vector2.y;
            host->mStopEffectMtx.m[2][3] = vector2.z;
            al::startHitReaction(host, "\217\325\223\313" /* 衝突 */);
        }
    }
    s32 waitStep = al::getCurrentKeyArg2(host->mKeyPoseKeeper);
    if (waitStep < 0) waitStep = 0x3C;
    if (!al::isStep(host, waitStep)) return;
    al::startNerveAction(host, "MoveBack");
}

const char* SpikeStickNrvWaitOnSwitchA::vf08()
{
    return "WaitOnSwitchA";
}

void SpikeStickNrvWaitOnSwitchA::execute(al::NerveKeeper* a1)
{

}
