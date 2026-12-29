#include "Sequence/ProductStateMysteryBoxLoad.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateMysteryBoxNrvLoadEnd.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "Raw.hpp"
#include "Save/CourseCleared.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Save/MysteryBoxFirstPlay.hpp"
#include "Save/MysteryBoxStart.hpp"
#include "Save/PlaySessionBonus.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/StageScene.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateMysteryBox.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

extern s32 data_003AE4C0;
extern s32 data_003AE4C4;

void ProductStateMysteryBox::exeLoad()
{
    al::FunctorBase functorBase;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        mProductSequence->mWipeHolder->tryStartCloseBox();
        mAudioKeeper->startSeByName("SeSyStageWipeMysteryIn", 0);
        rp::openMysteryBox(mStartParam->calcSerialIndex());
        setCourseCleared(mStartParam->calcSerialIndex());
        MysteryBoxData* mysteryBoxData2 = rp::getMysteryBoxData();
        rp::trySetPlayedMysteryBoxStageType(mysteryBoxData2->mStageType);
        ProductStageStartParam* startParam = mStartParam;
        rp::createSceneHeap(startParam->getStageName());
        al::SceneHeapSetter sceneHeapSetter;
        StageScene* scene = new StageScene(mStartParam);
        mScene = scene;
        s32 v16 = data_003AE4C0;
        s32 v17 = data_003AE4C4;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5A9C;
        functorBase.mFunctionAdjustment = v17;
        functorBase.mObject = scene;
        functorBase.mFunction = v16;
        mInitThread = rp::startSceneInitializeThread(sceneHeapSetter.mHeap, sProductStateMysteryBoxThreadPriorities[5], functorBase);
        sead::Heap* prevHeap = sceneHeapSetter.mPrevHeap;
        if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(prevHeap);
    }
    if (!mInitThread->tryWaitDone() || !mProductSequence->mWipeHolder->isCloseEnd()) return;
    mInitThread = NULL;
    al::setNerve((al::LiveActor*)this, &sProductStateMysteryBoxNrvLoadEnd);
}

void ProductStateMysteryBox::destroyScene()
{
    StageScene* scene = mScene;
    if (!scene) return;
    delete scene;
    mScene = NULL;
    rp::freeSceneHeap(true);
}
