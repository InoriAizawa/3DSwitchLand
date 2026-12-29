#pragma once

#include "Types.hpp"

namespace al { class StageSwitchAccesser; }
namespace al { class StageSwitchListener; }
namespace al { class StageSwitchWatcher; }

// Tells a listener when a stage switch goes on or off.
// 0xc bytes, as far as is known
class al::StageSwitchWatcher
{
public:
    void update(); // 001DA3BC
    void init(al::StageSwitchListener* listener, al::StageSwitchAccesser* accesser); // 001DA3FC

    al::StageSwitchListener* mListener; // 0
    al::StageSwitchAccesser* mAccesser; // 4
    bool mIsOn; // 8
    u8 unk9[0x3];
};
