#pragma once

#include "Types.hpp"

class KinopioHousePresentData;
class MysteryBoxData;
class NamedFlags;
class PlaySession;
struct S_00176A08_28;

// 0x4 bytes, as far as is known
struct S_00176A08_28
{
    u8 unk0[0x4];
};

// Times are in units of 1/22 of a second on the course's clock; mElapsedTime is -1 when the player started at a checkpoint.
// 0x38 bytes, as far as is known
class PlaySession
{
public:
    PlaySession(); // 00176CB8
    s32 getTimeLeft(); // 0025B850
    void clear(); // 0025B608
    void keepCollectCoins(); // 0025B678
    void updateMiss(); // 00176B90
    s32 getElapsedTime(); // 0025B1C4
    void begin(const char* stageName, s32 serialIndex, MysteryBoxData* mysteryBox); // 0025AE60
    bool addCoin(); // 00176A08
    bool isKeptCollectCoin(s32 index); // 0025B7FC
    s32 getMissNum(); // 0025B8B0
    void onFlag(const char* flagName); // 0026B424

    s32 mCoinNum; // 0
    s32 mPowerUp; // 4
    s32 mStockItem; // 8
    bool mCollectCoins[3]; // C
    bool mKeptCollectCoins[3]; // F
    u8 unk12[0x2];
    s32 mCheckpointIndex; // 14
    s32 mTimeLeft; // 18
    s32 mElapsedTime; // 1C
    const char* mDemoStageName; // 20
    s32 mCourseIndex; // 24
    s32 mMissNum; // 28
    NamedFlags* mFlags; // 2C
    MysteryBoxData* mMysteryBox; // 30
    KinopioHousePresentData* mKinopioHousePresent; // 34
};
