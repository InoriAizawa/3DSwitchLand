#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/StockItem.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CourseSelectSceneNrvOpenCourse.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvEndGameOver.hpp"
#include "Library/Nerve/StageSceneNrvClear.hpp"
#include "Library/Nerve/StageSceneNrvGameOver.hpp"
#include "Library/Nerve/StageSceneNrvGameOverEnd.hpp"
#include "Library/Nerve/StageSceneNrvGoBackCourseSelect.hpp"
#include "Library/Nerve/StageSceneNrvGoBackTitle.hpp"
#include "Library/Nerve/StageSceneNrvKoopaLastDoor.hpp"
#include "Library/Nerve/StageSceneNrvMissEnd.hpp"
#include "Library/Nerve/StageSceneNrvWorldWarp.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundHeapLevelUtil.hpp"
#include "MapObj/CourseSelectWorldParts.hpp"
#include "Raw.hpp"
#include "Save/CourseCleared.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/PlaySessionClear.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/FileLoader.hpp"
#include "Scene/StageScene.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateStage.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

bool GameDataFile::updateBestTime(s32 courseIndex, s32 time)
{
    if (time >= 0x3E7) time = 0x3E7;
    GameDataCourse* courses = mCourses;
    s32 newTime = (u16)time;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    u16* bestTime = &courses->mBestTime;
    if (newTime != 0) {
        u16 oldTime = *bestTime;
        if (oldTime == 0 || oldTime > (u32)newTime) {
            *bestTime = newTime;
            return true;
        }
    }
    return false;
}

void NamedFlags::off(const char* name)
{
    s32 i;
    for (i = 0; mNum > i; i++) {
        if (al::isEqualString(mNames[i], name)) goto L13;
    }
    i = 0x1F;
L13:;
    mFlags &= ~lsl(1, i);
}

void rp::saveStageWorldWarp()
{
    GameDataFile* gameDataFile = getGameDataHolder()->getCurrentFile();
    PlaySession* playSession = getPlaySession();
    getPlaySession()->keepCollectCoins();
    gameDataFile->setCoinNum(playSession->mCoinNum);
    gameDataFile->setPowerUp(playSession->mPowerUp);
    gameDataFile->mStockItem = playSession->mStockItem;
    for (s32 i = 0; i < 3; i++) {
        if (playSession->isKeptCollectCoin(i)) {
            PlaySession* playSession2 = getPlaySession();
            gameDataFile->setCollectCoinGot(playSession2->mCourseIndex, i);
        }
    }
    rp::tryOpenChampionship();
    playSession->mDemoStageName = NULL;
}

// The time played in the units of the stage's timer, which goes down every 22 frames.
s32 rp::getClearTime()
{
    s32 v = (s32)(((s64)0x2E8BA2E9 * getPlaySession()->getElapsedTime()) >> 32);
    return (v >> 2) - (v >> 0x1F);
}

bool rp::isExistStreetPassBox()
{
    return getGameDataHolder()->mCommonData->isFlagOn("\202\267\202\352\202\277\202\252\202\242BOX\221\266\215\335" /* すれちがいBOX存在 */);
}

void rp::saveStageClear()
{
    const char* clearFlagName;
    GameDataFile* gameDataFile = getGameDataHolder()->getCurrentFile();
    PlaySession* playSession = getPlaySession();
    getPlaySession()->keepCollectCoins();
    PlaySession* playSession2 = getPlaySession();
    gameDataFile->setCourseCleared(playSession2->mCourseIndex);
    gameDataFile->setCoinNum(playSession->mCoinNum);
    gameDataFile->setPowerUp(playSession->mPowerUp);
    gameDataFile->mStockItem = playSession->mStockItem;
    s32 v6 = (s32)(((s64)0x2E8BA2E9 * getPlaySession()->getElapsedTime()) >> 32);
    if (gameDataFile->updateBestTime(getPlaySession()->mCourseIndex, (u16)((v6 >> 2) - (v6 >> 0x1F)))) getGameDataHolder()->mCommonData->mIsBestTimeUpdated = true;
    for (s32 i = 0; i < 3; i++) {
        if (playSession->isKeptCollectCoin(i)) {
            PlaySession* playSession3 = getPlaySession();
            gameDataFile->setCollectCoinGot(playSession3->mCourseIndex, i);
        }
    }
    GameDataHolder* gameDataHolder = getGameDataHolder();
    if (!gameDataHolder->mCommonData->mIsInTitle) {
        GameDataFile* currentFile2 = getGameDataHolder()->getCurrentFile();
        if (currentFile2->mIsLuigi) {
            clearFlagName = "\203\213\203\103\201\133\203\127\203\116\203\212\203\101" /* ルイージクリア */;
            goto L46;
        }
    }
    clearFlagName = "\203\175\203\212\203\111\203\116\203\212\203\101" /* マリオクリア */;
L46:;
    PlaySession* playSession4 = getPlaySession();
    gameDataFile->onCourseFlag(playSession4->mCourseIndex, clearFlagName);
    rp::tryOpenChampionship();
    playSession->mDemoStageName = NULL;
}

