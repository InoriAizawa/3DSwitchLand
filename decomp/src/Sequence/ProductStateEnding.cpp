#include "Sequence/ProductStateEndingParts.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/ProductStateEndingNrvDestroyEndRoll.hpp"
#include "Library/Nerve/ProductStateEndingNrvDestroyLetter.hpp"
#include "Library/Nerve/ProductStateEndingNrvLoadEndRoll.hpp"
#include "Library/Nerve/ProductStateEndingNrvLoadLetter.hpp"
#include "Library/Nerve/ProductStateEndingNrvPlayEndRoll.hpp"
#include "Library/Nerve/ProductStateEndingNrvPlayLetter.hpp"
#include "Library/Nerve/ProductStateEndingNrvSave.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "MapObj/BlockHelp.hpp"
#include "Raw.hpp"
#include "Save/CourseState.hpp"
#include "Save/GameDataFileWrite.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/MysteryBoxSend.hpp"
#include "Save/SaveDataAccess.hpp"
#include "Scene/DemoScene.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateEnding.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

extern s32 data_003AE298;
extern s32 data_003AE29C;

void ProductStateEndingNrvLoadEndRoll::execute(al::NerveKeeper* a1)
{
    al::FunctorBase functorBase;
    const char* stageName;
    ProductStateEnding* host = (ProductStateEnding*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->mWipeHolder->tryCloseFadeWhite(-1);
        if (rp::isLastCastleCleared()) {
            stageName = "DemoEndRollCompleteStage";
        } else {
            stageName = "DemoEndRollStage";
        }
        sead::assignString(host->mDemoStageName, stageName);
        rp::createSceneHeap(NULL);
        al::SceneHeapSetter sceneHeapSetter;
        DemoScene* scene = new DemoScene(host->mDemoStageName);
        host->mDemoScene = scene;
        s32 v11 = data_003AE298;
        s32 v12 = data_003AE29C;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5E3C;
        functorBase.mFunctionAdjustment = v12;
        functorBase.mObject = scene;
        functorBase.mFunction = v11;
        host->mInitThread = rp::startSceneInitializeThread(sceneHeapSetter.mHeap, sProductStateEndingThreadPriorities[5], functorBase);
        sead::Heap* prevHeap = sceneHeapSetter.mPrevHeap;
        if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(prevHeap);
    }
    if (!host->mInitThread->tryWaitDone() || !host->mProductSequence->mWipeHolder->isCloseEnd()) return;
    host->mInitThread = NULL;
    rp::endDrawCapturedScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateEndingNrvPlayEndRoll);
}

void ProductStateEnding::init()
{
    void* p = operator new(0x4C);
    if (p) func_0025590C((sead::FixedSafeString<64>*)p);
    mDemoStageName = (sead::FixedSafeString<64>*)p;
    initNerve(&sProductStateEndingNrvLoadEndRoll, 0);
}

void ProductStateEnding::appear()
{
    mIsDead = false;
    if (mStartParam->isLastWorldLastCourse()) {
        al::setNerve((al::LiveActor*)this, &sProductStateEndingNrvLoadEndRoll);
        return;
    }
    mProductSequence->mWipeHolder->tryCloseFadeBlack(-1);
    sead::assignString(mDemoStageName, "DemoLastLetterStage");
    al::setNerve((al::LiveActor*)this, &sProductStateEndingNrvLoadLetter);
}

void ProductStateEnding::end()
{
    kill();
}

ProductStateEnding::ProductStateEnding(ProductSequence* sequence, ProductStageStartParam* startParam)
{
    mDemoStageName = NULL;
    mDemoScene = NULL;
    mInitThread = NULL;
    mProductSequence = sequence;
    mStartParam = startParam;
}

void ProductStateEndingNrvPlayEndRoll::execute(al::NerveKeeper* a1)
{
    ProductStateEnding* host = (ProductStateEnding*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->mWipeHolder->tryStartOpenCurtain();
        host->mProductSequence->mCurrentScene = host->mDemoScene;
        DemoScene* demoScene = host->mDemoScene;
        demoScene->appear();
    }
    DemoScene* demoScene2 = host->mDemoScene;
    demoScene2->movement();
    if (host->mDemoScene->mIsAlive) return;
    rp::requestCaptureScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateEndingNrvDestroyEndRoll);
}

