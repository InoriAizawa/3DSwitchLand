#include "Layout/FileInfo.hpp"
#include "Types.hpp"

void GameDataFile::addTotalCoin()
{
    s32 coinNum = mTotalCoinNum + 1;
    if (coinNum < 0) {
        coinNum = 0;
    } else if (0x1869F < coinNum) {
        coinNum = 0x1869F;
    }
    mTotalCoinNum = coinNum;
}
