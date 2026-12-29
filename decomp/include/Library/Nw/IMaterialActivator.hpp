#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class IMaterialActivator; } }

// 0x8 bytes, as far as is known
class nw::gfx::IMaterialActivator
{
public:
    void finalize(); // 0022F7F8

    u8 unk0[0x8];
};
