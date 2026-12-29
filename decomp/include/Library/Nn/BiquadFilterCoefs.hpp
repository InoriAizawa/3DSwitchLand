#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class BiquadFilterCoefs; } }

// 0xa bytes, as far as is known
class nn::snd::BiquadFilterCoefs
{
public:
    s16 mB0; // 0
    s16 mB1; // 2
    s16 mB2; // 4
    s16 mA1; // 6
    s16 mA2; // 8
};
