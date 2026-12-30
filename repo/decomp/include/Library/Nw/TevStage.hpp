#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class TevStage; } }

// 0xc bytes, as far as is known
class nw::lyt::TevStage
{
public:
    u32 mColorCombine; // 0
    u32 mAlphaCombine; // 4
    u32 mConstColorSelection; // 8
};
