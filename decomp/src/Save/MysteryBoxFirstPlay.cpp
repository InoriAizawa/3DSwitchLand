#include "Save/MysteryBoxFirstPlay.hpp"

#include "Layout/FileInfo.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Types.hpp"

bool rp::trySetPlayedMysteryBoxStageType(s32 stageType)
{
    bool v = getGameDataHolder()->getCurrentFile()->isFlagOn("\203\176\203\130\203\145\203\212\201\133\203\173\203\142\203\116\203\130\217\211\203\166\203\214\203\103" /* ミステリーボックス初プレイ */);
    if (v) {
        getGameDataHolder()->getCurrentFile()->mPlayedMysteryBoxStageType = stageType;
        v = true;
    }
    return v;
}
