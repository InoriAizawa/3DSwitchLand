#include "MapObj/WarpCube.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WarpCubeNrvCoolDown.hpp"
#include "Library/Nerve/WarpCubeNrvIn.hpp"
#include "Library/Nerve/WarpCubeNrvOut.hpp"
#include "Library/Nerve/WarpCubeNrvOutSign.hpp"
#include "Library/Nerve/WarpCubeNrvWait.hpp"
#include "Library/Nerve/WarpCubeNrvWaitArrive.hpp"
#include "Library/Nerve/WarpCubeNrvWarp.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetDamageFloor.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D43D8[];
extern u8 data_003D4440[];
extern u8 data_003D444C[];
extern u8 data_003D4460[];

bool WarpCube::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isOpen = mIsOpen;
    if (isOpen) {
        if (rp::isMsgBindStart(msg)) {
            if (al::isNerve(this, &sWarpCubeNrvWait)) {
                isOpen = true;
                return isOpen;
            }
            if (al::isNerve(this, &sWarpCubeNrvOut) || al::isNerve(this, &sWarpCubeNrvCoolDown)) {
                mCoolTime = 0xA;
                isOpen = false;
                return isOpen;
            }
        }
        if (rp::isMsgBindInit(msg)) {
            mPuppet = rp::startPlayerPuppet(self, other);
            rp::invalidateStageOperation();
            al::onDrawClipping(this);
            WarpCube* destCube2 = mDestCube;
            al::onDrawClipping(destCube2);
            al::setNerve(destCube2, &sWarpCubeNrvWaitArrive);
            al::setNerve(this, &sWarpCubeNrvIn);
            return true;
        }
        isOpen = rp::isMsgBindCancel(msg);
        if (isOpen) {
            WarpCube* destCube = mDestCube;
            if (!destCube->mIsOpen) {
                al::tryStartAction(destCube, "CloseWait");
                al::hideModel(destCube);
            }
            al::setNerve(destCube, &sWarpCubeNrvWait);
            if (!mIsOpen) {
                al::tryStartAction(this, "CloseWait");
                al::hideModel(this);
            }
            al::setNerve(this, &sWarpCubeNrvWait);
            return true;
        }
    }
    return isOpen;
}

void WarpCube::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "WarpCube", NULL);
    al::initNerve(this, &sWarpCubeNrvWait, 0);
    s32 linkNum = al::calcLinkChildNum(info);
    WarpCube* lastCube = this;
    if (al::isObjectName(info, "WarpCubeOutOnly")) mIsOpen = false;
    if (al::isObjectName(info, "WarpCubeOnce")) mIsOnce = true;
    al::tryGetArg0(&mSeType, info);
    rp::trySetShadowLengthByArg(this, info, 1, &mShadowSize, true);
    s32 i = 0;
    mCamera = al::initObjectCamera(this, info, "\203\217\201\133\203\166\203\101\203\105\203\147\203\112\203\201\203\211" /* ワープアウトカメラ */);
    if (linkNum > 0) {
        do {
            void* cube = operator new(0xA0);
            if (cube) {
                new (cube) al::MapObjActor("WarpCube");
                field<s32>(cube, 0x0) = (s32)data_003D43D8;
                field<s32>(cube, 0x60) = 0;
                field<s32>(cube, 0x64) = 0;
                field<s32>(cube, 0x68) = 0;
                field<s32>(cube, 0x4) = (s32)data_003D4440;
                field<s32>(cube, 0x8) = (s32)data_003D444C;
                field<s32>(cube, 0xC) = (s32)data_003D4460;
                copy<3>((u8*)cube + 0x6C, (void*)&sead::Vector3f::zero);
                f32 quatY = flt((s32)data_00430504);
                f32 quatZ = data_00430508;
                f32 quatW = flt((s32)data_0043050C);
                field<f32>(cube, 0x78) = sead::Quatf::unit.x;
                field<f32>(cube, 0x7C) = quatY;
                field<f32>(cube, 0x80) = quatZ;
                field<f32>(cube, 0x84) = quatW;
                f32 zeroY = sead::Vector3f::zero.y;
                f32 zeroZ = sead::Vector3f::zero.z;
                field<f32>(cube, 0x88) = sead::Vector3f::zero.x;
                field<f32>(cube, 0x8C) = zeroY;
                field<f32>(cube, 0x90) = zeroZ;
                field<s32>(cube, 0x94) = 0;
                field<s32>(cube, 0x98) = 0;
                field<u8>(cube, 0x9C) = 1;
                field<u8>(cube, 0x9D) = 0;
            }
            al::initLinksActor((al::LiveActor*)cube, info, i);
            i++;
            lastCube->mDestCube = (WarpCube*)cube;
            lastCube = (WarpCube*)cube;
        } while (i < linkNum);
    }
    lastCube->mDestCube = this;
    if (!mIsOpen) {
        al::tryStartAction(this, "CloseWait");
        al::hideModel(this);
    } else {
        al::tryStartAction(this, "OpenWait");
    }
    makeActorAppeared();
}

