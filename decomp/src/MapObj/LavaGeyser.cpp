#include "MapObj/LavaGeyser.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyAttackCylinder.hpp"
#include "Enemy/GororiParts.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/LavaGeyserNrvAppear.hpp"
#include "Library/Nerve/LavaGeyserNrvAppearSign.hpp"
#include "Library/Nerve/LavaGeyserNrvDelay.hpp"
#include "Library/Nerve/LavaGeyserNrvDisappear.hpp"
#include "Library/Nerve/LavaGeyserNrvSwitchWait.hpp"
#include "Library/Nerve/LavaGeyserNrvTopLava.hpp"
#include "Library/Nerve/LavaGeyserNrvUnderLava.hpp"
#include "Library/Nerve/LiftGeyserNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/LiftGeyser.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void LavaGeyser::endClipped()
{
    al::tryEmitEffect(&((al::IUseEffectKeeper&)*this), "Splash", NULL);
    al::LiveActor::endClipped();
}

bool LavaGeyser::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f axis;
    s32 isReceived;
    if (al::isSensorName(self, "Body")) {
        axis = *&sead::Vector3f::ey;
        if (al::isHitCylinderSensor(other, self, axis, mSensorRadius) && al::isMsgPlayerFireBallAttack(msg)) {
            isReceived = 1;
            return isReceived;
        }
    }
    isReceived = 0;
    return isReceived;
}

void LavaGeyser::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f axis;
    if (al::isSensorName(self, "Body")) {
        axis = *&sead::Vector3f::ey;
        if (al::isHitCylinderSensor(other, self, axis, mSensorRadius)) {
            al::sendMsg50(other, self);
            al::sendMsg41(other, self);
        }
    }
}

void LavaGeyser::startClipped()
{
    al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "Splash");
    al::LiveActor::startClipped();
}

void LavaGeyser::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f heightOffset;
    sead::Vector3f down;
    sead::Vector3f halfHeightOffset;
    sead::Vector3f vector;
    sead::Vector3f up;
    sead::Vector3f sensorOffset;
    const char* objectName;
    al::tryGetObjectName(&objectName, info);
    if (!al::isEqualString(objectName, "LavaGeyser4M")) {
        if (al::isEqualString(objectName, "LavaGeyser16M")) {
            al::initActorWithArchiveName(this, info, "LavaGeyser16M", NULL);
            mSensorRadius = 650.0f;
            mSpeed = 360.0f;
        }
    } else {
        al::initActorWithArchiveName(this, info, "LavaGeyser4M", NULL);
        mSensorRadius = 155.0f;
        mSpeed = 30.0f;
    }
    al::tryGetArg0(&mUnderLavaStep, info);
    al::tryGetArg1(&mTopLavaStep, info);
    al::tryGetArg2(&mHeight, info);
    al::tryGetArg3(&mDelayStep, info);
    al::tryGetArg4(&mIsConstantSpeed, info);
    al::setSensorRadius(this, mHeight * 0.5f - 50.0f);
    f32 x10 = sead::Vector3f::ey.x;
    f32 s_001EBDCC = flt((s32)data_004305D8);
    f32 x11 = data_004305DC;
    up.x = x10;
    up.y = s_001EBDCC;
    up.z = x11;
    down.x = -x10;
    down.y = -s_001EBDCC;
    down.z = -x11;
    vector2.setMul(down, mHeight);
    vector = vector2;
    vector3.setDiv(vector, 2.0f);
    sensorOffset = vector3;
    al::setSensorFollowPosOffset(this, sensorOffset);
    al::setEffectFollowPosPtr(&((al::IUseEffectKeeper&)*this), "Splash", &mInitTrans);
    al::setEffectFollowPosPtr(&((al::IUseEffectKeeper&)*this), "AppearSign", &mInitTrans);
    sead::Vector3f* trans = &al::getTrans(this);
    mInitTrans.x = trans->x;
    mInitTrans.y = trans->y;
    mInitTrans.z = trans->z;
    sead::Vector3f* trans2 = &al::getTrans(this);
    up = *&sead::Vector3f::ey;
    vector4.setMul(up, mHeight);
    heightOffset = vector4;
    vector5.setDiv(heightOffset, 2.0f);
    halfHeightOffset = vector5;
    vector6.setSub(*trans2, halfHeightOffset);
    mCenterTrans = vector6;
    al::setClippingInfo(this, &mCenterTrans, 300.0f + mHeight * 0.5f);
    if (!al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) {
        al::initNerve(this, &sLavaGeyserNrvUnderLava, 0);
    } else {
        al::initNerve(this, &sLavaGeyserNrvSwitchWait, 0);
    }
    makeActorAppeared();
}

void LavaGeyser::control()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f halfHeightOffset;
    sead::Vector3f heightOffset;
    sead::Vector3f up;
    sead::Vector3f vector;
    if (!al::isNerve(this, &sLavaGeyserNrvSwitchWait)) {
        sead::Vector3f* trans = &al::getTrans(this);
        f32 x5 = sead::Vector3f::ey.x;
        f32 s_001EBDCC = flt((s32)data_004305D8);
        up.z = data_004305DC;
        up.x = x5;
        up.y = s_001EBDCC;
        vector.setMul(up, mHeight);
        heightOffset = vector;
        vector2.setDiv(heightOffset, 2.0f);
        halfHeightOffset = vector2;
        vector3.setSub(*trans, halfHeightOffset);
        mCenterTrans = vector3;
    }
}

