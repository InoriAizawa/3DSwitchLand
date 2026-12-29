#pragma once

#include "Types.hpp"

class CourseList;
class GameDataCommon;
class GameDataFile;
class SaveDataAccessSequence;
namespace al { class LayoutInitInfo; }

// The three save files and what they share.
// 0x10 bytes, as far as is known
class GameDataHolder
{
public:
    GameDataHolder(CourseList* courseList); // 0014C560
    GameDataFile* getCurrentFile(); // 0025BB48
    GameDataFile* getFile(s32 index); // 0025BAB0
    void read(); // 0014C488
    void createSaveDataAccessSequence(const al::LayoutInitInfo& info); // 0014C530
    void write(); // 00327D80

    GameDataCommon* mCommonData; // 0
    GameDataFile* mFiles; // 4
    s32 mFileIndex; // 8
    SaveDataAccessSequence* mSaveDataAccessSequence; // C
};
