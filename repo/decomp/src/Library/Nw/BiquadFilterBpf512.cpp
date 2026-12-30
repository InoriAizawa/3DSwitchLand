#include "Library/Nw/BiquadFilterBpf512.hpp"

#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Sound/HeadphoneBiquadFilterCallback.hpp"
#include "Types.hpp"

extern BiquadFilterCoefficients sBiquadFilterBpf512Table[122];

nw::snd::internal::BiquadFilterBpf512::~BiquadFilterBpf512()
{

}

void nw::snd::internal::BiquadFilterBpf512::getCoefficients(s32 type, BiquadFilterCoefficients* coefficients, s32 unused, f32 value)
{
    s32 index = toInt((2.0f - value) * value * 121.0f);
    if (index > 0x79) {
        index = 0x79;
    } else if (index < 0) {
        index = 0;
    }
    memcpy(coefficients, (void*)(index * 0xA + (s32)sBiquadFilterBpf512Table), 0xA);
}
