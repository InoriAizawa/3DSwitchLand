#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Types.hpp"

class GameDataHolder;
class WindowSave;
namespace al { class LayoutInitInfo; }
namespace al { class SimpleLayoutAppearWaitEnd; }

// Reads and writes the save data and shows the windows for it on both screens.
// 0x28 bytes
class SaveDataAccessSequence : public al::NerveExecutor
{
public:
    SaveDataAccessSequence(GameDataHolder* gameDataHolder, const al::LayoutInitInfo& info); // 001A5BDC
    void startSave(const char* messageLabel, bool isShowCompleted, bool isUseLowerWindow); // 0025B144
    void startFormat(); // 001A5774
    void exeLoad(); // 001A5810
    void exeSave(); // 001A5934

    GameDataHolder* mGameDataHolder; // 8
    al::SimpleLayoutAppearWaitEnd* mUpperSavingWindow; // C
    al::SimpleLayoutAppearWaitEnd* mLowerSavingWindow; // 10
    al::SimpleLayoutAppearWaitEnd* mUpperDarkWipe; // 14
    al::SimpleLayoutAppearWaitEnd* mLowerDarkWipe; // 18
    WindowSave* mWindowSave; // 1C
    bool mIsUseLowerWindow; // 20
    bool mIsShowCompleted; // 21
    u8 unk22[0x2];
    s32 mSaveFrame; // 24
};
