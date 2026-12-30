#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ResTextureCombiner; } }

// One of the six stages that mix textures and colors, as GPU commands. mConstantType: 0 to 5 a constant color, 6 emission, 7 ambient, 8 diffuse, 9 and 10 specular.
// 0x1c bytes, as far as is known
class nw::gfx::ResTextureCombiner
{
public:
    s32 mConstantType; // 0
    u32 mCommands[4]; // 4
    u32 mConstantColor; // 14
    u8 unk18[0x4];
};
