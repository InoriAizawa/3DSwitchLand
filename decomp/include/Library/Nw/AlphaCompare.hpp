#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class AlphaCompare; } }

// 0x8 bytes, as far as is known
class nw::lyt::AlphaCompare
{
public:
    u8 mFunc; // 0
    u8 unk1[0x3];
    f32 mReference; // 4
};