LavaGeyser::LavaGeyser(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mDecel = 0.0f;
    mMoveStep = 0x5A;
    mUnderLavaStep = 0x3C;
    mTopLavaStep = 0x5A;
    mHeight = 1800.0f;
    mDelayStep = 0;
    mInitTrans = *&sead::Vector3f::zero;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mCenterTrans.z = sead::Vector3f::zero.z;
    mCenterTrans.x = x5;
    mCenterTrans.y = y;
    mIsConstantSpeed = false;
    mSensorRadius = 155.0f;
    mSpeed = 30.0f;
}

void LiftGeyser::startBySwitch()
{
    al::setNerve(this, &sLiftGeyserNrvWait);
}

void al::setSensorRadius(al::LiveActor* actor, f32 radius)
{
    actor->mHitSensorKeeper->getSensor(NULL)->mRadius = radius;
}

void al::setSensorFollowPosOffset(al::LiveActor* actor, const sead::Vector3f& offset)
{
    actor->mHitSensorKeeper->getSensor(NULL)->mFollowPosOffset = offset;
}

void LavaGeyserNrvAppear::execute(al::NerveKeeper* a1)
{
    f32 moveStepBits;
    LavaGeyser* host = (LavaGeyser*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (!host->mIsConstantSpeed) {
            f32 height = host->mHeight;
            f32 speed = host->mSpeed;
            moveStepBits = flt(toInt(height * 2.0f / speed));
            host->mDecel = speed * speed / (height * 2.0f);
        } else {
            moveStepBits = flt(toInt(host->mHeight / host->mSpeed));
        }
        (f32&)host->mMoveStep = moveStepBits;
        al::startHitReaction(host, "\217\157\214\273" /* 出現 */);
        al::setVelocityY(host, host->mSpeed);
        al::tryStartAction(host, "Appear");
        al::emitEffect(&((al::IUseEffectKeeper&)*host), "Splash", NULL);
    }
    s32 nerveStep = al::getNerveStep(host);
    al::setVelocityY(host, host->mSpeed - host->mDecel * (f32)nerveStep);
    if (!al::isGreaterEqualStep(host, host->mMoveStep)) return;
    al::setNerve(host, &sLavaGeyserNrvTopLava);
}

void LavaGeyserNrvTopLava::execute(al::NerveKeeper* a1)
{
    LavaGeyser* host = (LavaGeyser*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "TopLava");
    }
    if (!al::isGreaterEqualStep(host, host->mTopLavaStep)) return;
    al::setNerve(host, &sLavaGeyserNrvDisappear);
}

void LavaGeyserNrvDelay::execute(al::NerveKeeper* a1)
{
    LavaGeyser* host = (LavaGeyser*)a1->mHost;
    if (!al::isGreaterEqualStep(host, host->mDelayStep)) return;
    al::setNerve(host, &sLavaGeyserNrvAppear);
}

void LavaGeyserNrvDisappear::execute(al::NerveKeeper* a1)
{
    LavaGeyser* host = (LavaGeyser*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startHitReaction(host, "\217\301\226\305" /* 消滅 */);
        al::tryStartAction(host, "Disappear");
    }
    if (!host->mIsConstantSpeed) {
        s32 nerveStep = al::getNerveStep(host);
        al::setVelocityY(host, -(host->mDecel * (f32)nerveStep));
    } else {
        al::setVelocityY(host, -host->mSpeed);
    }
    if (!al::isGreaterEqualStep(host, host->mMoveStep)) return;
    al::setNerve(host, &sLavaGeyserNrvUnderLava);
    al::tryDeleteEffect(&((al::IUseEffectKeeper&)*host), "Splash");
}

void LavaGeyserNrvUnderLava::execute(al::NerveKeeper* a1)
{
    LavaGeyser* host = (LavaGeyser*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::setTrans(host, host->mInitTrans);
        al::tryStartAction(host, "UnderLava");
    }
    if (!al::isGreaterEqualStep(host, host->mUnderLavaStep)) return;
    al::setNerve(host, &sLavaGeyserNrvAppearSign);
}

void LavaGeyserNrvAppearSign::execute(al::NerveKeeper* a1)
{
    LavaGeyser* host = (LavaGeyser*)a1->mHost;
    if (al::isFirstStep(host)) al::emitEffect(&((al::IUseEffectKeeper&)*host), "AppearSign", NULL);
    if (!al::isGreaterEqualStep(host, 0x1E)) return;
    al::tryDeleteEffect(&((al::IUseEffectKeeper&)*host), "AppearSign");
    al::setNerve(host, &sLavaGeyserNrvAppear);
}

void LavaGeyserNrvSwitchWait::execute(al::NerveKeeper* a1)
{
    LavaGeyser* host = (LavaGeyser*)a1->mHost;
    if (!al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) return;
    al::setNerve(host, &sLavaGeyserNrvDelay);
}
