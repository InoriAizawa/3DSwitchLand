#include "Library/Nerve/ProductStateKinopioHouseNrvLoadPhotoAlbum.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeBook.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateKinopioHouseNrvPlayPhotoAlbum.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WipeBookNrvIn.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "Raw.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Scene/PhotoAlbumSceneFunctor.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/ProductStateKinopioHouse.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

extern s32 data_003AE3E0;
extern s32 data_003AE3E4;

void WipeBook::startIn()
{
    al::startLayoutAnim(mUpperLayout, "In");
    al::LayoutActor* upperLayout = mUpperLayout;
    upperLayout->appear();
    al::startLayoutAnim(mLowerLayout, "In");
    al::LayoutActor* lowerLayout = mLowerLayout;
    lowerLayout->appear();
    mAudioKeeper->startSeByName("SeOjPhotoAlbumSlide", 0);
    al::setNerve((al::LiveActor*)this, &sWipeBookNrvIn);
}

void ProductStateKinopioHouseNrvLoadPhotoAlbum::execute(al::NerveKeeper* a1)
{
    al::FunctorBase functor;
    ProductStateKinopioHouse* host = (ProductStateKinopioHouse*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mBookWipe->startIn();
        rp::createSceneHeap("\216\312\220\136\203\101\203\213\203\157\203\200\203\126\201\133\203\223" /* 写真アルバムシーン */);
        al::SceneHeapSetter sceneHeapSetter;
        PhotoAlbumScene* scene = new PhotoAlbumScene();
        host->mPhotoAlbumScene = scene;
        s32 functorMember = data_003AE3E0;
        s32 functorAdjust = data_003AE3E4;
        field<s32>(&functor, 0x0) = (s32)data_003D5C3C;
        functor.mFunctionAdjustment = functorAdjust;
        functor.mObject = scene;
        functor.mFunction = functorMember;
        host->mInitThread = rp::startSceneInitializeThread(sceneHeapSetter.mHeap, sPhotoAlbumInitThreadPriority, functor);
        sead::Heap* prevHeap = sceneHeapSetter.mPrevHeap;
        if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(prevHeap);
    }
    if (!host->mInitThread->tryWaitDone() || !host->mBookWipe->isInEnd()) return;
    host->mInitThread = NULL;
    rp::endDrawCapturedScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateKinopioHouseNrvPlayPhotoAlbum);
}

bool WipeBook::isInEnd()
{
    bool isEnd;
    if (al::isNerve((al::LiveActor*)this, &sWipeBookNrvIn) && !al::isLayoutAnimEnd(mUpperLayout)) {
        isEnd = al::isLayoutAnimEnd(mLowerLayout);
        if (!isEnd) return isEnd;
    }
    isEnd = true;
    return isEnd;
}
