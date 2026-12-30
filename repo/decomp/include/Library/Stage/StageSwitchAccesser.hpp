#pragma once

#include "Library/Stage/StageSwitchKind.hpp"
#include "Types.hpp"

struct S_001DA3BC_0;
struct S_001DA3BC_0_0;
struct S_001DCDBC_;
struct S_001E3F00_0;
namespace al { class ByamlIter; }
namespace al { class StageSwitchAccesser; }
namespace al { class StageSwitchWatcher; }
namespace al { class StageSwitchWatcherHolder; }

// 0x8 bytes, as far as is known
class al::StageSwitchAccesser
{
public:
    StageSwitchAccesser(); // 001DCD70
    bool initWithPlacementInfo(StageSwitchKind kind, const al::ByamlIter& placementInfo, s32 mode); // 001DCD24
    bool FUN_0024e734(); // 0024E72C
    s32 isTypeKillDeadOn(); // 00250EAC
    bool isOnSwitch(); // 001DCD80
    void offSwitch(); // 00250E7C
    bool isSameSwitch(al::StageSwitchAccesser* other); // 00335264

    s32 mSwitchId; // 0
    s32 mMode; // 4
};

// 0x4 bytes, as far as is known
struct S_001DCDBC_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E3F00_0
{
    al::StageSwitchWatcher* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001DA3BC_0
{
    S_001DA3BC_0_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001DA3BC_0_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
class al::StageSwitchWatcherHolder
{
public:
    StageSwitchWatcherHolder(s32 maxWatcherNum); // 001E3F00

    al::StageSwitchWatcher** mWatchers; // 0
    s32 mWatcherNum; // 4
    s32 mMaxWatcherNum; // 8
};
