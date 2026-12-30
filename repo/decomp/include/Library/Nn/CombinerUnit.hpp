#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class CombinerUnit; } }

// 0x18 bytes, as far as is known
class nn::gr::CombinerUnit
{
public:
    u8 mCombineRgb; // 0
    u8 mOperandsRgb[3]; // 1
    u8 mSourcesRgb[3]; // 4
    u8 mScaleRgb; // 7
    u8 mBufferInputRgb; // 8
    u8 mCombineAlpha; // 9
    u8 mOperandsAlpha[3]; // A
    u8 mSourcesAlpha[3]; // D
    u8 mScaleAlpha; // 10
    u8 mBufferInputAlpha; // 11
    u8 mConstantRed; // 12
    u8 mConstantGreen; // 13
    u8 mConstantBlue; // 14
    u8 mConstantAlpha; // 15
    u16 mRegister; // 16
};
