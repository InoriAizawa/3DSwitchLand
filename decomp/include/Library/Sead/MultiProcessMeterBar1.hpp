#pragma once

#include "Library/Sead/ProcessMeter.hpp"
#include "Types.hpp"

namespace sead { class MultiProcessMeterBar1; }

// 0xc0 bytes, as far as is known
class sead::MultiProcessMeterBar1 : public sead::ProcessMeterBarBase
{
public:
    MultiProcessMeterBar1();
    ~MultiProcessMeterBar1(); // 0039A918

    u8 unk70[0x50];
};
