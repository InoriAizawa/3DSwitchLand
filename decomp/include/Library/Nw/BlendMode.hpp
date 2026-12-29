#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class BlendMode; } }

// 0x4 bytes, as far as is known
class nw::lyt::BlendMode
{
public:
    u8 mBlendOp; // 0
    u8 mSrcFactor; // 1
    u8 mDstFactor; // 2
    u8 mLogicOp; // 3
};
