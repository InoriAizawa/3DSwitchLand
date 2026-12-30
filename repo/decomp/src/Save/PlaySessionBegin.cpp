#include "Save/PlaySessionBegin.hpp"

#include "Item/StockItem.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Scene/Scene.hpp"
#include "Raw.hpp"
#include "Save/CoinNum.hpp"
#include "Save/CollectCoin.hpp"
#include "Save/CourseCollectCoinNum.hpp"
#include "Save/CourseState.hpp"
#include "Save/GameDataFileCollectCoin.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sequence/ProductStateTitleNrvTitle.hpp"
#include "Types.hpp"

extern const char* sMysteryBoxNormalStageName;

const char* getMysteryBoxStageName(s32 stageType)
{
    return stageType < 0x14 ? sMysteryBoxNormalStageName : (const char*)((s32*)&sFileDeviceMgrDisposer)[stageType];
}

void rp::beginPlaySession(const char* stageName, s32 serialIndex)
{
    getPlaySession()->begin(stageName, serialIndex, NULL);
}

void PlaySession::begin(const char* stageName, s32 serialIndex, MysteryBoxData* mysteryBox)
{
    clear();
    mCoinNum = rp::getCoinNum();
    s32 figure = rp::getStartPlayerFigure();
    if ((u32)figure > 6) figure = 6;
    mPowerUp = figure;
    if (figure == 6) mPowerUp = 3;
    StockItem stockItem = rp::getStockItem();
    if (stockItem < cStockItem_None) {
        stockItem = cStockItem_None;
    } else if (stockItem > cStockItem_PatapataWing) {
        stockItem = cStockItem_PatapataWing;
    }
    mStockItem = stockItem;
    if (!mysteryBox) {
        s32 i = 0;
        do {
            bool isCoinGot = rp::isGetCollectCoin(serialIndex, i);
            s32 v10 = (s32)((u8*)this + i);
            i++;
            field<u8>(v10, 0xF) = isCoinGot;
        } while (i < 3);
    } else if (!mysteryBox->mIsReceived) {
        s32 coinNum = rp::getCourseCollectCoinNum(serialIndex);
        s32 j = 0;
        if (coinNum > 0) {
            do {
                bool isBoxCoinGot = rp::isGetMysteryBoxCollectCoin(mysteryBox->mStageType, j);
                s32 v15 = (s32)((u8*)this + j);
                j++;
                field<u8>(v15, 0xF) = isBoxCoinGot;
            } while (coinNum > j);
        }
    }
    mTimeLeft = 0x190;
    mDemoStageName = stageName;
    mCourseIndex = serialIndex;
}
