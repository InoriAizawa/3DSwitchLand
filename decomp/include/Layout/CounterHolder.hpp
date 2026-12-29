#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Types.hpp"

class CameraMenu;
class CounterCoin;
class CounterCoinController;
class CounterCollectCoin;
class CounterHolder;
class CounterMario;
class CounterWorld;
class CourseId;
struct S_C_003C9708_10;
struct S_C_003C9708_10_0;
struct S_C_003C9708_14;
struct S_C_003C9708_14_0;
struct S_C_003C9708_18;
struct S_C_003C9708_18_0;
namespace al { class LayoutActor; }
namespace al { class LayoutInitInfo; }

// 0x4 bytes, as far as is known
struct S_C_003C9708_10
{
    S_C_003C9708_10_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C9708_10_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003C9708_14
{
    S_C_003C9708_14_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C9708_14_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003C9708_18
{
    S_C_003C9708_18_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C9708_18_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// The bottom screen's counters: coins, Star Medals, lives and the world.
// 0x24 bytes
class CounterHolder : public al::ISceneObj
{
public:
    CounterHolder(al::LayoutInitInfo* info, const CourseId& courseId); // 001547A4
    bool endHideCounterCoin(); // 001546D4
    bool hideCounterCoin(); // 0015473C
    void killCounterCoin(); // 00154794
    void update(); // 00277630

    al::LayoutActor* mCounterBase; // 4
    CounterCoin* mCounterCoin; // 8
    CounterCoinController* mCounterCoinController; // C
    CounterCollectCoin* mCounterCollectCoin; // 10
    CounterMario* mCounterMario; // 14
    CounterWorld* mCounterWorld; // 18
    CameraMenu* mCameraMenu; // 1C
    bool mIsNoCounterCoin; // 20
    u8 unk21[0x3];
};
