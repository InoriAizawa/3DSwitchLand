#include "Sequence/ProductStateKinopioGameOverParts.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoStageStartParam.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/ProductStateKinopioGameOverNrvDestroy.hpp"
#include "Library/Nerve/ProductStateKinopioGameOverNrvLoad.hpp"
#include "Library/Nerve/ProductStateKinopioGameOverNrvPlay.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/KinopioHouseScene.hpp"
#include "Scene/KinopioHouseSceneFunctor.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "Sequence/PlaySessionDemoStage.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateKinopioGameOver.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

extern s32 data_003AE3A0;
extern s32 data_003AE3A4;
extern s32 data_003E2940[];

void rp::nextKinopioGameOver()
{
    getGameDataHolder()->getCurrentFile()->nextKinopioGameOver();
}

const char* rp::getKinopioGameOverStageName(s32 index)
{
    return (const char*)data_003E2940[index];
}

void ProductStateKinopioGameOver::startSceneInit()
{
    al::FunctorBase functor;
    DemoStageStartParam* startParam = mStartParam;
    const char* stageName_ = rp::getKinopioGameOverStageName(rp::getKinopioGameOverIndex());
    startParam->mStageName.copy(stageName_);
    DemoStageStartParam* startParam2 = mStartParam;
    rp::createSceneHeap(startParam2->getStageName());
    al::SceneHeapSetter sceneHeapSetter;
    KinopioHouseScene* scene = new KinopioHouseScene((ProductStageStartParam*)mStartParam);
    mScene = scene;
    s32 v7 = data_003AE3A0;
    s32 v8 = data_003AE3A4;
    field<s32>(&functor, 0x0) = (s32)data_003D5CCC;
    functor.mObject = scene;
    functor.mFunction = v7;
    functor.mFunctionAdjustment = v8;
    unk18 = rp::startSceneInitializeThread(sceneHeapSetter.mHeap, sProductStateKinopioGameOverThreadPriorities[5], functor);
    sead::Heap* prevHeap = sceneHeapSetter.mPrevHeap;
    if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(prevHeap);
}

void ProductStateKinopioGameOver::init()
{
    mStartParam = new DemoStageStartParam();
    initNerve(&sProductStateKinopioGameOverNrvLoad, 0);
}

void ProductStateKinopioGameOver::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sProductStateKinopioGameOverNrvLoad);
}

void rp::killKinopioGameOverScene(ProductStateKinopioGameOver* state)
{
    state->kill();
}

ProductStateKinopioGameOver::ProductStateKinopioGameOver(ProductSequence* productSequence)
{
    mStartParam = NULL;
    mProductSequence = productSequence;
    mScene = NULL;
    unk18 = NULL;
}

s32 rp::getKinopioGameOverIndex()
{
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    s32 kinopioGameOverIndex = (s8)currentFile->mKinopioGameOverIndex;
    s32 index = kinopioGameOverIndex;
    if (kinopioGameOverIndex < 0) {
        index = 0;
    } else if (9 < index) {
        index = 9;
    }
    return index;
}

void ProductStateKinopioGameOverNrvPlay::execute(al::NerveKeeper* a1)
{
    ProductStateKinopioGameOver* host = (ProductStateKinopioGameOver*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        KinopioHouseScene* scene = host->mScene;
        scene->appear();
        host->mProductSequence->mCurrentScene = host->mScene;
    }
    KinopioHouseScene* scene2 = host->mScene;
    scene2->movement();
    rp::requestCaptureByScene(host->mProductSequence, host->mScene);
    if (host->mScene->mIsAlive) return;
    rp::savePlaySessionFigure();
    rp::endKinopioHouse(true);
    rp::nextKinopioGameOver();
    rp::requestCaptureScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateKinopioGameOverNrvDestroy);
}

void ProductStateKinopioGameOverNrvLoad::execute(al::NerveKeeper* a1)
{
    ProductStateKinopioGameOver* host = (ProductStateKinopioGameOver*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        DemoStageStartParam* startParam = host->mStartParam;
        rp::beginDemoStage(startParam->getStageName());
        host->startSceneInit();
    }
    if (!host->unk18->tryWaitDone() || !host->mProductSequence->mWipeHolder->isCloseEnd()) return;
    host->unk18 = NULL;
    host->mProductSequence->mWipeHolder->startOpenAll();
    rp::endDrawCapturedScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateKinopioGameOverNrvPlay);
}

void ProductStateKinopioGameOverNrvDestroy::execute(al::NerveKeeper* a1)
{
    ProductStateKinopioGameOver* host = (ProductStateKinopioGameOver*)a1->mHost;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    ProductSequence* productSequence = host->mProductSequence;
    if (v) {
        productSequence->clearCurrentScene();
        return;
    }
    productSequence->mWipeHolder->tryCloseFadeBlack(-1);
    KinopioHouseScene* scene = host->mScene;
    if (scene) delete scene;
    host->mScene = NULL;
    rp::freeSceneHeap(true);
    host->kill();
}
