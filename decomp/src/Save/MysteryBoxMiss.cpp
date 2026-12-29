#include "Save/MysteryBoxMiss.hpp"

#include "Layout/FileInfo.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Types.hpp"

void rp::saveMysteryBoxMiss()
{
    getGameDataHolder()->getCurrentFile()->resetPowerUp();
    PlaySession* playSession = getPlaySession();
    if (playSession->mStockItem == 0) getGameDataHolder()->getCurrentFile()->mStockItem = 0;
    getPlaySession()->mDemoStageName = NULL;
}
