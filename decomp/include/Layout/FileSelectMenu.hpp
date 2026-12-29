#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class ButtonBack;
class ButtonBase;
class ButtonGroup;
class FileInfo;
class FileSelectFile;
struct S_0027B924;
class WindowConfirm;
class WindowConfirmSingle;
namespace al { class LayoutInitInfo; }
namespace al { class Nerve; }
namespace al { class SimpleLayoutAppearWaitEnd; }

// The choice of the save file on the bottom screen, with copying, erasing and changing a file's Mii.
// 0x90 bytes
class FileSelectMenu : public al::LayoutActor
{
public:
    FileSelectMenu(al::LayoutInitInfo* info); // 0014BBA4
    ~FileSelectMenu(); // 0014C08C
    virtual void appear(); // 0014B3A0 v04
    virtual void kill(); // 0014B37C v08
    void setActive(bool isActive, bool isBackActive); // 00264E24
    S_0027B924* getMiiTexture(s32 fileIndex); // 0014B368
    void exeSelectMii(); // 0014ACF4
    void exeAppear(); // 0014BA0C
    void exeSelectFile(); // 0014B6A0
    void exeConfirm(); // 0014AED4
    void exeRenewFile(); // 0014B52C
    bool isFileDecided(); // 00327B34
    bool isBackTiming(); // 00327B64
    bool isBack(); // 00327C04
    bool isFileDecideTiming(); // 00327BA4

    FileSelectFile* mFiles[3]; // 30
    s32 mFileIndex; // 3C
    s32 mCopySourceIndex; // 40
    ButtonGroup* mFileButtons; // 44
    ButtonGroup* mInfoButtons; // 48
    FileInfo* mFileInfo; // 4C
    ButtonBack* mButtonBack; // 50
    WindowConfirm* mConfirmWindows[3]; // 54
    WindowConfirmSingle* mResultWindows[3]; // 60
    WindowConfirmSingle* mNoMyMiiWindow; // 6C
    WindowConfirmSingle* mCreatedWindow; // 70
    al::SimpleLayoutAppearWaitEnd* mHeadCopy; // 74
    al::SimpleLayoutAppearWaitEnd* mHeadDelete; // 78
    WindowConfirmSingle* mNextResultWindow; // 7C
    al::Nerve* mNextNerve; // 80
    ButtonBase* mDecidedButton; // 84
    s32 mWaitStep; // 88
    bool mIsInfoButtonActive; // 8C
    bool mIsActive; // 8D
    u8 unk8E[0x2];
};
