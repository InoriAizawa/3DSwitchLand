#include "Sequence/ProductStateCourseSelectExeLoadDemo.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/StageClearInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvPlayDemo.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "Raw.hpp"
#include "Scene/DemoScene.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Sequence/ProductStateEndingParts.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void ProductStateCourseSelect::exeLoadDemo()
{
    al::FunctorBase functorBase;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        sead::assignString(mDemoStageName, "DemoLuigiRescueStage");
        rp::createSceneHeap(NULL);
        al::SceneHeapSetter sceneHeapSetter;
        DemoScene* p2 = new DemoScene(mDemoStageName);
        mDemoScene = p2;
        s32 v8 = data_003AE18C;
        s32 v9 = data_003AE190;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5E3C;
        functorBase.mFunctionAdjustment = v9;
        functorBase.mObject = p2;
        functorBase.mFunction = v8;
        mInitThread = rp::startSceneInitializeThread(sceneHeapSetter.mHeap, sProductStateCourseSelectThreadPriorities[5], functorBase);
        sead::Heap* prevHeap = sceneHeapSetter.mPrevHeap;
        if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(prevHeap);
        mStageClearInfo->start();
    }
    if (!mInitThread->tryWaitDone() || !mStageClearInfo->isCountEnd()) return;
    mInitThread = NULL;
    mStageClearInfo->end();
    rp::endDrawCapturedScreen(mProductSequence);
    al::setNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvPlayDemo);
}
