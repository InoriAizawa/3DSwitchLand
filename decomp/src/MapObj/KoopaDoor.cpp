#include "MapObj/KoopaDoor.hpp"

#include "Boss/KoopaCameras.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Demo/DemoStarter.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeClose.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/TriangleWallCode.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/WipeSimpleOpen.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/KoopaDoorNrvEnter.hpp"
#include "Library/Nerve/KoopaDoorNrvOpen.hpp"
#include "Library/Nerve/KoopaDoorNrvRestart.hpp"
#include "Library/Nerve/KoopaDoorNrvStartDemo.hpp"
#include "Library/Nerve/KoopaDoorNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/ApplicationQuit.hpp"
#include "System/Heap.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

bool KoopaDoor::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f frontDir;
    sead::Vector3f toDoor;
    bool isReceived;
    if (rp::isMsgBindStart(msg)) {
        if (al::isNerve(this, &sKoopaDoorNrvOpen) && rp::isPlayerOnGround()) {
            al::calcFrontDir(&frontDir, this);
            toDoor.setSub(al::getTrans(this), other->mPosition);
            if (frontDir.x * toDoor.x + frontDir.y * toDoor.y + frontDir.z * toDoor.z > 0.0f) return true;
        }
        isReceived = false;
        return isReceived;
    }
    if (!rp::isMsgBindInit(msg)) {
        isReceived = rp::isMsgBindCancel(msg);
        if (!isReceived) return isReceived;
        mPuppet = NULL;
        al::setNerve(this, &sKoopaDoorNrvOpen);
        rp::validateSceneInput();
        al::validateClipping(this);
    } else {
        mPuppet = rp::startPlayerPuppet(self, other);
        rp::stopTimeLimit();
        rp::invalidateStageOperation();
        al::invalidateClipping(this);
        if (!rp::isPuppetActionPlaying(mPuppet, sead::SafeString("Move"))) {
            mRunSpeed = 14.5f;
            rp::startPuppetAction(mPuppet, sead::SafeString("RunCourseSelect"));
            rp::setPuppetAnimRate(mPuppet, 2.0f);
        } else {
            sead::Vector3f* puppetVelocity = &rp::getPuppetVelocity(mPuppet);
            f32 velocityX = puppetVelocity->x;
            f32 velocityY = puppetVelocity->y;
            f32 velocityZ = puppetVelocity->z;
            mRunSpeed = __builtin_sqrtf(velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ);
        }
        al::setNerve(this, &sKoopaDoorNrvEnter);
    }
    return true;
}

void KoopaDoor::init(const al::ActorInitInfo& info)
{
    DemoStarter* demoStarter_;
    al::initActorWithArchiveName(this, info, "KoopaThirdLastGate", NULL);
    al::getLinksTransAndQuat(&mStartTrans, &mStartQuat, info, 0);
    demoStarter_ = new DemoStarter("DemoKoopaLv3Stage");
    al::initCreateActorNoPlacementInfo((al::LiveActor*)demoStarter_, info);
    mDemoStarter = demoStarter_;
    mIsStartDemo = rp::isCurrentCourseCleared() ^ 1;
    al::initNerve(this, &sKoopaDoorNrvWait, 0);
    makeActorAppeared();
}

