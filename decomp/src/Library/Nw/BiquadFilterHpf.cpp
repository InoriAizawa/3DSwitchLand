#include "Library/Nw/BiquadFilterHpf.hpp"

#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Sound/HeadphoneBiquadFilterCallback.hpp"
#include "Types.hpp"

extern BiquadFilterCoefficients sBiquadFilterHpfTable[97];

nw::snd::internal::BiquadFilterHpf::~BiquadFilterHpf()
{

}

void nw::snd::internal::BiquadFilterHpf::getCoefficients(s32 type, BiquadFilterCoefficients* coefficients, s32 unused, f32 value)
{
    s32 index = toInt(value * 96.0f);
    if (index > 0x60) {
        index = 0x60;
    } else if (index < 0) {
        index = 0;
    }
    memcpy(coefficients, (void*)(index * 0xA + (s32)sBiquadFilterHpfTable), 0xA);
}
