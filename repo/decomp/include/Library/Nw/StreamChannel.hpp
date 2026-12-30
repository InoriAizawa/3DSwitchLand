#pragma once

#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamChannel; } } } }

// 0x220 bytes, as far as is known
class nw::snd::internal::driver::StreamChannel
{
public:
    StreamChannel(); // 002C326C
    void appendWaveBuffer(nn::snd::WaveBuffer* buffer, bool isLast); // 002C324C

    void* mBuffer; // 0
    u16 mAdpcmCoefficients[16]; // 4
    nn::snd::AdpcmContext mAdpcmContext; // 24
    nn::snd::AdpcmContext mAdpcmLoopContext; // 2A
    nw::snd::internal::driver::MultiVoice* mVoice; // 30
    nn::snd::WaveBuffer mWaveBuffers[20]; // 34
    nn::snd::AdpcmContext mWaveAdpcmContext; // 214
    nn::snd::AdpcmContext mWaveAdpcmLoopContext; // 21A
};
