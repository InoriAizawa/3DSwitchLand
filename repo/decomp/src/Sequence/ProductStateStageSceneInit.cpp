#include "Sequence/ProductStateStageSceneInit.hpp"

#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/TitleLogo.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/ResourceFind.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sound/SoundHeapLevelUtil.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/StageScene.hpp"
#include "Sequence/LastWorldSecondHalf.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sequence/PlaySessionPowerUp.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateStage.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern s32 data_003AE62C;
extern s32 data_003AE630;

void WipeHolder::startOpenTitleLogo(s32 step)
{
    mTitleLogo->startBegin();
    mWipeCurtain->closeEnd();
    mFadeBlack->tryStartOpen(step);
}

void DualWipe::tryStartOpen(s32 step)
{
    mUpperWipe->tryStartOpen(step);
    mLowerWipe->tryStartOpen(step);
}

bool WipeHolder::isActiveFadeBlack()
{
    return mFadeBlack->isActive();
}

bool DualWipe::isActive()
{
    bool isAlive;
    if (!mUpperWipe->mIsAlive) {
        isAlive = mLowerWipe->mIsAlive;
        if (!isAlive) return isAlive;
    }
    isAlive = true;
    return isAlive;
}

void rp::requestCaptureScreen(ProductSequence* productSequence)
{
    if (productSequence->mSoftResetCounter > 0) return;
    productSequence->mScreenCaptureExecutor->requestCapture(false);
}

bool WipeHolder::isCloseEnd()
{
    if ((mFadeBlack->isActive() && !mFadeBlack->isCloseEnd()) || (mFadeWhite->isActive() && !mFadeWhite->isCloseEnd()) || (mWipeRing->isActive() && !mWipeRing->isCloseEnd()) || (mWipeKinopio->isActive() && !mWipeKinopio->isCloseEnd()) || (mWipeBox->isActive() && !mWipeBox->isCloseEnd()) || (mWipeSpecialDokan->isActive() && !mWipeSpecialDokan->isCloseEnd()) || (mWipeCurtain->isActive() && !mWipeCurtain->isCloseEnd())) return false;
    return true;
}

void rp::setInTitle(bool isInTitle)
{
    getGameDataHolder()->mCommonData->mIsInTitle = isInTitle;
}

al::InitializeThread* rp::startSceneInitializeThread(sead::Heap* heap, s32 priority, const al::FunctorBase& functor)
{
    al::InitializeThread* thread = new al::InitializeThread("\203\126\201\133\203\223\217\211\212\372\211\273\203\130\203\214\203\142\203\150" /* シーン初期化スレッド */, functor, heap, priority, 0x8000);
    (thread)->start();
    return thread;
}

void rp::createSceneHeap(const char* stageName)
{
    s32 savedHeap;
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    sead::Heap* sequenceHeap = systemKit->mMemorySystem->mSequenceHeap;
    if (!sequenceHeap) {
        savedHeap = 1;
    } else {
        savedHeap = (s32)sHeapMgr->setCurrentHeap(sequenceHeap);
    }
    if (alProjectInterface::getSystemKit()->mMemorySystem->createSceneHeap(stageName)) {
        al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
        al::addResourceCategory("\203\126\201\133\203\223" /* シーン */, 128, systemKit2->mMemorySystem->mSceneResourceHeap);
        al::setCurrentCategoryName("\203\126\201\133\203\223" /* シーン */);
        al::clearFileLoaderEntries();
    }
    al::tryPushSoundHeapLevel("\203\126\201\133\203\223" /* シーン */);
    sead::Heap* prevHeap = (sead::Heap*)savedHeap;
    if (savedHeap != 1) sHeapMgr->setCurrentHeap(prevHeap);
}

void ProductStageStartParam::setWorldAndCourse(s32 worldIndex, s32 courseIndex)
{
    mWorldIndex = worldIndex;
    mCourseIndex = courseIndex;
    mScenario = rp::getCourseList()->getScenario(mWorldIndex, mCourseIndex);
}

void WipeHolder::tryCloseFadeBlack(s32 step)
{
    if (mFadeSoftReset->isActive() || isAnyActive()) return;
    mFadeBlack->tryStartClose(step);
}

void rp::savePlaySessionFigure()
{
    rp::setPlaySessionFigure(rp::getPlayerFigure());
}

bool ProductStageStartParam::isLastWorldLastCourse()
{
    s32 isLastCourse;
    if (isLastWorldSecondHalf(mWorldIndex)) {
        s32 worldIndex = mWorldIndex;
        s32 courseNum = rp::getCourseList()->getCourseNum(worldIndex);
        if (courseNum - 1 <= mCourseIndex) {
            isLastCourse = 1;
            return isLastCourse;
        }
    }
    isLastCourse = 0;
    return isLastCourse;
}

void rp::freeSceneHeap(bool isFreeSceneResource)
{
    if (isFreeSceneResource) {
        al::removeResourceCategory("\203\126\201\133\203\223" /* シーン */);
        al::popSoundHeapLevel("\203\126\201\133\203\223" /* シーン */);
        al::tryPopSoundHeapLevel("\203\122\201\133\203\130\203\132\203\214\203\116\203\147" /* コースセレクト */);
    }
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mMemorySystem->freeSceneHeap(isFreeSceneResource);
}

void rp::saveGameOver()
{
    GameDataFile* gameDataFile = getGameDataHolder()->getCurrentFile();
    PlaySession* playSession = getPlaySession();
    gameDataFile->setCoinNum(0);
    gameDataFile->resetPlayerLeft();
    gameDataFile->resetPowerUp();
    gameDataFile->mStockItem = 0;
    gameDataFile->addTotalCoin();
    gameDataFile->refillKinopioHousePresents();
    playSession->mDemoStageName = NULL;
}

void rp::endDrawCapturedScreen(ProductSequence* sequence)
{
    if (sequence->mSoftResetCounter <= 0) {
        al::ScreenCaptureExecutor* screenCaptureExecutor = sequence->mScreenCaptureExecutor;
        screenCaptureExecutor->mIsDrawUpperMain = false;
        screenCaptureExecutor->mIsDrawUpperSub = false;
        screenCaptureExecutor->mIsDrawLower = false;
    }
}

void ProductStateStage::startSceneInit(ProductStageStartParam* startParam)
{
    al::FunctorBase functor;
    rp::createSceneHeap(startParam->getStageName());
    al::SceneHeapSetter sceneHeapSetter;
    StageScene* scene = new StageScene(startParam);
    mStageScene = scene;
    s32 v5 = data_003AE62C;
    s32 v6 = data_003AE630;
    field<s32>(&functor, 0x0) = (s32)data_003D5A9C;
    functor.mFunctionAdjustment = v6;
    functor.mObject = scene;
    functor.mFunction = v5;
    mInitializeThread = rp::startSceneInitializeThread(sceneHeapSetter.mHeap, sStageSceneInitPriority, functor);
    sead::Heap* prevHeap = sceneHeapSetter.mPrevHeap;
    if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(prevHeap);
}