void rp::saveStageMiss()
{
    getPlaySession()->updateMiss();
    getGameDataHolder()->getCurrentFile()->resetPowerUp();
    PlaySession* playSession = getPlaySession();
    if (playSession->mStockItem == 0) getGameDataHolder()->getCurrentFile()->mStockItem = 0;
}

// Leaving a stage keeps only the coins.
void rp::saveStageGoBack()
{
    GameDataFile* gameDataFile = getGameDataHolder()->getCurrentFile();
    PlaySession* playSession = getPlaySession();
    gameDataFile->setCoinNum(playSession->mCoinNum);
    playSession->mDemoStageName = NULL;
}

void rp::offPlaySessionFlag(const char* name)
{
    PlaySession* playSession = getPlaySession();
    playSession->mFlags->off(name);
}

void rp::setCheckpointIndex(s32 checkpointIndex)
{
    getPlaySession()->mCheckpointIndex = checkpointIndex;
}

void rp::setPlaySessionStockItem(StockItem stockItem)
{
    PlaySession* playSession = getPlaySession();
    StockItem item = stockItem;
    if (item < cStockItem_None) {
        item = cStockItem_None;
    } else if (item > cStockItem_PatapataWing) {
        item = cStockItem_PatapataWing;
    }
    playSession->mStockItem = item;
}

// A miss takes the power-up and the Star Medals of this try; the time counts only from the start, not from the checkpoint.
void PlaySession::updateMiss()
{
    mPowerUp = 0;
    mCollectCoins[0] = false;
    mCollectCoins[1] = false;
    mCollectCoins[2] = false;
    s32 missNum = mMissNum + 1;
    if (missNum < 0) {
        missNum = 0;
    } else if (0xFFFF < missNum) {
        missNum = 0xFFFF;
    }
    s32 checkpointIndex = mCheckpointIndex;
    mMissNum = missNum;
    mElapsedTime = 0;
    if (checkpointIndex != 0) mElapsedTime = -1;
}

