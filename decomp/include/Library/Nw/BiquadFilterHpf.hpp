#pragma once

#include "Types.hpp"

class BiquadFilterCoefficients;
namespace nw { namespace snd { namespace internal { class BiquadFilterHpf; } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::BiquadFilterHpf
{
public:
    virtual ~BiquadFilterHpf(); // 002BFF1C v00
    virtual void getCoefficients(s32 type, BiquadFilterCoefficients* coefficients, s32 unused, f32 value); // 0033EBA8 v08

};
