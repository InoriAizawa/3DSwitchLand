#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class BlendOperation; } }

// 0x8 bytes, as far as is known
class nw::gfx::BlendOperation
{
public:
    u8 unk0[0x4];
    bool mCanBlend; // 4
    bool mNeedsNormalization; // 5
    u8 unk6[0x2];
};
