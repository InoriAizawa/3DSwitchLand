#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class Blend; } }
namespace nn { namespace gr { class RenderState; } }

// 0x10 bytes, as far as is known
class nn::gr::Blend
{
public:
    u32* makeCommand(u32* command, bool updatesAccess); // 0028A5E4

    bool mIsEnabled; // 0
    u8 mEquationRgb; // 1
    u8 mEquationAlpha; // 2
    u8 mSrcFactorRgb; // 3
    u8 mSrcFactorAlpha; // 4
    u8 mDstFactorRgb; // 5
    u8 mDstFactorAlpha; // 6
    u8 mConstantRed; // 7
    u8 mConstantGreen; // 8
    u8 mConstantBlue; // 9
    u8 mConstantAlpha; // A
    u8 unkB[0x1];
    nn::gr::RenderState* mRenderState; // C
};
