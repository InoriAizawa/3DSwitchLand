#include "Demo/StartEventFirstStage.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Demo/DemoAnimCamera.hpp"
#include "Demo/StartEvent.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Camera/AnimCameraFrame.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/StartEventFirstStageNrvDemo.hpp"
#include "Library/Nerve/StartEventFirstStageNrvEnd.hpp"
#include "Library/Nerve/StartEventFirstStageNrvStandBy.hpp"
#include "Library/Nerve/TitleSceneNrvDemoEndClose.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementMatrixTR.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

extern s32 data_003F1BD4;
extern s32 data_003F1BD8;

void StartEventFirstStage::init(const al::ActorInitInfo& info)
{
    f32 nearClipDistance;
    f32 farClipDistance;
    s32 stereovisionDistance[2];
    al::initExecutor(this, info, "\203\146\203\202[Movement]" /* デモ[Movement] */);
    mWipe = new al::WipeSimple("\215\225\203\164\203\106\201\133\203\150(\211\272\211\346\226\312)" /* 黒フェード(下画面) */, "WipeFadeBlackD", *info.mLayoutInitInfo, "Demo");
    al::tryGetMatrixTR(&mBaseMtx, info);
    field<f32>(stereovisionDistance, 0x0) = 200.0f;
    al::tryGetArg0((f32*)stereovisionDistance, info);
    nearClipDistance = 50.0f;
    al::tryGetArg1(&nearClipDistance, info);
    farClipDistance = 100000.0f;
    al::tryGetArg2(&farClipDistance, info);
    mCamera = rp::initDemoAnimCamera("StartEventMoveCamera", (const char*)data_003F1BD4, (const char*)data_003F1BD8, &mBaseMtx, field<f32>(stereovisionDistance, 0x0), 0.4f, nearClipDistance, farClipDistance);
    al::initNerve(this, &sStartEventFirstStageNrvStandBy, 0);
    makeActorAppeared();
}

StartEventFirstStage::StartEventFirstStage(const sead::SafeString& name)
    : StartEvent(name)
{
    mWipe = NULL;
    makeIdentity(&mBaseMtx);
}

bool al::tryGetMatrixTR(sead::Matrix34f* mtx, const al::ActorInitInfo& info)
{
    return al::tryGetMatrixTR(mtx, *info.mPlacementInfo);
}

bool StartEventFirstStage::isDrawDemoOnly()
{
    return false;
}

bool StartEventFirstStage::isUseCinemaFrame()
{
    return true;
}

bool StartEventFirstStage::isUpdateDemoOnly()
{
    return false;
}

void StartEventFirstStageNrvEnd::execute(al::NerveKeeper* a1)
{
    StartEventFirstStage* host = (StartEventFirstStage*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::endCamera(host->mCamera);
    host->mWipe->startOpen(-1);
    rp::endPuppet(NULL);
    host->kill();
}

void StartEventFirstStageNrvDemo::execute(al::NerveKeeper* a1)
{
    StartEventFirstStage* host = (StartEventFirstStage*)a1->mHost;
    if (!rp::isEndDemoAnimCamera(host->mCamera)) return;
    al::setNerve(host, &sStartEventFirstStageNrvEnd);
}

void StartEventFirstStageNrvStandBy::execute(al::NerveKeeper* a1)
{
    StartEventFirstStage* host = (StartEventFirstStage*)a1->mHost;
    if (!rp::tryStartPuppet(NULL)) return;
    host->mWipe->startWait();
    al::startCameraWithReset(host->mCamera);
    al::startStageBgm("Stage");
    al::setNerve(host, &sStartEventFirstStageNrvDemo);
}
