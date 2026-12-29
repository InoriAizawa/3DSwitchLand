#include "Sequence/CourseSelectStateStartFunction.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Camera/CameraTicketInit.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Memory/CourseSelectResourceHeap.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvDemoExit.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvSave.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvStretchPath.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nn/JpegError.hpp"
#include "Library/Nn/JpegExif.hpp"
#include "Library/Nn/JpegMpoDecoderTag.hpp"
#include "Library/Nn/JpegWriteMcu.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "MapObj/CourseSelectWorldParts.hpp"
#include "Raw.hpp"
#include "Save/CourseStateCalc.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/Heap.hpp"
#include "System/PhotoKey.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

extern s32 data_003AE184;
extern s32 data_003AE188;

void* nn::jpeg::JpegMpoDecoder::getUserData(s32 index)
{
    s32 tagData[2];
    if (mIsInitialized) {
        nn::jpeg::JpegDecoder* decoder = mDecoder;
        if (decoder->mError == cJpegError_None && nn::jpeg::JpegDecoder::getUserData((nn::jpeg::TagData*)tagData, decoder, index)) return (void*)field<s32>(tagData, 0x0);
    }
    return NULL;
}

s32 PhotoKey::getType()
{
    return (mFlags & 0x1C) >> 2;
}

s32 PhotoKey::getDay()
{
    return (s32)(mDayAndIndex << 0xE) >> 0xE;
}

bool DcfNumber::isValidFileIndex()
{
    return mFileIndex > 0x270E ? 0 : 1;
}

bool DcfNumber::isValidDirectoryIndex()
{
    return mDirectoryIndex >= 0x384 ? 0 : 1;
}

void CourseSelectWorld::endMysteryBox()
{
    s32 courseIndex = mCourseIndex;
    (mCourses.at(courseIndex))->startEmpty();
}

// The path to the next course is stretched only if it is not open yet; the last course of the last world has none.
void CourseSelectStateStart::setNerveStretchPathOrSave()
{
    s32 serialIndex = mStartParam->calcSerialIndex();
    ProductStageStartParam* startParam = mStartParam;
    s32 worldIndex_ = startParam->getWorldIndex();
    if (!isNextRoadOpen(serialIndex)) {
        if (isLastWorld(worldIndex_)) {
            ProductStageStartParam* startParam2 = mStartParam;
            s32 courseIndex_ = startParam2->getCourseIndex();
            if (courseIndex_ == mStartParam->getCourseNum(worldIndex_) - 1) goto L1D;
        }
        al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvStretchPath);
        return;
    }
L1D:;
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvSave);
}

bool CourseSelectStateStart::updateDemoStageEnd(bool isReactMiniature, bool isShowCinemaFrame)
{
    CourseSelectPlayer* player = mScene->mPlayer;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        player->hide();
        if (isShowCinemaFrame) mCinemaFrame->startWait();
    }
    if (al::isStep((al::IUseNerve*)this, 8) && isReactMiniature) mScene->mWorld->reactMiniature();
    if (al::isStep((al::IUseNerve*)this, 0xA)) {
        player->show();
        player->startDemo("DemoStageEnd");
    }
    return al::isGreaterEqualStep((al::IUseNerve*)this, 0x2A);
}

void CourseSelectPlayer::startDemoExit(const char* actionName)
{
    mDemoActionName = actionName;
    al::setNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvDemoExit);
}

// Takes the coins, the power-up and the stocked item over into the save file.
void rp::endKinopioHouse(bool isForceSavePlayer)
{
    GameDataFile* gameDataFile = getGameDataHolder()->getCurrentFile();
    PlaySession* playSession = getPlaySession();
    gameDataFile->setCoinNum(playSession->mCoinNum);
    if (!isForceSavePlayer) {
        s32 powerUp = gameDataFile->getPowerUp();
        if (powerUp == playSession->mPowerUp) goto L16;
    }
    gameDataFile->setPowerUp(playSession->mPowerUp);
    gameDataFile->mStockItem = playSession->mStockItem;
L16:;
    playSession->mDemoStageName = NULL;
}

// Makes the course selection's scene and starts the thread that initializes it.
void ProductStateCourseSelect::startLoadScene()
{
    al::FunctorBase functorBase;
    s32 previousHeap;
    rp::createCourseSelectResourceHeap();
    sead::Heap* sceneHeap = al::getCourseSelectHeap();
    if (!sceneHeap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(sceneHeap);
    }
    CourseSelectScene* scene = new CourseSelectScene(mStartParam, mProductSequence->mWipeHolder);
    mScene = scene;
    s32 v6 = data_003AE184;
    s32 v7 = data_003AE188;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5CBC;
    functorBase.mFunctionAdjustment = v7;
    functorBase.mObject = scene;
    functorBase.mFunction = v6;
    mInitThread = rp::startSceneInitializeThread(al::getCourseSelectHeap(), sProductStateCourseSelectThreadPriorities[5], functorBase);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

bool BrosWeaponHolder::isExistThrownWeapon()
{
    al::LiveActor** weapons = mWeapons;
    for (;;) {
        if (weapons == &mWeapons[mWeaponNum]) return false;
        if (!(*weapons)->mFlags.mIsDead) break;
        weapons = &weapons[1];
    }
    return true;
}
