#include "Save/CoinNum.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Input/MicLevelInput.hpp"
#include "Layout/FileInfo.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Types.hpp"

f32 rp::getMicLevel()
{
    MicLevelInput* micLevelInput = getMicLevelInput();
    return micLevelInput->mLevel;
}

s32 rp::getCoinNum()
{
    PlaySession* playSession = getPlaySession();
    if (playSession->mDemoStageName) {
        PlaySession* playSession2 = getPlaySession();
        return playSession2->mCoinNum;
    }
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    s32 coinNum = currentFile->mCoinNum;
    if (coinNum < 0) {
        coinNum = 0;
    } else if (coinNum > 0x63) {
        coinNum = 0x63;
    }
    return coinNum;
}