void ProductStateStageNrvDestroy::execute(al::NerveKeeper* a1)
{
    ProductStateStageNrvEndGameOver* nextNerve;
    ProductStateStage* host = (ProductStateStage*)a1->mHost;
    al::holdSeVolume("\203\130\203\145\201\133\203\127\224\152\212\374" /* ステージ破棄 */, 0, 0, 1);
    bool v3 = al::isFirstStep((al::IUseNerve*)host);
    if (v3) {
        host->mProductSequence->clearCurrentScene();
        return;
    }
    s32 isExecuteNow = 1;
    s32 v6 = isExecuteNow;
    bool v7 = host->mStageScene->isMissEnd();
    if (!v7) {
        bool v9 = host->mStageScene->isGameOver();
        if (v9) {
            nextNerve = &sProductStateStageNrvEndGameOver;
        } else {
            bool v11 = host->mStageScene->isGameOverEnd();
            if (!v11) {
                bool v15 = host->mStageScene->isGoBackCourseSelect();
                if (v15) {
                    nextNerve = (ProductStateStageNrvEndGameOver*)&sProductStateStageNrvEndGoBackCourseSelect;
                    rp::saveStageGoBack();
                    goto L40;
                }
                bool v17 = host->mStageScene->isGoBackTitle();
                if (v17) {
                    nextNerve = (ProductStateStageNrvEndGameOver*)&sProductStateStageNrvEndGoBackTitle;
                } else {
                    bool v19 = host->mStageScene->isClear();
                    if (v19) {
                        bool v46 = host->mStartParam->isLastWorldLastCourse();
                        if (!v46) {
                            ProductStageStartParam* startParam4 = host->mStartParam;
                            bool v48 = isLastWorld(startParam4->getWorldIndex());
                            if (!v48 || !host->mStartParam->isLastCourse() || isGameDataFlagOn("\203\122\203\223\203\166\203\212\201\133\203\147\203\107\203\223\203\146\203\102\203\223\203\117" /* コンプリートエンディング */)) {
                                nextNerve = (ProductStateStageNrvEndGameOver*)&sProductStateStageNrvEndClear;
                                goto L7C;
                            }
                        }
                        nextNerve = (ProductStateStageNrvEndGameOver*)&sProductStateStageNrvEndLastClear;
                    L7C:;
                        host->mTimeLeft = getTimeLeftToShow();
                        host->mClearTime = rp::getClearTime();
                        s32 bestTime = rp::getCurrentBestTime(host->mStartParam->calcSerialIndex());
                        s32 clearTime = host->mClearTime;
                        host->mIsBestTime = clearTime == 0 || (bestTime != 0 && bestTime <= clearTime) ? 0 : 1;
                        rp::savePlaySessionFigure();
                        rp::saveStageClear();
                        goto L40;
                    }
                    bool v21 = host->mStageScene->isKoopaLastDoor();
                    if (v21) {
                        host->mIsKoopaLastDoor = true;
                        isExecuteNow = 0;
                        host->mProductSequence->mWipeHolder->tryCloseFadeBlack(0x2D);
                        ProductStageStartParam* startParam2 = host->mStartParam;
                        s32 v35 = startParam2->getCourseIndex();
                        ProductStageStartParam* startParam3 = host->mStartParam;
                        s32 worldIndex7 = startParam3->getWorldIndex();
                        host->mNextStartParam->setWorldAndCourse(worldIndex7, v35);
                        nextNerve = (ProductStateStageNrvEndGameOver*)&sProductStateStageNrvLoadKoopaLastDoor;
                        rp::savePlaySessionFigure();
                        rp::keepCollectCoins();
                        rp::setCheckpointIndex(1);
                        rp::offPlaySessionFlag("\203\130\203\145\201\133\203\127\212\112\216\156\203\146\203\202\216\300\215\163" /* ステージ開始デモ実行 */);
                        goto L40;
                    }
                    bool v23 = host->mStageScene->isWorldWarp();
                    if (v23) {
                        nextNerve = (ProductStateStageNrvEndGameOver*)&sProductStateStageNrvEndWorldWarp;
                        rp::savePlaySessionFigure();
                        rp::saveStageWorldWarp();
                        ProductStageStartParam* startParam = host->mStartParam;
                        s32 worldIndex = startParam->getWorldIndex();
                        host->mStartParam->setWorldAndCourse(worldIndex + 1, 0);
                        goto L40;
                    }
                    nextNerve = (ProductStateStageNrvEndGameOver*)&sProductStateStageNrvEndGoBackCourseSelect;
                }
                rp::clearPlaySession();
                goto L40;
            }
            nextNerve = (ProductStateStageNrvEndGameOver*)&sProductStateStageNrvEndGameOverEnd;
        }
        rp::saveGameOver();
    } else {
        isExecuteNow = 0;
        v6 = isExecuteNow;
        host->mProductSequence->mWipeHolder->closeEndMiss();
        nextNerve = (ProductStateStageNrvEndGameOver*)&sProductStateStageNrvLoadRetry;
        rp::saveStageMiss();
    }
L40:;
    StageScene* stageScene = host->mStageScene;
    if (stageScene) delete stageScene;
    host->mStageScene = NULL;
    rp::freeSceneHeap(v6);
    if (v6 != 0) al::tryPopSoundHeapLevel("\203\111\201\133\203\166\203\152\203\223\203\117" /* オープニング */);
    al::setNerve((al::LiveActor*)host, nextNerve);
    if (isExecuteNow == 0) return;
    host->kill();
}

