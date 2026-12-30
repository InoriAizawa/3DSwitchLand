#include "Sequence/ProductStateTitleLoadFirst.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/DualWipe.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nn/NdmResumeScheduler.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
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
#include "Sequence/ProductStateTitleLoad.hpp"
#include "Sequence/ProductStateTitleNrvWipeOpenFirst.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void ProductStateTitle::exeLoadFirst()
{
    al::FunctorBase functorBase;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        mIsFirst = false;
        mProductSequence->mWipeHolder->closeEndFadeBlack();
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
    if (al::isPadHoldA(0) && al::isPadHoldB(0) && al::isPadHoldY(0) && al::isPadHoldY(0)) mIsRemoveAllFile = true;
    if (al::isStep((al::IUseNerve*)this, 1)) mProductSequence->mAudioKeeper->startSeByName("SeSy1st", 0);
    if (al::isStep((al::IUseNerve*)this, 0)) mProductSequence->mWipeHolder->startOpenTitleLogo(0x3C);
    if (!mInitializeThread->tryWaitDone()) return;
    mInitializeThread = NULL;
    rp::endDrawCapturedScreen(mProductSequence);
    nn::ndm::ipcResumeScheduler();
    al::setNerve((al::LiveActor*)this, &sProductStateTitleNrvWipeOpenFirst);
}
