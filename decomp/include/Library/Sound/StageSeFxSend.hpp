#pragma once

#include "Types.hpp"

namespace al { class StageSeFxSend; }

// 0x8 bytes, as far as is known
class al::StageSeFxSend
{
public:
    s32 mAreaArg; // 0
    f32 mFxSend; // 4
};
