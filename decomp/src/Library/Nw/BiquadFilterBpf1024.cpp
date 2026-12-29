#include "Library/Nw/BiquadFilterBpf1024.hpp"

#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Sound/HeadphoneBiquadFilterCallback.hpp"
#include "Types.hpp"

extern BiquadFilterCoefficients sBiquadFilterBpf1024Table[93];

nw::snd::internal::BiquadFilterBpf1024::~BiquadFilterBpf1024()
{

}

void nw::snd::internal::BiquadFilterBpf1024::getCoefficients(s32 type, BiquadFilterCoefficients* coefficients, s32 unused, f32 value)
{
    s32 index = toInt((2.0f - value) * value * 92.0f);
    if (index > 0x5C) {
        index = 0x5C;
    } else if (index < 0) {
        index = 0;
    }
    memcpy(coefficients, (void*)(index * 0xA + (s32)sBiquadFilterBpf1024Table), 0xA);
}
