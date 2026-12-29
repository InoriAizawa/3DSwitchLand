#pragma once

#include "Types.hpp"

class BiquadFilterCoefficients;
namespace nw { namespace snd { namespace internal { class BiquadFilterLpf; } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::BiquadFilterLpf
{
public:
    virtual ~BiquadFilterLpf(); // 002BFF20 v00
    virtual void getCoefficients(s32 type, BiquadFilterCoefficients* coefficients, s32 unused, f32 value); // 0033EBEC v08

};
