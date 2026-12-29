#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class ResHermiteKey; } }

// 0xc bytes, as far as is known
class nw::lyt::ResHermiteKey
{
public:
    f32 mFrame; // 0
    f32 mValue; // 4
    f32 mSlope; // 8
};
