#pragma once

#include "Types.hpp"

class BiquadFilterCoefficients;
namespace nw { namespace snd { namespace internal { class BiquadFilterBpf1024; } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::BiquadFilterBpf1024
{
public:
    virtual ~BiquadFilterBpf1024(); // 002C0E18 v00
    virtual void getCoefficients(s32 type, BiquadFilterCoefficients* coefficients, s32 unused, f32 value); // 0033FAEC v08

};
