#pragma once

#include "Types.hpp"

class BiquadFilterCoefficients;
namespace nw { namespace snd { namespace internal { class BiquadFilterBpf2048; } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::BiquadFilterBpf2048
{
public:
    virtual ~BiquadFilterBpf2048(); // 002C0E1C v00
    virtual void getCoefficients(s32 type, BiquadFilterCoefficients* coefficients, s32 unused, f32 value); // 0033FB40 v08

};
