#pragma once

#include "Types.hpp"

class BiquadFilterCoefficients;
namespace nw { namespace snd { namespace internal { class BiquadFilterBpf512; } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::BiquadFilterBpf512
{
public:
    virtual ~BiquadFilterBpf512(); // 002BFFC0 v00
    virtual void getCoefficients(s32 type, BiquadFilterCoefficients* coefficients, s32 unused, f32 value); // 0033FA50 v08

};
