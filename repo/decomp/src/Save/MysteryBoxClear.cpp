#include "Save/MysteryBoxClear.hpp"

#include "Layout/FileInfo.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void rp::saveMysteryBoxClear()
{
    s32 courseId[2];
    s32 collectCoinNum;
    GameDataFile* gameDataFile = getGameDataHolder()->getCurrentFile();
    PlaySession* playSession = getPlaySession();
    getPlaySession()->keepCollectCoins();
    gameDataFile->setCoinNum(playSession->mCoinNum);
    gameDataFile->setPowerUp(playSession->mPowerUp);
    gameDataFile->mStockItem = playSession->mStockItem;
    PlaySession* playSession2 = getPlaySession();
    MysteryBoxData* mysteryBoxData = playSession2->mMysteryBox;
    PlaySession* playSession3 = getPlaySession();
    s32 courseIndex = playSession3->mCourseIndex;
    new (courseId) CourseId(courseIndex);
    if (!((CourseId*)courseId)->isMysteryBox()) {
        collectCoinNum = 3;
    } else if (getGameDataHolder()->getCurrentFile()->getMysteryBox(courseIndex)->isLongStage()) {
        collectCoinNum = 2;
    } else {
        collectCoinNum = 1;
    }
    for (s32 i = 0; i < collectCoinNum; i++) {
        if (playSession->isKeptCollectCoin(i)) gameDataFile->addMysteryBoxCollectCoin(mysteryBoxData->mStageType, i, mysteryBoxData->mIsReceived);
    }
    rp::tryOpenChampionship();
    playSession->mDemoStageName = NULL;
}
