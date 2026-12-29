#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class LowPassFilterCoefs; } }

// 0x4 bytes, as far as is known
class nn::snd::LowPassFilterCoefs
{
public:
    s16 mB0; // 0
    s16 mA1; // 2
};
