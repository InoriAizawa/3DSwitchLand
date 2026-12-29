#include "Demo/DemoStarterParts.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Demo/DemoCamera.hpp"
#include "Demo/DemoSceneObj.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Demo/DemoStarter.hpp"
#include "Demo/DemoStarterFunctor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeClose.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/WipeSimpleOpen.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/DemoStarterNrvEnd.hpp"
#include "Library/Nerve/DemoStarterNrvPlay.hpp"
#include "Library/Nerve/DemoStarterNrvStart.hpp"
#include "Library/Nerve/DemoStarterNrvWipe.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/ApplicationQuit.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern s32 data_003BA4DC;
extern s32 data_003BA4E0;

void PlayerPuppet::show()
{
    PlayerModelHolder* modelHolder = mPlayer->mModelHolder;
    modelHolder->showModel();
}

void DemoStarter::init(const al::ActorInitInfo& info)
{
    const char* objectName;
    al::FunctorBase functorBase;
    const char* actorName;
    al::initNerve(this, &sDemoStarterNrvStart, 0);
    al::initActorPoseTFSV(this);
    al::initActorSRT(this, info);
    al::initExecutorMapObjMovement(this, info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    s32 v11 = data_003BA4E0;
    functorBase.mFunction = data_003BA4DC;
    functorBase.mFunctionAdjustment = v11;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5AEC;
    functorBase.mObject = this;
    al::listenStageSwitchOnAppear(&((al::IUseStageSwitch&)*this), functorBase);
    if (!al::isPlaced(info)) {
        actorName = mActorName;
    } else {
        objectName = NULL;
        al::tryGetObjectName(&objectName, info);
        actorName = &objectName[11];
    }
    if (!al::isEqualString(actorName, "DemoKoopaLv3Stage")) {
        mDemoObjHolder = rp::createDemoSceneObjHolder(actorName, info, -1, NULL, false);
    } else {
        mDemoObjHolder = rp::createDemoSceneObjHolder(actorName, info, -1, NULL, true);
    }
    const char* demoName = actorName;
    if (al::isEqualString(actorName, "DemoKoopaDownStage")) mIsKoopaDown = true;
    if (al::isEqualString(demoName, "DemoBeforeEndingStage")) mIsStopTimeLimit = false;
    makeActorDead();
}

void DemoStarter::appear()
{
    s32 playerFigure = rp::getPlayerFigure();
    mDemoObjHolder->setPlayerFigure(playerFigure);
    if (mIsStopTimeLimit) rp::stopTimeLimit();
    al::setNerve(this, &sDemoStarterNrvStart);
    al::LiveActor::appear();
}

void DemoSceneObjHolder::setTrans(const sead::Vector3f& trans)
{
    mBaseMtx.m[0][3] = trans.x;
    mBaseMtx.m[1][3] = trans.y;
    mBaseMtx.m[2][3] = trans.z;
    for (s32 i = 0; mActorNum > i; i++) {
        DemoSceneObj* actors = mActors[i];
        if (actors) actors->setBaseMtx(&mBaseMtx);
    }
}

void rp::hidePuppet(PlayerPuppet* puppet)
{
    puppet->hide();
}

DemoStarter::DemoStarter(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mDemoObjHolder = NULL;
    mPuppet = NULL;
    mIsKoopaDown = false;
    mIsStopTimeLimit = true;
}

s32 DemoSceneObjHolder::getCameraFrameMax(s32 index)
{
    DemoCamera* cameraHolder = mCamera;
    if (!cameraHolder) return (s32)cameraHolder;
    return cameraHolder->getCutFrameMax(index);
}

void DemoStarterNrvEnd::execute(al::NerveKeeper* a1)
{
    DemoStarter* host = (DemoStarter*)a1->mHost;
    if (host->mIsStopTimeLimit) rp::restartTimeLimit();
    rp::endDemo(host->mDemoObjHolder);
    host->kill();
}

void DemoStarterNrvWipe::execute(al::NerveKeeper* a1)
{
    DemoStarter* host = (DemoStarter*)a1->mHost;
    if (!al::isGreaterEqualStep(host, 0x41)) return;
    rp::openWipe(40.0f);
    al::setNerve(host, &sDemoStarterNrvEnd);
}

void DemoStarterNrvPlay::execute(al::NerveKeeper* a1)
{
    DemoStarter* host = (DemoStarter*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::hidePuppet(host->mPuppet);
        return;
    }
    if (host->mIsKoopaDown && al::isStep(host, host->mDemoObjHolder->getCameraFrameMax(0) - 0x28)) rp::closeWipe(40.0f);
    if (!host->mDemoObjHolder->isCameraEnd(0)) return;
    host->mPuppet->show();
    al::stopScene(3);
    if (!host->mIsKoopaDown) {
        al::setNerve(host, &sDemoStarterNrvEnd);
        return;
    }
    al::setNerve(host, &sDemoStarterNrvWipe);
}

void DemoStarterNrvStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    DemoStarter* host = (DemoStarter*)a1->mHost;
    if (rp::tryStartPuppet(&host->mPuppet)) {
        vector.x = 0.0f;
        vector.y = -12000.0f;
        vector.z = 0.0f;
        host->mDemoObjHolder->setTrans(vector);
        al::stopScene(3);
        host->mDemoObjHolder->startCut(0);
        al::setNerve(host, &sDemoStarterNrvPlay);
    }
}
