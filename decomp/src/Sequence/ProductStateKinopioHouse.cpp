#include "Sequence/ProductStateKinopioHouseParts.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/WipeBook.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvExit.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvPhotoAlbum.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateKinopioHouseNrvDestroy.hpp"
#include "Library/Nerve/ProductStateKinopioHouseNrvLoad.hpp"
#include "Library/Nerve/ProductStateKinopioHouseNrvLoadEnd.hpp"
#include "Library/Nerve/ProductStateKinopioHouseNrvLoadPhotoAlbum.hpp"
#include "Library/Nerve/ProductStateKinopioHouseNrvPlay.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WipeBookNrvClose.hpp"
#include "Library/Nerve/WipeBookNrvHide.hpp"
#include "Library/Nerve/WipeBookNrvNeverSet.hpp"
#include "Library/Nerve/WipeBookNrvOut.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/ViewportFrameBufferPos.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "Raw.hpp"
#include "Save/CourseCleared.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/PlaySessionBegin.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/KinopioHouseScene.hpp"
#include "Scene/KinopioHouseSceneFunctor.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateKinopioHouse.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sequence/ProductStateTitleNrvTitle.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern s32 data_003AE3D8;
extern s32 data_003AE3DC;

void rp::beginKinopioHousePresent(const char* stageName, s32 serialIndex)
{
    KinopioHousePresentData* kinopioHousePresentData = getGameDataHolder()->getCurrentFile()->getKinopioHousePresent(serialIndex);
    getPlaySession()->begin(stageName, serialIndex, NULL);
    getPlaySession()->mKinopioHousePresent = kinopioHousePresentData;
}

void ProductStateKinopioHouseNrvLoad::execute(al::NerveKeeper* a1)
{
    al::FunctorBase initFunctor;
    s32 courseId[2];
    ProductStateKinopioHouse* host = (ProductStateKinopioHouse*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        s32 serialIndex = host->mStartParam->calcSerialIndex();
        new (courseId) CourseId(serialIndex);
        bool isPresent = ((CourseId*)courseId)->isKinopioHousePresent();
        ProductStageStartParam* startParam = host->mStartParam;
        if (!isPresent) {
            rp::beginPlaySession(startParam->getStageName(), serialIndex);
            rp::setCheckpointIndex(host->mCheckpointIndex);
            setCourseCleared(serialIndex);
        } else {
            rp::beginKinopioHousePresent(startParam->getStageName(), serialIndex);
        }
        ProductStageStartParam* startParam2 = host->mStartParam;
        rp::createSceneHeap(startParam2->getStageName());
        al::SceneHeapSetter sceneHeapSetter;
        KinopioHouseScene* scene = new KinopioHouseScene(host->mStartParam);
        host->mScene = scene;
        s32 v18 = data_003AE3D8;
        s32 v19 = data_003AE3DC;
        field<s32>(&initFunctor, 0x0) = (s32)data_003D5CCC;
        initFunctor.mFunctionAdjustment = v19;
        initFunctor.mObject = scene;
        initFunctor.mFunction = v18;
        host->mInitThread = rp::startSceneInitializeThread(sceneHeapSetter.mHeap, sPhotoAlbumInitThreadPriority, initFunctor);
        sead::Heap* prevHeap = sceneHeapSetter.mPrevHeap;
        if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(prevHeap);
    }
    if (!host->mInitThread->tryWaitDone() || !host->mProductSequence->mWipeHolder->isCloseEnd() || !host->mBookWipe->isOpenEnd()) return;
    host->mInitThread = NULL;
    al::setNerve((al::LiveActor*)host, &sProductStateKinopioHouseNrvLoadEnd);
}

void ProductStateKinopioHouse::init()
{
    mAudioKeeper = al::createAudioKeeper("KinopioHouseState", 4);
    initNerve(&sProductStateKinopioHouseNrvLoad, 0);
}

void ProductStateKinopioHouse::appear()
{
    mIsDead = false;
    mProductSequence->mWipeHolder->tryStartCloseKinopio();
    mAudioKeeper->startSeByName("SeSyStageWipeKinopioIn", 0);
    al::setNerve((al::LiveActor*)this, &sProductStateKinopioHouseNrvLoad);
    mCheckpointIndex = 0;
}

// For the soft reset.
void ProductStateKinopioHouse::reset()
{
    kill();
    mBookWipe->reset();
    mCheckpointIndex = 0;
}

