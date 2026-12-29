#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_002DA7E0_248;
namespace sead { class ProcessMeter; }
namespace sead { class ProcessMeterBarBase; }

// 0x4 bytes, as far as is known
struct S_002DA7E0_248
{
    u8 unk0[0x4];
};

// 0x250 bytes, as far as is known
class sead::ProcessMeter
{
public:
    void detachProcessMeterBar(sead::ProcessMeterBarBase* bar); // 002E03C4
    void attachProcessMeterBar(sead::ProcessMeterBarBase* bar); // 002DA7E0

    u8 unk0[0x240];
    sead::ListImpl mBars; // 240
    s32 mBarNodeOffset; // 24C
};
