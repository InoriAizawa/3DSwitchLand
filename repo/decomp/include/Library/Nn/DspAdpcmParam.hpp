#pragma once

#include "Library/Nn/Dsp.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class DspAdpcmParam; } }

// 0x26 bytes, as far as is known
class nn::snd::DspAdpcmParam
{
public:
    u16 mCoefficients[16]; // 0
    nn::snd::AdpcmContext mContext; // 20
};
