#pragma once

#include "Types.hpp"

namespace al { class StageSwitchAccesser; }
namespace al { class StageSwitchDirector; }
namespace al { class StageSwitchListener; }
namespace al { class StageSwitchWatcherHolder; }

// This is al::StageSwitchDirector, with its table: the 512 switches of a stage, and who wants to know about them.
// 0x10 bytes
class al::StageSwitchDirector
{
public:
    StageSwitchDirector(); // 001DCE04
    virtual void execute(); // 001E3EC0 v00
    virtual void draw() {} // 00330448, v04
    void onSwitch(al::StageSwitchAccesser* accesser); // 001DCDBC
    void registerListener(al::StageSwitchListener* listener, al::StageSwitchAccesser* accesser); // 001E3E6C
    void offSwitch(al::StageSwitchAccesser* accesser); // 001DCDE0

    bool* mSwitches; // 4
    s32 mSwitchNum; // 8
    al::StageSwitchWatcherHolder* mWatcherHolder; // C
};
