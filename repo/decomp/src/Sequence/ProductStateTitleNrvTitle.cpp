#include "Sequence/ProductStateTitleNrvTitle.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/TitleLogo.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneNrvEnd.hpp"
#include "Library/Nerve/TitleSceneNrvFileSelectBack.hpp"
#include "Library/Nerve/TitleSceneNrvTimeOutEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/PlaySessionBegin.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/TitleScene.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sequence/ProductStateTitle.hpp"
#include "Sequence/ProductStateTitleNrvDestroy.hpp"
#include "Sequence/ProductStateTitleNrvReload.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void GameDataFile::clearKinopioHousePresentMiis()
{
    s32 courseId[2];
    for (s32 i = 0; mCourseNum > i; i++) {
        new (courseId) CourseId(i);
        bool isPresent = ((CourseId*)courseId)->isKinopioHousePresent();
        if (isPresent) {
            KinopioHousePresentData* kinopioHousePresent = ((u32)mCourseNum > (u32)i ? &mCourses[i] : NULL)->mKinopioHousePresent;
            if (!kinopioHousePresent->mIsEmpty) kinopioHousePresent->clearMii();
        }
    }
    mMetMiiIndex = 0;
}

s32 rp::getCurrentCourseIndex()
{
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    return currentFile->mCourseIndex;
}

void rp::beginPlaySession()
{
    getPlaySession()->clear();
    getGameDataHolder()->getCurrentFile()->clearKinopioHousePresentMiis();
    getGameDataHolder()->mCommonData->mIsBestTimeUpdated = false;
}

void KinopioHousePresentData::clearMii()
{
    __aeabi_memclr(mMii, 0x60);
    mMetCount = 0;
    mHasPresent = false;
    mIsRefilled = false;
    mMetMiiIndex = 0;
}

void ProductStateTitleNrvTitle::execute(al::NerveKeeper* a1)
{
    ProductStateTitle* host = (ProductStateTitle*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->mWipeHolder->killAll();
        TitleScene* titleScene = host->mTitleScene;
        titleScene->appear();
        host->mProductSequence->mCurrentScene = host->mTitleScene;
    }
    TitleScene* titleScene2 = host->mTitleScene;
    titleScene2->movement();
    if (host->mTitleScene->isRestart()) {
        rp::requestCaptureScreen(host->mProductSequence);
        al::setNerve((al::LiveActor*)host, &sProductStateTitleNrvReload);
        return;
    }
    if (host->mTitleScene->isFileDecideTiming()) host->mProductSequence->mAudioKeeper->startSeByName("SeSyFileMenuDecide", 0);
    if (host->mTitleScene->isFileDecided()) rp::requestCaptureScreen(host->mProductSequence);
    if (host->mTitleScene->mIsAlive) return;
    rp::beginPlaySession();
    s32 courseIndex = rp::getCurrentCourseIndex();
    host->mStartParam->setCourse(courseIndex);
    al::setNerve((al::LiveActor*)host, &sProductStateTitleNrvDestroy);
}

void WipeHolder::killAll()
{
    TitleLogo* titleLogo = mTitleLogo;
    titleLogo->kill();
    mWipeCurtain->kill();
    mFadeBlack->kill();
}

void DualWipe::kill()
{
    al::WipeSimple* upperWipe = mUpperWipe;
    upperWipe->kill();
    al::WipeSimple* lowerWipe = mLowerWipe;
    lowerWipe->kill();
}

bool TitleScene::isRestart()
{
    bool v2;
    if (!al::isNerve((al::LiveActor*)this, &sTitleSceneNrvFileSelectBack)) {
        v2 = al::isNerve((al::LiveActor*)this, &sTitleSceneNrvTimeOutEnd);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}

bool TitleScene::isFileDecided()
{
    s32 isDecided;
    if (mFileSelectMenu->isFileDecided() && !al::isNerve((al::LiveActor*)this, &sTitleSceneNrvEnd)) {
        isDecided = 1;
    } else {
        isDecided = 0;
    }
    return isDecided;
}

bool TitleScene::isFileDecideTiming()
{
    return mFileSelectMenu->isFileDecideTiming();
}
