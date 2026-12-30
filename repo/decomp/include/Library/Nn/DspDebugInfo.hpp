#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class DspDebugInfo; } }

// 0x260 bytes, as far as is known
class nn::snd::DspDebugInfo
{
public:
    u8 unk0[0x8];
    s32 mDspCycles; // 8
    u8 unkC[0x254];
};
