#include "MapObj/WarpDoor.hpp"

#include "Boss/KoopaCameras.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/GessoUpdateVelocity.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorMultVecPose.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WarpDoorNrvBindStart.hpp"
#include "Library/Nerve/WarpDoorNrvIn.hpp"
#include "Library/Nerve/WarpDoorNrvOut.hpp"
#include "Library/Nerve/WarpDoorNrvWait.hpp"
#include "Library/Nerve/WarpDoorNrvWaitArrive.hpp"
#include "Library/Nerve/WarpDoorNrvWarp.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/WarpDoorChangeKind.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/GhostPlayerRestart.hpp"
#include "Player/GhostPlayerStop.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetItemGetInvalidate.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Player/PuppetSilhouetteShow.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

extern u8 data_003D4470[];
extern u8 data_003D44D8[];
extern u8 data_003D44E4[];
extern u8 data_003D44F8[];

void rp::changePlayerFigureFireByDoor(al::HitSensor* playerSensor)
{
    s32 figure;
    s32 playerSound = field<s32>(playerSensor->mParentActor, 0x80);
    vcall<void>(playerSound, 0x28, 1);
    figure = 2;
    ((PlayerFigureStatus*)field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40))->changeByItem(figure);
}

void rp::changePlayerFigureRaccoonDogByDoor(al::HitSensor* playerSensor)
{
    s32 figure;
    s32 playerSound = field<s32>(playerSensor->mParentActor, 0x80);
    vcall<void>(playerSound, 0x28, 1);
    figure = 3;
    ((PlayerFigureStatus*)field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40))->changeByItem(figure);
}

bool WarpDoor::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (al::isMsgPlayerWallTouch(msg)) {
        mWallTouchFrame = 3;
    } else if (!rp::isMsgBindStart(msg) || !mExitDoor || mWallTouchFrame <= 0 || !rp::isPlayerOnGround() || !al::isNerve(this, &sWarpDoorNrvWait)) {
        if (!rp::isMsgBindInit(msg)) {
            isReceived = rp::isMsgBindCancel(msg);
            if (isReceived) {
                WarpDoor* exitDoor = mExitDoor;
                al::CameraTicket* exitCamera = exitDoor->mExitCamera;
                if (exitCamera) al::endCamera(exitCamera);
                al::setNerve(exitDoor, &sWarpDoorNrvWait);
                if (exitDoor->mIsHiddenUntilUsed) {
                    al::startHitReactionDisappear(exitDoor);
                    exitDoor->makeActorDead();
                }
                PlayerBindPuppet* puppet = mPuppet;
                if (puppet) rp::validatePuppetItemGet(puppet);
                al::setNerve(this, &sWarpDoorNrvWait);
                return true;
            }
        } else {
            mPlayerSensor = other;
            mPuppet = rp::startPlayerPuppet(self, other);
            rp::invalidateStageOperation();
            al::onDrawClipping(this);
            WarpDoor* exitDoor2 = mExitDoor;
            if (exitDoor2->mIsHiddenUntilUsed) exitDoor2->makeActorAppeared();
            al::onDrawClipping(exitDoor2);
            al::setNerve(exitDoor2, &sWarpDoorNrvWaitArrive);
            al::setNerve(this, &sWarpDoorNrvBindStart);
            isReceived = true;
        }
        return isReceived;
    }
    return true;
}

