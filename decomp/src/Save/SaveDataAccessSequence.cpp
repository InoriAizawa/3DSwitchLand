#include "Save/SaveDataAccessSequence.hpp"

#include "Layout/ButtonBack.hpp"
#include "Layout/WindowSave.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvWait.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/SaveDataAccessSequenceSave.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

SaveDataAccessSequence::SaveDataAccessSequence(GameDataHolder* gameDataHolder, const al::LayoutInitInfo& info)
{
    mUpperSavingWindow = NULL;
    mGameDataHolder = gameDataHolder;
    mLowerSavingWindow = NULL;
    mUpperDarkWipe = NULL;
    mLowerDarkWipe = NULL;
    mWindowSave = NULL;
    mIsUseLowerWindow = false;
    mIsShowCompleted = false;
    mSaveFrame = 0;
    mUpperSavingWindow = new al::SimpleLayoutAppearWaitEnd("\203\132\201\133\203\165\222\206\203\105\203\102\203\223\203\150\203\105(\217\343\211\346\226\312)" /* セーブ中ウィンドウ(上画面) */, "WindowSaving", info, "Top");
    mLowerSavingWindow = new al::SimpleLayoutAppearWaitEnd("\203\132\201\133\203\165\222\206\203\105\203\102\203\223\203\150\203\105(\211\272\211\346\226\312)" /* セーブ中ウィンドウ(下画面) */, "WindowSaving", info, "Bottom");
    mUpperDarkWipe = new al::SimpleLayoutAppearWaitEnd("\224\274\223\247\226\276\203\217\203\103\203\166(\211\272\211\346\226\312)" /* 半透明ワイプ(下画面) */, "WipeDark", info, "SavingTop");
    mLowerDarkWipe = new al::SimpleLayoutAppearWaitEnd("\224\274\223\247\226\276\203\217\203\103\203\166(\211\272\211\346\226\312)" /* 半透明ワイプ(下画面) */, "WipeDark", info, "SavingBottom");
    mWindowSave = new WindowSave(info);
    initNerve(&sSaveDataAccessSequenceNrvWait, 0);
}
