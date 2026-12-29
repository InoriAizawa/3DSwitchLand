#pragma once

#include "Layout/FileSelectFileState.hpp"
#include "Types.hpp"

class FileSelectMenu;
class GameDataFile;
class MiiTexture;

// One of the three save files as the file selection shows it.
// 0x1c bytes, as far as is known
class FileSelectFile
{
public:
    void setStarNum(s32 starNum); // 00119EA4
    void updateView(); // 00264954
    void updateMiiTexture(); // 00264BDC
    void updateStarEffect(bool isOn); // 00264D2C
    void updateInfoButton(); // 0027BDBC

    GameDataFile* mGameDataFile; // 0
    FileSelectMenu* mMenu; // 4
    s32 mFileIndex; // 8
    FileSelectFileState mState; // C
    bool mIsEnableInfo; // D
    bool mIsStarEffectOn; // E
    bool mIsEnableStarEffect; // F
    s32 mStarNum; // 10
    s32 mStarEffectIndex; // 14
    MiiTexture* mMiiTexture; // 18
};