void ProductStateEndingNrvPlayLetter::execute(al::NerveKeeper* a1)
{
    ProductStateEnding* host = (ProductStateEnding*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->mWipeHolder->tryStartOpenCurtain();
        host->mProductSequence->mCurrentScene = host->mDemoScene;
        DemoScene* demoScene = host->mDemoScene;
        demoScene->appear();
    }
    DemoScene* demoScene2 = host->mDemoScene;
    demoScene2->movement();
    if (host->mDemoScene->mIsAlive) return;
    rp::requestCaptureScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateEndingNrvDestroyLetter);
}

void ProductStateEndingNrvSave::execute(al::NerveKeeper* a1)
{
    const char* endingFlagName;
    ProductStateEnding* host = (ProductStateEnding*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::setCurrentCourseIndex(host->mStartParam->calcSerialIndex());
        if (!host->mStartParam->isLastWorldLastCourse()) {
            rp::setCurrentCourseIndex(rp::getLastCourseIndex());
        } else {
            if (rp::isLastCastleCleared()) {
                endingFlagName = "\203\122\203\223\203\166\203\212\201\133\203\147\203\107\203\223\203\146\203\102\203\223\203\117" /* コンプリートエンディング */;
            } else {
                if (!isGameDataFlagOn("\203\155\201\133\203\175\203\213\203\107\203\223\203\146\203\102\203\223\203\117" /* ノーマルエンディング */)) rp::setCurrentCourseIndex(0);
                endingFlagName = "\203\155\201\133\203\175\203\213\203\107\203\223\203\146\203\102\203\223\203\117" /* ノーマルエンディング */;
            }
            rp::onGameDataFlag(endingFlagName);
        }
        rp::tryOpenChampionship();
        rp::startSaveDataSaveShowCompleted("SaveData_Save");
    }
    if (!rp::updateSaveDataAccess()) return;
    host->kill();
}

void ProductStateEndingNrvDestroyEndRoll::execute(al::NerveKeeper* a1)
{
    ProductStateEnding* host = (ProductStateEnding*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->clearCurrentScene();
        return;
    }
    DemoScene* demoScene = host->mDemoScene;
    if (demoScene) delete demoScene;
    host->mDemoScene = NULL;
    sead::assignString(host->mDemoStageName, (const char*)data_003AE2A0);
    rp::freeSceneHeap(true);
    if (rp::isLuigiUnlocked()) {
        al::setNerve((al::LiveActor*)host, &sProductStateEndingNrvSave);
        return;
    }
    host->mProductSequence->mWipeHolder->closeEndFadeBlack();
    sead::assignString(host->mDemoStageName, "DemoLuigiLetterStage");
    al::setNerve((al::LiveActor*)host, &sProductStateEndingNrvLoadLetter);
}

void ProductStateEndingNrvLoadLetter::execute(al::NerveKeeper* a1)
{
    al::FunctorBase functorBase;
    ProductStateEnding* host = (ProductStateEnding*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::createSceneHeap(NULL);
        al::SceneHeapSetter sceneHeapSetter;
        DemoScene* scene = new DemoScene(host->mDemoStageName);
        host->mDemoScene = scene;
        s32 v6 = data_003AE298;
        s32 v7 = data_003AE29C;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5E3C;
        functorBase.mFunctionAdjustment = v7;
        functorBase.mObject = scene;
        functorBase.mFunction = v6;
        host->mInitThread = rp::startSceneInitializeThread(sceneHeapSetter.mHeap, sProductStateEndingThreadPriorities[5], functorBase);
        sead::Heap* prevHeap = sceneHeapSetter.mPrevHeap;
        if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(prevHeap);
    }
    if (!host->mInitThread->tryWaitDone() || !host->mProductSequence->mWipeHolder->isCloseEnd()) return;
    host->mInitThread = NULL;
    rp::endDrawCapturedScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateEndingNrvPlayLetter);
}

void ProductStateEndingNrvDestroyLetter::execute(al::NerveKeeper* a1)
{
    ProductStateEnding* host = (ProductStateEnding*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->clearCurrentScene();
        return;
    }
    DemoScene* demoScene = host->mDemoScene;
    if (demoScene) delete demoScene;
    host->mDemoScene = NULL;
    sead::assignString(host->mDemoStageName, (const char*)data_003AE2A0);
    rp::freeSceneHeap(true);
    al::setNerve((al::LiveActor*)host, &sProductStateEndingNrvSave);
}
