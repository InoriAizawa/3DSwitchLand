#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class TextureMapperCommands; } }

// 0x8 bytes, as far as is known
class nw::gfx::TextureMapperCommands
{
public:
    s32 mSize; // 0
    u32* mCommands; // 4
};
