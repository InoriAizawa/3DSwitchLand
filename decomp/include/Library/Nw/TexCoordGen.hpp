#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class TexCoordGen; } }

// 0x4 bytes, as far as is known
class nw::lyt::TexCoordGen
{
public:
    u8 unk0[0x1];
    u8 mSource; // 1
    u8 unk2[0x2];
};
