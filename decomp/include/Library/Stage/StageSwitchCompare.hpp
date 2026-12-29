#pragma once

#include "Types.hpp"

struct S_001C8100_0;
namespace al { class IUseStageSwitch; }
namespace al { class StageSwitchKeeper; }

// 0x10 bytes, as far as is known
struct S_001C8100_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
class al::IUseStageSwitch
{
public:
    virtual al::StageSwitchKeeper* getStageSwitchKeeper() = 0; // v00
    virtual void initStageSwitchKeeper() = 0; // v04

};

namespace al { bool isSameStageSwitchA(al::IUseStageSwitch* userA, al::IUseStageSwitch* userB); } // 001C8100
