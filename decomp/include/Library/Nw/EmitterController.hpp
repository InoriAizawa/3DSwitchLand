#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class EmitterController; } }

// What the game can change of a running emitter; the ratios count in 256ths.
// 0x18 bytes, as far as is known
class nw::eft::EmitterController
{
public:
    s32 mEmissionRatio; // 0
    s32 mIntervalRatio; // 4
    s32 mLifeRatio; // 8
    void* mPreCalcCallback; // C
    void* mParticleCallback; // 10
    void* mChildCallback; // 14
};
