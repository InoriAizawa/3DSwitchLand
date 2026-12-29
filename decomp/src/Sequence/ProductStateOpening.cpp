#include "Sequence/ProductStateOpeningParts.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/ProductStateOpeningNrvDestroy.hpp"
#include "Library/Nerve/ProductStateOpeningNrvLoad.hpp"
#include "Library/Nerve/ProductStateOpeningNrvLoadSound.hpp"
#include "Library/Nerve/ProductStateOpeningNrvPlay.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sound/SoundHeapLevelUtil.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "Raw.hpp"
#include "Scene/DemoScene.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateEndingParts.hpp"
#include "Sequence/ProductStateOpening.hpp"
#include "Sequence/ProductStateOpeningDestroyDemoScene.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

extern s32 data_003AE5B4;
extern s32 data_003AE5B8;
extern s32 data_003AE5BC;
extern s32 data_003AE5C0;

void ProductStateOpening::init()
{
    al::FunctorBase functorBase;
    void* stageName = operator new(0x4C);
    if (stageName) func_0025590C((sead::FixedSafeString<64>*)stageName);
    mDemoStageName = (sead::FixedSafeString<64>*)stageName;
    void* thread = operator new(16);
    if (!thread) {
        mSoundLoadThread = (al::AsyncFunctorThread*)thread;
    } else {
        s32 v4 = data_003AE5B8;
        functorBase.mFunction = data_003AE5B4;
        functorBase.mFunctionAdjustment = v4;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5D4C;
        functorBase.mObject = this;
        new (thread) al::AsyncFunctorThread("\203\111\201\133\203\166\203\152\203\223\203\117\227\160\203\124\203\105\203\223\203\150\223\307\202\335\215\236\202\335\203\130\203\214\203\142\203\150" /* オープニング用サウンド読み込みスレッド */, functorBase, sProductStateOpeningThreadPriorities[5]);
        mSoundLoadThread = (al::AsyncFunctorThread*)thread;
    }
    initNerve(&sProductStateOpeningNrvLoadSound, 0);
}

void ProductStateOpening::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sProductStateOpeningNrvLoadSound);
}

void ProductStateOpening::end()
{
    al::tryPopSoundHeapLevel("\203\111\201\133\203\166\203\152\203\223\203\117" /* オープニング */);
    kill();
}

ProductStateOpening::ProductStateOpening(ProductSequence* sequence)
{
    mDemoStageName = NULL;
    mProductSequence = sequence;
    mDemoScene = NULL;
    mInitThread = NULL;
    mSoundLoadThread = NULL;
}

void ProductStateOpeningNrvPlay::execute(al::NerveKeeper* a1)
{
    ProductStateOpening* host = (ProductStateOpening*)a1->mHost;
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
    al::setNerve((al::LiveActor*)host, &sProductStateOpeningNrvDestroy);
}

void ProductStateOpeningNrvLoad::execute(al::NerveKeeper* a1)
{
    al::FunctorBase functorBase;
    ProductStateOpening* host = (ProductStateOpening*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        sead::assignString(host->mDemoStageName, "DemoOpeningStage");
        rp::createSceneHeap(NULL);
        al::SceneHeapSetter sceneHeapSetter;
        DemoScene* scene = new DemoScene(host->mDemoStageName);
        host->mDemoScene = scene;
        s32 v8 = data_003AE5BC;
        s32 v9 = data_003AE5C0;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5E3C;
        functorBase.mFunctionAdjustment = v9;
        functorBase.mObject = scene;
        functorBase.mFunction = v8;
        host->mInitThread = rp::startSceneInitializeThread(sceneHeapSetter.mHeap, sProductStateOpeningThreadPriorities[5], functorBase);
        sead::Heap* prevHeap = sceneHeapSetter.mPrevHeap;
        if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(prevHeap);
    }
    if (!host->mInitThread->tryWaitDone() || !host->mProductSequence->mWipeHolder->isCloseEnd()) return;
    host->mInitThread = NULL;
    rp::endDrawCapturedScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateOpeningNrvPlay);
}

void ProductStateOpeningNrvLoadSound::execute(al::NerveKeeper* a1)
{
    ProductStateOpening* host = (ProductStateOpening*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->mWipeHolder->tryCloseFadeBlack(-1);
        al::pushSoundHeapLevel("\203\111\201\133\203\166\203\152\203\223\203\117" /* オープニング */);
        host->mSoundLoadThread->start();
    }
    if (!host->mSoundLoadThread->mIsDone) return;
    al::setNerve((al::LiveActor*)host, &sProductStateOpeningNrvLoad);
}

void ProductStateOpeningNrvDestroy::execute(al::NerveKeeper* a1)
{
    ProductStateOpening* host = (ProductStateOpening*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->clearCurrentScene();
        return;
    }
    DemoScene* demoScene = host->mDemoScene;
    if (demoScene) delete demoScene;
    host->mDemoScene = NULL;
    sead::assignString(host->mDemoStageName, (const char*)data_003AE5C4);
    rp::freeSceneHeap(true);
    host->kill();
}
