#pragma once

#include "Layout/FileInfo.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class CourseList;
class CourseRecordTable;
class GameDataCommon;
class MetMiiList;
class NamedFlags;
namespace cfl { class StoreData; }
namespace sead { class Stream; }

// The best times of all courses and the Miis of the players they are from.
// 0xc bytes, as far as is known
class CourseRecordTable
{
public:
    s32 mCourseNum; // 0
    cfl::StoreData* mMiis; // 4
    u16* mTimes; // 8
};

// 0x48 bytes, as far as is known
class GameDataCommon
{
public:
    GameDataCommon(CourseList* courseList); // 0014C264
    bool isFlagOn(const char* name); // 0026B03C
    void read(sead::Stream* stream); // 0026B170
    s32 updateCourseRecords(u16* bestTimes, cfl::StoreData* mii, s32 a3); // 0014C104
    void setFlag(const char* name, bool isOn); // 0015B460
    bool tryGetBestTime(s32 courseIndex, u16* bestTime, cfl::StoreData* mii); // 00327C9C
    void clear(); // 00288398
    void write(sead::Stream* stream); // 00327C34

    NamedFlags* mFlags; // 0
    MetMiiList* mMetMiiList; // 4
    CourseRecordTable* mCourseRecords; // 8
    s32 mReserved[8]; // C
    u8 unk2C[0x4];
    sead::DateTime mDate; // 30
    bool mIsDateInitialized; // 38
    bool mIsStreetPassSettingShown; // 39
    bool mIsInTitle; // 3A
    bool mIsStreetPassAllowed; // 3B
    bool mIsBestTimeUpdated; // 3C
    u8 unk3D[0x3];
    u32 mPresentBoxOpenNum; // 40
    bool mIsView3DBack; // 44
    u8 unk45[0x3];
};