void KoopaDoorNrvEnter::execute(al::NerveKeeper* a1)
{
    sead::Vector3f nextTransWork;
    sead::Vector3f moveWork;
    sead::Vector3f toTargetWork;
    sead::Vector3f move;
    sead::Vector3f nextTrans;
    sead::Vector3f toTargetDir;
    sead::Vector3f targetWork;
    sead::Vector3f farOffset;
    sead::Vector3f target;
    sead::Vector3f puppetFront;
    sead::Vector3f toTarget;
    sead::Vector3f doorFront;
    sead::Vector3f farWork;
    KoopaDoor* host = (KoopaDoor*)a1->mHost;
    if (al::isFirstStep(host)) rp::closeWipe(30.0f);
    sead::Vector3f* puppetFrontPtr = &rp::getPuppetFront(host->mPuppet);
    f32 frontX = puppetFrontPtr->x;
    f32 frontZ = puppetFrontPtr->z;
    puppetFront.y = puppetFrontPtr->y;
    puppetFront.z = frontZ;
    puppetFront.x = frontX;
    al::calcFrontDir(&doorFront, host);
    sead::Vector3f* doorTrans = &al::getTrans(host);
    farWork.setMul(doorFront, 2000.0f);
    farOffset = farWork;
    targetWork.setSub(*doorTrans, farOffset);
    target = targetWork;
    toTargetWork.setSub(target, rp::getPuppetTrans(host->mPuppet));
    toTarget = toTargetWork;
    al::normalize(&toTargetDir, toTarget);
    al::turnVecToVecCos(&puppetFront, puppetFront, toTargetDir, sead::Vector3f::ey, 0.13962634f, 0.02f);
    rp::setPuppetFront(host->mPuppet, puppetFront);
    sead::Vector3f* puppetTrans = &rp::getPuppetTrans(host->mPuppet);
    moveWork.setMul(puppetFront, host->mRunSpeed);
    move = moveWork;
    nextTransWork.setAdd(*puppetTrans, move);
    nextTrans = nextTransWork;
    rp::setPuppetTrans(host->mPuppet, nextTrans);
    if (rp::isWipeClosed()) {
        rp::setPuppetTrans(host->mPuppet, host->mStartTrans);
        rp::setPuppetQuat(host->mPuppet, host->mStartQuat);
        rp::startPuppetAction(host->mPuppet, sead::SafeString("WaitBattle"));
        al::tryOnStageSwitchA(&((al::IUseStageSwitch&)*host));
        if (!host->mIsStartDemo) {
            al::setNerve(host, &sKoopaDoorNrvRestart);
        } else {
            al::setNerve(host, &sKoopaDoorNrvStartDemo);
        }
        host->mIsStartDemo = false;
    }
}

KoopaDoor::KoopaDoor(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPuppet = NULL;
    mDemoStarter = NULL;
    mStartTrans.x = 0.0f;
    mStartTrans.y = 0.0f;
    mStartTrans.z = 0.0f;
    f32 quatX = sead::Quatf::unit.x;
    f32 quatY = flt((s32)data_00430504);
    f32 quatZ = data_00430508;
    mStartQuat.w = flt((s32)data_0043050C);
    mStartQuat.x = quatX;
    mStartQuat.y = quatY;
    mStartQuat.z = quatZ;
    mRunSpeed = 0.0f;
    mIsStartDemo = true;
}

void KoopaDoorNrvStartDemo::execute(al::NerveKeeper* a1)
{
    KoopaDoor* host = (KoopaDoor*)a1->mHost;
    if (!al::isStep(host, 0x32)) return;
    DemoStarter* demoStarter = host->mDemoStarter;
    demoStarter->appear();
    rp::openWipe(30.0f);
}

void KoopaDoorNrvRestart::execute(al::NerveKeeper* a1)
{
    KoopaDoor* host = (KoopaDoor*)a1->mHost;
    if (al::isFirstStep(host)) al::requestCameraReset();
    if (!al::isStep(host, 0xF)) return;
    rp::restartTimeLimit();
    rp::validateSceneInput();
    al::validateClipping(host);
    rp::openWipe(30.0f);
    rp::endBindAndPuppetNull(&host->mPuppet);
    al::setNerve(host, &sKoopaDoorNrvOpen);
}

void KoopaDoorNrvOpen::execute(al::NerveKeeper* a1)
{

}

void KoopaDoorNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f toPlayerWork;
    sead::Vector3f toPlayer;
    KoopaDoor* host = (KoopaDoor*)a1->mHost;
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    toPlayerWork.setSub(*playerTrans, al::getTrans(host));
    toPlayer = toPlayerWork;
    if (al::isNearZero(toPlayer, 1500.0f)) {
        al::tryStartAction(host, "Open");
        al::setNerve(host, &sKoopaDoorNrvOpen);
    }
}
