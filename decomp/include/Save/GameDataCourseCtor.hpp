#pragma once

#include "Types.hpp"

class KinopioHousePresentData;
class MysteryBoxData;
class NamedFlags;

// What a save file knows about one course.
// 0x20 bytes, as far as is known
class GameDataCourse
{
public:
    GameDataCourse(); // 0013E728

    const char* mStageName; // 0
    u8 mState; // 4
    u8 unk5[0x3];
    NamedFlags* mFlags; // 8
    u16 mMissNums[2]; // C
    s8 mGoalHeightRate; // 10
    u8 unk11[0x3];
    MysteryBoxData* mMysteryBox; // 14
    KinopioHousePresentData* mKinopioHousePresent; // 18
    u16 mBestTime; // 1C
    u8 unk1E[0x2];
};