s32 PlaySession::getElapsedTime()
{
    s32 elapsedTime = mElapsedTime;
    if (elapsedTime < 0) {
        elapsedTime = 0;
    } else if (0x55DA < elapsedTime) {
        elapsedTime = 0x55DA;
    }
    return elapsedTime;
}

// The championship course opens once the file has five stars.
bool rp::tryOpenChampionship()
{
    s32 courseId[2];
    if (getGameDataHolder()->getCurrentFile()->isFlagOn("\203\140\203\203\203\223\203\163\203\111\203\223\203\126\203\142\203\166\217\157\214\273" /* チャンピオンシップ出現 */) || getGameDataHolder()->getCurrentFile()->calcStarNum() < 5) return false;
    getGameDataHolder()->getCurrentFile()->onFlag("\203\140\203\203\203\223\203\163\203\111\203\223\203\126\203\142\203\166\217\157\214\273" /* チャンピオンシップ出現 */);
    field<s32>(courseId, 0x0) = 16;
    field<s32>(courseId, 0x4) = 0;
    s32 serialIndex = ((CourseId*)courseId)->calcSerialIndex();
    getGameDataHolder()->getCurrentFile()->openCourse(serialIndex);
    return true;
}

void GameDataFile::setCollectCoinGot(s32 courseIndex, s32 coinIndex)
{
    sead::FormatFixedSafeString<32> flagName("\203\122\203\214\203\116\203\147\203\122\203\103\203\223\216\346\223\276\215\317[%d]" /* コレクトコイン取得済[%d] */, coinIndex);
    const char* p2 = flagName.cstr();
    bool isGot = (((u32)mCourseNum > (u32)courseIndex ? &mCourses[courseIndex] : mCourses)->mFlags)->isOn(p2);
    if (!isGot) {
        s32 coinNum = mCollectCoinNum + 1;
        if (coinNum < 0) {
            coinNum = 0;
        } else if (0x3E7 < coinNum) {
            coinNum = 0x3E7;
        }
        mCollectCoinNum = coinNum;
    }
    sead::FormatFixedSafeString<32> flagName2("\203\122\203\214\203\116\203\147\203\122\203\103\203\223\216\346\223\276\215\317[%d]" /* コレクトコイン取得済[%d] */, coinIndex);
    const char* p4 = flagName2.cstr();
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    courses->mFlags->on(p4);
}

void GameDataFile::setPowerUp(s32 powerUp)
{
    if (powerUp == 6) powerUp = 0;
    mPowerUp = powerUp;
}

void GameDataFile::openCourse(s32 courseIndex)
{
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    courses->mState = 1;
}

void WipeHolder::closeEndMiss()
{
    mWipeRing->closeEnd();
}

bool StageScene::isGameOver()
{
    return al::isNerve((al::LiveActor*)this, &sStageSceneNrvGameOver);
}

bool StageScene::isKoopaLastDoor()
{
    return al::isNerve((al::LiveActor*)this, &sStageSceneNrvKoopaLastDoor);
}

bool StageScene::isWorldWarp()
{
    return al::isNerve((al::LiveActor*)this, &sStageSceneNrvWorldWarp);
}

bool StageScene::isGoBackTitle()
{
    return al::isNerve((al::LiveActor*)this, &sStageSceneNrvGoBackTitle);
}

bool StageScene::isGoBackCourseSelect()
{
    return al::isNerve((al::LiveActor*)this, &sStageSceneNrvGoBackCourseSelect);
}

bool StageScene::isGameOverEnd()
{
    return al::isNerve((al::LiveActor*)this, &sStageSceneNrvGameOverEnd);
}

bool StageScene::isClear()
{
    return al::isNerve((al::LiveActor*)this, &sStageSceneNrvClear);
}

bool StageScene::isMissEnd()
{
    return al::isNerve((al::LiveActor*)this, &sStageSceneNrvMissEnd);
}

bool ProductStageStartParam::isLastCourse()
{
    s32 worldIndex = mWorldIndex;
    s32 courseNum = rp::getCourseList()->getCourseNum(worldIndex);
    return courseNum - 1 <= mCourseIndex ? 1 : 0;
}
