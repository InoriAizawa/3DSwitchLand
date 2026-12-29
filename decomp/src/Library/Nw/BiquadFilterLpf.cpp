#include "Library/Nw/BiquadFilterLpf.hpp"

#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Sound/HeadphoneBiquadFilterCallback.hpp"
#include "Types.hpp"

extern BiquadFilterCoefficients sBiquadFilterLpfTable[112];

nw::snd::internal::BiquadFilterLpf::~BiquadFilterLpf()
{

}

void nw::snd::internal::BiquadFilterLpf::getCoefficients(s32 type, BiquadFilterCoefficients* coefficients, s32 unused, f32 value)
{
    s32 index = toInt(value * 111.0f);
    if (index > 0x6F) {
        index = 0x6F;
    } else if (index < 0) {
        index = 0;
    }
    memcpy(coefficients, (void*)(index * 0xA + (s32)sBiquadFilterLpfTable), 0xA);
}
