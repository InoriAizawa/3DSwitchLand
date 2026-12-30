#pragma once

#include "Library/Nn/Dsp.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class WaveChannelInfo; } } }

// 0x30 bytes, as far as is known
class nw::snd::internal::WaveChannelInfo
{
public:
    void* mData; // 0
    u16 mAdpcmCoefficients[16]; // 4
    nn::snd::AdpcmContext mAdpcmContext; // 24
    nn::snd::AdpcmContext mAdpcmLoopContext; // 2A
};
