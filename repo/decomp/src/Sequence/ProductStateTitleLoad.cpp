#include "Sequence/ProductStateTitleLoad.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "Raw.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/TitleScene.hpp"
#include "Scene/TitleSceneFunctor.hpp"
#include "Sequence/PlaySessionDemoStage.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sequence/ProductStateTitle.hpp"
#include "Sequence/ProductStateTitleNrvWipeOpen.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void ProductStateTitle::exeLoad()
{
    al::FunctorBase functorBase;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        mProductSequence->mWipeHolder->tryCloseFadeBlack(0xA);
        rp::setInTitle(true);
        rp::createSceneHeap(NULL);
        al::SceneHeapSetter sceneHeapSetter;
        TitleScene* p2 = new TitleScene(mProductSequence->mWipeHolder);
        mTitleScene = p2;
        s32 v9 = data_003AE75C;
        s32 v10 = data_003AE760;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5ABC;
        functorBase.mFunctionAdjustment = v10;
        functorBase.mObject = p2;
        functorBase.mFunction = v9;
        mInitializeThread = rp::startSceneInitializeThread(sceneHeapSetter.mHeap, sTitleSceneInitPriority, functorBase);
        rp::beginDemoStage("TitleStage");
        sead::Heap* prevHeap = sceneHeapSetter.mPrevHeap;
        if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(prevHeap);
        mIsRemoveAllFile = false;
    }
    if (!mInitializeThread->tryWaitDone() || !mProductSequence->mWipeHolder->isCloseEnd()) return;
    mInitializeThread = NULL;
    mProductSequence->mWipeHolder->startOpenTitleLogo(0xF);
    rp::endDrawCapturedScreen(mProductSequence);
    al::setNerve((al::LiveActor*)this, &sProductStateTitleNrvWipeOpen);
}

void ProductStateTitle::destroyScene()
{
    TitleScene* titleScene = mTitleScene;
    if (!titleScene) return;
    delete titleScene;
    mTitleScene = NULL;
    rp::freeSceneHeap(true);
    rp::setInTitle(false);
}
