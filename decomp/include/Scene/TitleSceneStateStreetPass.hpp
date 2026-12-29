#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class DualWipe;
class TitleScene;
class WindowConfirm;
class WindowConfirmSingle;
namespace al { class LayoutInitInfo; }
namespace al { class Nerve; }

// Asks on the bottom screen whether StreetPass is to be used, the first time and when its button is chosen.
// 0x4c bytes
class TitleSceneStateStreetPass : public al::NerveStateBase
{
public:
    TitleSceneStateStreetPass(TitleScene* scene, const al::LayoutInitInfo& info); // 001A6190
    virtual void init(); // 001A5F28 v0C
    virtual void appear(); // 001A5F70 v10
    bool isEnd(); // 001A5F38
    bool isCloseBackground(); // 001A6184
    void killBackground(); // 001A5E30
    void requestConfig(); // 001A5F1C
    void openBackground(); // 002737AC
    void exeSuccess(); // 001A5E40
    void exeStart(); // 001A5F8C
    void exeBegin(); // 002124D4

    TitleScene* mScene; // C
    DualWipe* mBackground; // 10
    WindowConfirm* mWindowSetting; // 14
    WindowConfirmSingle* mWindowBegin00; // 18
    WindowConfirmSingle* mWindowBegin01; // 1C
    WindowConfirmSingle* mWindowBegin02; // 20
    WindowConfirmSingle* mWindowSuccess; // 24
    WindowConfirmSingle* mWindowWireless; // 28
    WindowConfirmSingle* mWindowDisable; // 2C
    WindowConfirmSingle* mWindowMessageBoxFull; // 30
    WindowConfirmSingle* mWindowParentalLock; // 34
    WindowConfirmSingle* mWindowNotAvailable; // 38
    WindowConfirmSingle* mPrevWindow; // 3C
    al::Nerve* mNextNerve; // 40
    bool mIsConfig; // 44
    bool mIsFirstTime; // 45
    bool mIsBackgroundClosed; // 46
    bool mIsExistBox; // 47
    bool mIsStreetPassAllowed; // 48
    bool mIsWindowShown; // 49
    u8 unk4A[0x2];
};
