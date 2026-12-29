#include "Library/Nerve/ProductStateCourseSelectNrvLoadWorldDemo.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvPlayWorldDemo.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "Raw.hpp"
#include "Scene/DemoScene.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Sequence/ProductStateCourseSelectExeLoadDemo.hpp"
#include "Sequence/ProductStateEndingParts.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void ProductStateCourseSelectNrvLoadWorldDemo::execute(al::NerveKeeper* a1)
{
    al::FunctorBase initFunctor;
    ProductStateCourseSelect* host = (ProductStateCourseSelect*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->mWipeHolder->tryCloseFadeWhite(0x19);
        rp::createSceneHeap(NULL);
        al::SceneHeapSetter sceneHeapSetter;
        DemoScene* demoScene_ = new DemoScene(host->mDemoStageName);
        host->mDemoScene = demoScene_;
        s32 initFunction = data_003AE18C;
        s32 initFunctionAdjustment = data_003AE190;
        field<s32>(&initFunctor, 0x0) = (s32)data_003D5E3C;
        initFunctor.mFunctionAdjustment = initFunctionAdjustment;
        initFunctor.mObject = demoScene_;
        initFunctor.mFunction = initFunction;
        host->mInitThread = rp::startSceneInitializeThread(sceneHeapSetter.mHeap, sProductStateCourseSelectThreadPriorities[5], initFunctor);
        sead::Heap* prevHeap = sceneHeapSetter.mPrevHeap;
        if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(prevHeap);
    }
    if (!host->mInitThread->tryWaitDone() || !host->mProductSequence->mWipeHolder->isCloseEnd()) return;
    host->mInitThread = NULL;
    rp::endDrawCapturedScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateCourseSelectNrvPlayWorldDemo);
}
