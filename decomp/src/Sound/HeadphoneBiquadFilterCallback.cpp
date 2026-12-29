#include "Sound/HeadphoneBiquadFilterCallback.hpp"

#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003A87DC[];

void HeadphoneBiquadFilterCallback::vf00()
{

}

void HeadphoneBiquadFilterCallback::getCoefficients(s32 type, BiquadFilterCoefficients* coefficients)
{
    s32 v = (type + (type - 64) * 4 - 64) * 2 + (s32)data_003A87DC;
    coefficients->unk0 = field<s32>(v, 0x0);
    coefficients->unk4 = field<s32>(v, 0x4);
    coefficients->unk8 = field<u16>(v, 0x8);
}