ProductStateKinopioHouse::ProductStateKinopioHouse(ProductSequence* productSequence, ProductStageStartParam* startParam, const al::LayoutInitInfo& info)
{
    mScene = NULL;
    mPhotoAlbumScene = NULL;
    mBookWipe = NULL;
    mInitThread = NULL;
    mNextNerve = NULL;
    mAudioKeeper = NULL;
    mCheckpointIndex = 0;
    mProductSequence = productSequence;
    mStartParam = startParam;
    mBookWipe = new WipeBook("\203\165\203\142\203\116\203\217\203\103\203\166" /* ブックワイプ */, info);
}

void WipeBook::startOpen()
{
    if (al::isNerve((al::LiveActor*)this, &sWipeBookNrvClose) || al::isNerve((al::LiveActor*)this, &sWipeBookNrvNeverSet)) {
        al::startLayoutAnim(mUpperLayout, "Out");
        al::startLayoutAnim(mLowerLayout, "Out");
        al::setNerve((al::LiveActor*)this, &sWipeBookNrvOut);
    }
}

void WipeBook::reset()
{
    al::LayoutActor* upperLayout = mUpperLayout;
    upperLayout->kill();
    al::LayoutActor* lowerLayout = mLowerLayout;
    lowerLayout->kill();
    al::setNerve((al::LiveActor*)this, &sWipeBookNrvHide);
}

bool KinopioHouseScene::isEndToPhotoAlbum()
{
    return al::isNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvPhotoAlbum);
}

bool KinopioHouseScene::isEndToCourseSelect()
{
    return al::isNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvExit);
}

void ProductStateKinopioHouseNrvPlay::execute(al::NerveKeeper* a1)
{
    ProductStateKinopioHouseNrvLoadPhotoAlbum* productStateKinopioHouseNrvLoadPhotoAlbum;
    ProductStateKinopioHouse* host = (ProductStateKinopioHouse*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mAudioKeeper->startSeByName("SeSyWipeKinopioCircleOpen", 0);
        KinopioHouseScene* scene = host->mScene;
        scene->appear();
        host->mProductSequence->mCurrentScene = host->mScene;
    }
    KinopioHouseScene* scene2 = host->mScene;
    scene2->movement();
    rp::requestCaptureByScene(host->mProductSequence, host->mScene);
    if (host->mScene->mIsAlive) return;
    host->mNextNerve = NULL;
    if (host->mScene->isEndToPhotoAlbum()) {
        productStateKinopioHouseNrvLoadPhotoAlbum = &sProductStateKinopioHouseNrvLoadPhotoAlbum;
    } else {
        productStateKinopioHouseNrvLoadPhotoAlbum = (ProductStateKinopioHouseNrvLoadPhotoAlbum*)&sProductStateKinopioHouseNrvEnd;
    }
    host->mNextNerve = productStateKinopioHouseNrvLoadPhotoAlbum;
    rp::savePlaySessionFigure();
    rp::endKinopioHouse(host->mScene->isEndToCourseSelect());
    rp::requestCaptureScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateKinopioHouseNrvDestroy);
}

void ProductStateKinopioHouseNrvLoadEnd::execute(al::NerveKeeper* a1)
{
    ProductStateKinopioHouse* host = (ProductStateKinopioHouse*)a1->mHost;
    rp::drawMiiTextures(this, a1, 0, 0);
    host->mBookWipe->startOpen();
    host->mProductSequence->mWipeHolder->startOpenAll();
    rp::endDrawCapturedScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateKinopioHouseNrvPlay);
}

void ProductStateKinopioHouseNrvDestroy::execute(al::NerveKeeper* a1)
{
    ProductStateKinopioHouse* host = (ProductStateKinopioHouse*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->clearCurrentScene();
        return;
    }
    if (host->mScene->isEndToCourseSelect()) {
        host->mProductSequence->mWipeHolder->tryStartCloseKinopio();
        host->mAudioKeeper->startSeByName("SeSyStageWipeKinopioOut", 0);
    }
    KinopioHouseScene* scene = host->mScene;
    if (scene) delete scene;
    host->mScene = NULL;
    rp::freeSceneHeap(true);
    al::setNerve((al::LiveActor*)host, host->mNextNerve);
    if (host->mNextNerve == &sProductStateKinopioHouseNrvLoadPhotoAlbum) return;
    host->kill();
}

bool WipeBook::isOpenEnd()
{
    bool v2;
    if (al::isNerve((al::LiveActor*)this, &sWipeBookNrvOut) && !al::isLayoutAnimEnd(mUpperLayout)) {
        v2 = al::isLayoutAnimEnd(mLowerLayout);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}
