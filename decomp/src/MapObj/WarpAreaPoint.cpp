#include "MapObj/WarpAreaPoint.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeClose.hpp"
#include "Library/Audio/BgmMiniGameStop.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitSensorDirector.hpp"
#include "Library/Layout/WipeSimpleOpen.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatAxes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WarpAreaPointNrvBindWait.hpp"
#include "Library/Nerve/WarpAreaPointNrvCloseWipe.hpp"
#include "Library/Nerve/WarpAreaPointNrvFall.hpp"
#include "Library/Nerve/WarpAreaPointNrvFallStart.hpp"
#include "Library/Nerve/WarpAreaPointNrvLand.hpp"
#include "Library/Nerve/WarpAreaPointNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetDamageFloor.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

bool WarpAreaPoint::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f velocity;
    bool isReceived;
    if (rp::isMsgBindStart(msg)) {
        isReceived = true;
    } else {
        if (!rp::isMsgBindInit(msg)) {
            if (!rp::isMsgBindCancel(msg)) {
                isReceived = al::isMsg59(msg);
                if (!isReceived) return isReceived;
                rp::sendPuppetMsg59(mPuppet);
                rp::openWipe(-1.0f);
                al::invalidateHitSensors(this);
                if (!mPuppet) goto L5A;
            } else {
                rp::openWipe(-1.0f);
                al::invalidateHitSensors(this);
                if (!mPuppet) goto L5A;
            }
            rp::endPuppetAndNull(&mPuppet, NULL);
        L5A:;
            al::setNerve(this, &sWarpAreaPointNrvWait);
            return true;
        }
        mPuppet = rp::startPlayerPuppet(self, other);
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        rp::setPuppetVelocity(mPuppet, velocity);
        rp::startPuppetAction(mPuppet, sead::SafeString("Fall"));
        sead::Vector3f* vector3f = &al::getTrans(this);
        rp::setPuppetTrans(mPuppet, *vector3f);
        sead::Quatf* quatf = &al::getQuat(this);
        rp::setPuppetQuat(mPuppet, *quatf);
        al::invalidateHitSensors(this);
        al::setNerve(this, &sWarpAreaPointNrvFallStart);
        isReceived = true;
    }
    return isReceived;
}

void WarpAreaPoint::init(const al::ActorInitInfo& info)
{
    sead::Vector3f offset;
    al::initActorPoseTQSV(this);
    al::initActorSRT(this, info);
    mCameraTicket = al::initObjectCamera(this, info, "");
    mAreaGroup = al::createLinkAreaGroup(this, info, NULL, "\216\161\213\237\203\107\203\212\203\101\203\117\203\213\201\133\203\166" /* 子供エリアグループ */, "\216\161\213\237\203\107\203\212\203\101" /* 子供エリア */);
    al::initHitSensor(this, 1);
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    al::addHitSensorBindable(this, "Bind", 8, offset, 1.0f);
    al::setHitSensorPosPtr(this, "Bind", &mBindPos);
    al::invalidateHitSensors(this);
    al::invalidateClipping(this);
    al::initExecutorMapObjMovement(this, info);
    al::initNerve(this, &sWarpAreaPointNrvWait, 0);
    makeActorAppeared();
}

WarpAreaPoint::WarpAreaPoint(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPuppet = NULL;
    mAreaGroup = NULL;
    mBindPos.x = 0.0f;
    mBindPos.y = 0.0f;
    mBindPos.z = 0.0f;
    mCameraTicket = NULL;
}

al::HitSensor* al::addHitSensorBindable(al::LiveActor* actor, const char* name, s32 maxSensorNum, const sead::Vector3f& offset, f32 radius)
{
    al::HitSensorKeeper* hitSensorKeeper = actor->mHitSensorKeeper;
    al::HitSensor* hitSensor = hitSensorKeeper->addSensor(actor, name, cHitSensorType_Bindable, radius, maxSensorNum, al::getTransPtr(actor), NULL, offset);
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mHitSensorDirector->setHitGroup(hitSensor);
    return hitSensor;
}