void WarpCubeNrvIn::execute(al::NerveKeeper* a1)
{
    ((WarpCube*)a1->mHost)->exeIn();
}

void WarpCubeNrvOut::execute(al::NerveKeeper* a1)
{
    sead::Vector3f velocityWork;
    sead::Vector3f frontWork;
    sead::Vector3f frontVelocity;
    sead::Vector3f upVelocity;
    s32 seName[2];
    sead::Vector3f velocity;
    sead::Vector3f destFront;
    sead::Vector3f upWork;
    sead::SafeString* seNamePtr;
    al::IUseAudioKeeper* audioUser;
    WarpCube* host = (WarpCube*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Open");
        al::tryStartAction(host->mDestCube, "Out");
        rp::startPuppetAction(host->mPuppet, sead::SafeString("JumpWarpPorter"));
        rp::showPuppetModel(host->mPuppet);
        al::calcFrontDirByQuat(&destFront, host->mDestCube);
        upWork.setMul(sead::Vector3f::ey, 45.0f);
        upVelocity = upWork;
        frontWork.setMul(destFront, 7.0f);
        frontVelocity = frontWork;
        velocityWork.setAdd(upVelocity, frontVelocity);
        velocity = velocityWork;
        rp::setPuppetVelocity(host->mPuppet, velocity);
        rp::endPuppetAndNull(&host->mPuppet, &sWarpCubeBindEndParam);
        rp::validateSceneInput();
        al::CameraTicket* camera = host->mDestCube->mCamera;
        if (camera) al::endCamera(camera);
        s32 seType = host->mSeType;
        if (seType == 1) {
            seNamePtr = ((sead::SafeString*)seName);
            new (((sead::SafeString*)seName)) sead::SafeString("SeSyTeresaNg");
            audioUser = (al::IUseAudioKeeper*)(void*)host->mDestCube;
            if (!audioUser) goto L52;
        } else {
            if (seType != 2) goto L54;
            seNamePtr = ((sead::SafeString*)seName);
            new (((sead::SafeString*)seName)) sead::SafeString("SeSyTeresaOk");
            audioUser = (al::IUseAudioKeeper*)(void*)host->mDestCube;
            if (!audioUser) goto L52;
        }
        audioUser = (al::IUseAudioKeeper*)((u8*)audioUser + 0x8);
    L52:;
        al::startSeByName(audioUser, *seNamePtr);
    L54:;
        rp::restartCounterTimeLimit();
    }
    if (!al::isActionEnd(host->mDestCube)) return;
    host->mCoolTime = 0xF;
    al::setNerve(host, &sWarpCubeNrvCoolDown);
}

