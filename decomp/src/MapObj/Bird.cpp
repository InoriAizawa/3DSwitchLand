#include "MapObj/Bird.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaStateJumpSuper.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KabeheiMove.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Item/ItemType.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BirdNrvFlyStart.hpp"
#include "Library/Nerve/BirdNrvGroundWait.hpp"
#include "Library/Nerve/BirdNrvGroundWaitAction.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BirdFunctor.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "Math/Vector.hpp"
#include "Npc/Kinopio.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern u8 data_003BCF24[];

bool Bird::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f initialDir;
    if ((!al::isNerve(this, &sBirdNrvGroundWait) && !al::isNerve(this, &sBirdNrvGroundWaitAction)) || (!rp::isMsgItemGet(msg) && !rp::isMsgBlowDown(msg))) return false;
    initialDir = *&sead::Vector3f::ez;
    al::calcDirBetweenSensorsH(&initialDir, other, self);
    mFlyDir = initialDir;
    al::makeQuatFrontUp(al::getQuatPtr(this), mFlyDir, sead::Vector3f::ey);
    mFlyDir.y = 1.0f;
    al::normalizeOrZero(&mFlyDir);
    al::invalidateClipping(this);
    al::setNerve(this, &sBirdNrvFlyStart);
    return false;
}

void Bird::init(const al::ActorInitInfo& info)
{
    al::FunctorBase appearFunctor;
    s32 isWaitAction[1];
    s32 sensorRadius[2];
    al::initActorWithArchiveName(this, info, "Bird", NULL);
    mItemType = rp::initItemByObjectName(this, info, "Bird");
    sead::Quatf* quatf = &al::getQuat(this);
    f32 quatX = quatf->x;
    f32 quatY = quatf->y;
    f32 quatZ = quatf->z;
    mInitialQuat.w = quatf->w;
    mInitialQuat.x = quatX;
    mInitialQuat.y = quatY;
    mInitialQuat.z = quatZ;
    sead::Vector3f* trans = &al::getTrans(this);
    f32 transX = trans->x;
    f32 transY = trans->y;
    mInitialTrans.z = trans->z;
    mInitialTrans.x = transX;
    mInitialTrans.y = transY;
    mRotateDegree = 0.0f;
    field<u8>(isWaitAction, 0x0) = 0;
    al::tryGetArg0((bool*)isWaitAction, info);
    al::initNerve(this, field<u8>(isWaitAction, 0x0) != 0 ? (al::Nerve*)&sBirdNrvGroundWaitAction : &sBirdNrvGroundWait, 0);
    field<f32>(sensorRadius, 0x0) = al::getSensorRadius(this, "Body");
    bool hasSensorRadius = al::tryGetArg1((f32*)sensorRadius, info);
    if (hasSensorRadius) al::setSensorRadius(this, "Body", field<f32>(sensorRadius, 0x0));
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    copy<2>(&appearFunctor.mFunction, (void*)data_003BCF24);
    field<s32>(&appearFunctor, 0x0) = (s32)data_003D5DBC;
    appearFunctor.mObject = this;
    al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), appearFunctor);
    makeActorAppeared();
}

Bird::Bird(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    f32 unitY = flt((s32)data_00430504);
    f32 unitZ = data_00430508;
    f32 unitW = flt((s32)data_0043050C);
    mInitialQuat.x = sead::Quatf::unit.x;
    mInitialQuat.y = unitY;
    mInitialQuat.z = unitZ;
    mInitialQuat.w = unitW;
    mInitialTrans = *&sead::Vector3f::zero;
    mFlyDir = *&sead::Vector3f::ey;
    mRotateDegree = 0.0f;
    mStartDegree = 0.0f;
    mEndDegree = 0.0f;
    mItemType = cItemType_None;
}

void BirdNrvFlyStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f velocity;
    sead::Vector3f flyOffset;
    Bird* host = (Bird*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "FlyWait");
        al::startHitReaction(host, "\227\243\227\244" /* 離陸 */, &host->mInitialTrans);
    }
    flyOffset.setMul(host->mFlyDir, 2.0f);
    velocity = flyOffset;
    al::addVelocity(host, velocity);
    al::scaleVelocity(host, 0.99f);
    if (al::isStep(host, 3)) {
        sead::Quatf* quatf = &al::getQuat(host);
        rp::appearItemPopUpAbove(host->mItemType, host, host->mInitialTrans, *quatf);
        rp::startItemAppearSe(host->mItemType, host);
    }
    if (al::isGreaterEqualStep(host, 0x5A)) {
        al::startHitReactionDisappear(host);
        host->kill();
    }
}

void BirdNrvGroundWaitAction::execute(al::NerveKeeper* a1)
{
    Bird* host = (Bird*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Turn");
        host->mStartDegree = host->mRotateDegree;
        f32 turnDegree = al::getRandom(30.0f, 90.0f);
        if (al::isHalfProbability()) turnDegree = -turnDegree;
        host->mEndDegree = host->mStartDegree + turnDegree;
    }
    f32 degree = al::modf(al::calcNerveValue(host, 4, host->mStartDegree, host->mEndDegree) + 360.0f, 360.0f);
    host->mRotateDegree = degree;
    al::setQuatRotatedYDirDegree(host, host->mInitialQuat, degree);
    if (!al::isGreaterEqualStep(host, 4)) return;
    al::setNerve(host, &sBirdNrvGroundWait);
}

void BirdNrvGroundWait::execute(al::NerveKeeper* a1)
{
    const char* actionName;
    Bird* host = (Bird*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (al::isHalfProbability()) {
            actionName = "GroundWaitA";
        } else {
            actionName = "GroundWaitB";
        }
        al::tryStartAction(host, actionName);
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sBirdNrvGroundWaitAction);
}