void WarpDoor::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    if (al::isObjectName(info, "ChangeDoorFire")) mChangeKind = cWarpDoorChangeKind_Fire;
    if (al::isObjectName(info, "ChangeDoorRaccoonDog")) mChangeKind = cWarpDoorChangeKind_RaccoonDog;
    sead::Vector3f* actorTrans = &al::getTrans(this);
    mInitTrans.x = actorTrans->x;
    mInitTrans.y = actorTrans->y;
    mInitTrans.z = actorTrans->z;
    mExitCamera = al::initObjectCamera(this, info, "\217\157\214\373\203\112\203\201\203\211" /* 出口カメラ */);
    WarpDoor* prevDoor = this;
    s32 linkNum = al::calcLinkChildNum(info);
    if (mChangeKind == cWarpDoorChangeKind_None) {
        s32 i = 0;
        if (linkNum > 0) {
            do {
                void* exitDoor = operator new(0xB0);
                if (exitDoor) {
                    new (exitDoor) al::MapObjActor(al::getLinksActorObjectName(info, i));
                    field<s32>(exitDoor, 0x60) = 0;
                    field<s32>(exitDoor, 0x64) = 0;
                    field<s32>(exitDoor, 0x68) = 0;
                    field<s32>(exitDoor, 0x6C) = 0;
                    field<s32>(exitDoor, 0x0) = (s32)data_003D4470;
                    field<s32>(exitDoor, 0x4) = (s32)data_003D44D8;
                    field<s32>(exitDoor, 0x8) = (s32)data_003D44E4;
                    field<s32>(exitDoor, 0xC) = (s32)data_003D44F8;
                    f32 unitY = flt((s32)data_00430504);
                    f32 unitZ = data_00430508;
                    f32 unitW = flt((s32)data_0043050C);
                    field<f32>(exitDoor, 0x70) = sead::Quatf::unit.x;
                    field<f32>(exitDoor, 0x74) = unitY;
                    field<f32>(exitDoor, 0x78) = unitZ;
                    field<f32>(exitDoor, 0x7C) = unitW;
                    copy<3>((u8*)exitDoor + 0x80, (void*)&sead::Vector3f::zero);
                    copy<3>((u8*)exitDoor + 0x8C, (void*)&sead::Vector3f::zero);
                    s32 zeroX = bits(sead::Vector3f::zero.x);
                    s32 zeroY = bits(sead::Vector3f::zero.y);
                    s32 zeroZ = bits(sead::Vector3f::zero.z);
                    field<s32>(exitDoor, 0xA4) = 0;
                    field<s32>(exitDoor, 0xA0) = zeroZ;
                    field<s32>(exitDoor, 0xA8) = 0;
                    field<s32>(exitDoor, 0x98) = zeroX;
                    field<s32>(exitDoor, 0x9C) = zeroY;
                    field<u8>(exitDoor, 0xAC) = 0;
                }
                al::initLinksActor((al::LiveActor*)exitDoor, info, i);
                i++;
                prevDoor->mExitDoor = (WarpDoor*)exitDoor;
                prevDoor = (WarpDoor*)exitDoor;
            } while (i < linkNum);
        }
    }
    prevDoor->mExitDoor = this;
    al::tryGetArg0(&mIsHiddenUntilUsed, info);
    al::initNerve(this, &sWarpDoorNrvWait, 0);
    if (!mIsHiddenUntilUsed) {
        makeActorAppeared();
        return;
    }
    makeActorDead();
}

void WarpDoor::control()
{
    s32 wallTouchFrame = mWallTouchFrame;
    if (wallTouchFrame > 0) mWallTouchFrame = wallTouchFrame - 1;
}

void WarpDoorNrvBindStart::execute(al::NerveKeeper* a1)
{
    sead::Quatf puppetQuat;
    sead::Quatf backQuat;
    sead::Vector3f frontOffset;
    sead::Vector3f puppetTrans;
    WarpDoor* host = (WarpDoor*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::stopTimeLimitCounter();
        rp::breakPlayerBoomerang();
        rp::setPuppetVelocity(host->mPuppet, sead::Vector3f::zero);
        sead::Vector3f* startTrans = &rp::getPuppetTrans(host->mPuppet);
        host->mPuppetStartTrans.x = startTrans->x;
        host->mPuppetStartTrans.y = startTrans->y;
        host->mPuppetStartTrans.z = startTrans->z;
        rp::hidePuppetSilhouette(host->mPuppet);
        rp::startPuppetAction(host->mPuppet, sead::SafeString("Wait"));
        rp::calcPuppetQuat(&host->mPuppetStartQuat, host->mPuppet);
        frontOffset.x = 0.0f;
        frontOffset.y = 0.0f;
        frontOffset.z = 75.0f;
        al::multVecPose(&host->mFrontPos, host, frontOffset);
    }
    al::lerpVec(&puppetTrans, host->mPuppetStartTrans, host->mFrontPos, al::calcNerveJumpRate(host, 6));
    rp::setPuppetTrans(host->mPuppet, puppetTrans);
    al::rotateQuatYDirDegree(&backQuat, al::getQuat(host), 180.0f);
    al::slerpQuat(&puppetQuat, host->mPuppetStartQuat, backQuat, al::calcNerveJumpRate(host, 6));
    rp::setPuppetQuat(host->mPuppet, puppetQuat);
    if (al::isGreaterStep(host, 6)) al::setNerve(host, &sWarpDoorNrvIn);
}

