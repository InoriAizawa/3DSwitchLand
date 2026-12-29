#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Sead/TickSpan.hpp"
#include "Library/Sead/TickTime.hpp"
#include "Types.hpp"

namespace sead { class ProcessMeterSection; }

// One measured stretch of time; mParentIndex is the section that it lies in, or -1.
// 0x28 bytes, as far as is known
class sead::ProcessMeterSection
{
public:
    ProcessMeterSection(); // 002E0400

    sead::TickTime mBeginTime; // 0
    sead::TickSpan mSpan; // 8
    sead::Color4f mColor; // 10
    s32 mParentIndex; // 20
    u8 unk24[0x4];
};
