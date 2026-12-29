#pragma once

#include "Library/Sead/ProcessMeter.hpp"
#include "Types.hpp"

namespace sead { class MultiProcessMeterBar3; }

// 0xc0 bytes, as far as is known
class sead::MultiProcessMeterBar3 : public sead::ProcessMeterBarBase
{
public:
    MultiProcessMeterBar3();
    ~MultiProcessMeterBar3(); // 0039A928

    u8 unk70[0x50];
};