void WarpAreaPointNrvCloseWipe::execute(al::NerveKeeper* a1)
{
    WarpAreaPoint* host = (WarpAreaPoint*)a1->mHost;
    if (!rp::isPatapataWingWarping()) {
        if (!rp::isWipeClosed()) return;
        al::validateHitSensors(host);
        al::setNerve(host, &sWarpAreaPointNrvBindWait);
        return;
    }
    rp::openWipe(-1.0f);
    al::invalidateHitSensors(host);
    if (host->mPuppet) rp::endPuppetAndNull(&host->mPuppet, NULL);
    al::setNerve(host, &sWarpAreaPointNrvWait);
}

void WarpAreaPointNrvFall::execute(al::NerveKeeper* a1)
{
    WarpAreaPoint* host = (WarpAreaPoint*)a1->mHost;
    rp::movePuppetInAir(host->mPuppet);
    if (!rp::isPuppetOnGround(host->mPuppet)) return;
    al::CameraTicket* cameraTicket = host->mCameraTicket;
    if (cameraTicket) al::endCamera(cameraTicket);
    al::setNerve(host, &sWarpAreaPointNrvLand);
}

void WarpAreaPointNrvLand::execute(al::NerveKeeper* a1)
{
    WarpAreaPoint* host = (WarpAreaPoint*)a1->mHost;
    if (al::isFirstStep(host)) rp::startPuppetAction(host->mPuppet, sead::SafeString("LandStiffen"));
    rp::movePuppetOnGround(host->mPuppet);
    rp::updatePuppetTouchDamageFloor(host->mPuppet);
    if (!rp::isPuppetActionEnd(host->mPuppet)) return;
    rp::openWipe(-1.0f);
    al::invalidateHitSensors(host);
    if (host->mPuppet) rp::endPuppetAndNull(&host->mPuppet, NULL);
    al::setNerve(host, &sWarpAreaPointNrvWait);
}

void WarpAreaPointNrvWait::execute(al::NerveKeeper* a1)
{
    WarpAreaPoint* host = (WarpAreaPoint*)a1->mHost;
    if (rp::isPatapataWingWarping() || !rp::isPlayerInAreaGroup(host->mAreaGroup) || rp::isPlayerBindAction()) return;
    rp::closeWipe(-1.0f);
    al::setNerve(host, &sWarpAreaPointNrvCloseWipe);
}

void WarpAreaPointNrvFallStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f velocity;
    WarpAreaPoint* host = (WarpAreaPoint*)a1->mHost;
    if (!al::isFirstStep(host)) {
        rp::movePuppetInAir(host->mPuppet);
        if (al::isGreaterEqualStep(host, 0)) {
            rp::openWipe(-1.0f);
            al::setNerve(host, &sWarpAreaPointNrvFall);
        }
    } else {
        al::CameraTicket* cameraTicket = host->mCameraTicket;
        if (cameraTicket) al::startCamera(cameraTicket);
        rp::startPuppetAction(host->mPuppet, sead::SafeString("Fall"));
        velocity.x = 0.0f;
        velocity.y = -45.0f;
        velocity.z = 0.0f;
        rp::setPuppetVelocity(host->mPuppet, velocity);
        al::stopMiniGameBgm(0x1E);
    }
}

void WarpAreaPointNrvBindWait::execute(al::NerveKeeper* a1)
{
    WarpAreaPoint* host = (WarpAreaPoint*)a1->mHost;
    if (!rp::isPatapataWingWarping()) {
        sead::Vector3f* vector3f = &rp::getPlayerTrans();
        f32 x5 = vector3f->x;
        f32 y = vector3f->y;
        host->mBindPos.z = vector3f->z;
        host->mBindPos.x = x5;
        host->mBindPos.y = y;
        return;
    }
    rp::openWipe(-1.0f);
    al::invalidateHitSensors(host);
    if (host->mPuppet) rp::endPuppetAndNull(&host->mPuppet, NULL);
    al::setNerve(host, &sWarpAreaPointNrvWait);
}