void WarpDoorNrvWarp::execute(al::NerveKeeper* a1)
{
    sead::Vector3f exitTrans;
    WarpDoor* host = (WarpDoor*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::showPuppetModel(host->mPuppet);
        sead::Quatf* exitQuat = &al::getQuat(host->mExitDoor);
        rp::setPuppetQuat(host->mPuppet, *exitQuat);
        al::calcTransOffsetFront(&exitTrans, host->mExitDoor, 170.0f);
        rp::invalidatePuppetItemGet(host->mPuppet);
        rp::setPuppetTrans(host->mPuppet, exitTrans);
        rp::startPuppetAction(host->mPuppet, sead::SafeString("DoorOut"));
        rp::setPuppetAnimRate(host->mPuppet, 0.0f);
        WarpDoorChangeKind changeKind = host->mChangeKind;
        if (changeKind == cWarpDoorChangeKind_Fire) {
            rp::changePlayerFigureFireByDoor(host->mPlayerSensor);
            al::startHitReaction(host, "\225\317\220\147" /* 変身 */);
        } else if (changeKind == cWarpDoorChangeKind_RaccoonDog) {
            rp::changePlayerFigureRaccoonDogByDoor(host->mPlayerSensor);
            al::startHitReaction(host, "\225\317\220\147" /* 変身 */);
        }
        al::CameraTicket* exitCamera = host->mExitDoor->mExitCamera;
        if (!exitCamera) {
            al::requestCameraReset();
        } else {
            al::startCamera(exitCamera);
        }
    }
    if (!al::isGreaterStep(host, 5)) return;
    al::setNerve(host, &sWarpDoorNrvOut);
}

WarpDoor::WarpDoor(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPuppet = NULL;
    mExitDoor = NULL;
    mExitCamera = NULL;
    mPlayerSensor = NULL;
    f32 unitY = flt((s32)data_00430504);
    f32 unitZ = data_00430508;
    f32 unitW = flt((s32)data_0043050C);
    mPuppetStartQuat.x = sead::Quatf::unit.x;
    mPuppetStartQuat.y = unitY;
    mPuppetStartQuat.z = unitZ;
    mPuppetStartQuat.w = unitW;
    mPuppetStartTrans = *&sead::Vector3f::zero;
    mInitTrans = *&sead::Vector3f::zero;
    f32 zeroY = sead::Vector3f::zero.y;
    f32 zeroZ = sead::Vector3f::zero.z;
    mFrontPos.x = sead::Vector3f::zero.x;
    mFrontPos.y = zeroY;
    mFrontPos.z = zeroZ;
    mWallTouchFrame = 0;
    mChangeKind = cWarpDoorChangeKind_None;
    mIsHiddenUntilUsed = false;
}

void WarpDoorNrvIn::execute(al::NerveKeeper* a1)
{
    WarpDoor* host = (WarpDoor*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::stopGhostPlayer(0);
        al::tryStartAction(host, "In");
        rp::startPuppetAction(host->mPuppet, sead::SafeString("DoorIn"));
    }
    if (!rp::isPuppetActionEnd(host->mPuppet)) return;
    rp::hidePuppetModel(host->mPuppet);
    al::stopScene(3);
    al::setNerve(host, &sWarpDoorNrvWarp);
}

void WarpDoorNrvOut::execute(al::NerveKeeper* a1)
{
    WarpDoor* host = (WarpDoor*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::setPuppetAnimRate(host->mPuppet, 1.0f);
        al::tryStartAction(host->mExitDoor, "Out");
    }
    if (!rp::isPuppetActionEnd(host->mPuppet)) return;
    rp::restartCounterTimeLimit();
    rp::showPuppetSilhouette(host->mPuppet);
    rp::validatePuppetItemGet(host->mPuppet);
    rp::endBindAndPuppetNull(&host->mPuppet);
    rp::validateSceneInput();
    WarpDoor* exitDoor = host->mExitDoor;
    al::CameraTicket* exitCamera = exitDoor->mExitCamera;
    if (exitCamera) al::endCamera(exitCamera);
    al::setNerve(exitDoor, &sWarpDoorNrvWait);
    if (exitDoor->mIsHiddenUntilUsed) {
        al::startHitReactionDisappear(exitDoor);
        exitDoor->makeActorDead();
    }
    al::setNerve(host, &sWarpDoorNrvWait);
    rp::restartGhostPlayer(0xF);
}

void WarpDoorNrvWait::execute(al::NerveKeeper* a1)
{
    WarpDoor* host = (WarpDoor*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::invalidateDrawClipping(host);
    al::tryStartAction(host, "Wait");
}