WarpCube::WarpCube(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPuppet = NULL;
    mDestCube = NULL;
    mCamera = NULL;
    f32 zeroY = sead::Vector3f::zero.y;
    f32 zeroZ = sead::Vector3f::zero.z;
    mShadowSize.x = sead::Vector3f::zero.x;
    mShadowSize.y = zeroY;
    mShadowSize.z = zeroZ;
    f32 quatY = flt((s32)data_00430504);
    f32 quatZ = data_00430508;
    f32 quatW = flt((s32)data_0043050C);
    mPuppetQuat.x = sead::Quatf::unit.x;
    mPuppetQuat.y = quatY;
    mPuppetQuat.z = quatZ;
    mPuppetQuat.w = quatW;
    f32 zeroY2 = sead::Vector3f::zero.y;
    f32 zeroZ2 = sead::Vector3f::zero.z;
    mPuppetTrans.x = sead::Vector3f::zero.x;
    mPuppetTrans.y = zeroY2;
    mPuppetTrans.z = zeroZ2;
    mCoolTime = 0;
    mSeType = 0;
    mIsOpen = true;
    mIsOnce = false;
}

void WarpCubeNrvCoolDown::execute(al::NerveKeeper* a1)
{
    WarpCube* host = (WarpCube*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) {
        if (!host->mIsOpen) {
            al::tryStartAction(host, "Disappear");
        } else {
            al::tryStartAction(host, "OpenWait");
        }
        WarpCube* destCube = host->mDestCube;
        al::tryStartAction(destCube, destCube->mIsOpen ? "OpenWait" : "Disappear");
    }
    s32 coolTime = host->mCoolTime - 1;
    host->mCoolTime = coolTime;
    WarpCube* endedCube = host;
    if (!host->mIsOpen) {
        if (coolTime > 0) return;
        endedCube = (WarpCube*)al::isActionEnd(endedCube);
        if (!endedCube) return;
        if (!host->mIsOpen) al::hideModel(host);
    } else if (coolTime > 0) {
        return;
    }
    WarpCube* destCube2 = host->mDestCube;
    if (!destCube2->mIsOpen) {
        al::tryStartAction(destCube2, "CloseWait");
        al::hideModel(destCube2);
    }
    al::setNerve(destCube2, &sWarpCubeNrvWait);
    al::setNerve(host, &sWarpCubeNrvWait);
    return;
}

void WarpCubeNrvWait::execute(al::NerveKeeper* a1)
{
    WarpCube* host = (WarpCube*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::invalidateDrawClipping(host);
}

void WarpCubeNrvWarp::execute(al::NerveKeeper* a1)
{
    WarpCube* host = (WarpCube*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) {
        sead::Vector3f* destTrans = &al::getTrans(host->mDestCube);
        rp::setPuppetTrans(host->mPuppet, *destTrans);
        sead::Quatf* destQuat = &al::getQuat(host->mDestCube);
        rp::setPuppetQuat(host->mPuppet, *destQuat);
        rp::setPuppetVelocity(host->mPuppet, sead::Vector3f::zero);
        al::CameraTicket* camera = host->mDestCube->mCamera;
        if (!camera) {
            al::requestCameraReset();
        } else {
            al::startCamera(camera);
        }
    }
    s32 cameraFrame = 0;
    al::CameraTicket* camera2 = host->mDestCube->mCamera;
    if (camera2) {
        s32 interpoleFrame = al::getCameraInterpoleFrame(camera2);
        cameraFrame = interpoleFrame < 0 ? 0 : interpoleFrame;
    }
    bool isWarpEnd = al::isGreaterStep(host, cameraFrame);
    if (!isWarpEnd) return;
    al::setNerve(host, &sWarpCubeNrvOutSign);
}

void WarpCubeNrvOutSign::execute(al::NerveKeeper* a1)
{
    WarpCube* host = (WarpCube*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host->mDestCube, "OutSign");
    if (!al::isActionEnd(host->mDestCube)) return;
    al::setNerve(host, &sWarpCubeNrvOut);
}
