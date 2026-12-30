#include "Layout/FileInfo.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void GameDataFile::addMysteryBoxCollectCoin(s32 stageType, s32 coinIndex, bool isCountAgain)
{
    s32 coinNum;
    s32 longFlag = lsl(1, stageType - 0x14);
    if (!isCountAgain) {
        if (stageType >= 0x14) {
            if (coinIndex == 0) {
                if ((mMysteryBoxLongCoinFlags & longFlag) != 0) goto L32;
            } else if (coinIndex == 1 && (mMysteryBoxLongCoinFlags2 & longFlag) != 0) {
                goto L2D;
            }
        } else if ((mMysteryBoxCoinFlags & lsl(1, stageType)) != 0) {
            goto LC;
        }
    }
    coinNum = mCollectCoinNum + 1;
    if (coinNum < 0) {
        coinNum = 0;
    } else if (0x3E7 < coinNum) {
        coinNum = 0x3E7;
    }
    mCollectCoinNum = coinNum;
    if (stageType < 0x14) goto LC;
    if (coinIndex != 0) {
        if (coinIndex != 1) return;
        goto L2D;
    }
L32:;
    mMysteryBoxLongCoinFlags |= longFlag;
    return;
L2D:;
    mMysteryBoxLongCoinFlags2 |= longFlag;
    return;
LC:;
    mMysteryBoxCoinFlags |= lsl(1, stageType);
}
