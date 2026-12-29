#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class BankFileReader; } } }
namespace nw { namespace snd { namespace internal { class VelocityRegionInfo; } } }

// Reads a bank of instruments (CBNK).
// 0x8 bytes, as far as is known
class nw::snd::internal::BankFileReader
{
public:
    BankFileReader(void* bankFile); // 00229AE8
    void* getWaveIdTable(); // 00341984
    bool readVelocityRegionInfo(nw::snd::internal::VelocityRegionInfo* outInfo, s32 programNo, s32 key, s32 velocity); // 0033E928

    void* mFile; // 0
    void* mInfoBlockBody; // 4
};
