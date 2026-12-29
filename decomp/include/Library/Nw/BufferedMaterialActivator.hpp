#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class BufferedMaterialActivator; } }
namespace nw { namespace os { class IAllocator; } }

// For the models whose materials have several buffers.
// 0x8 bytes, as far as is known
class nw::gfx::BufferedMaterialActivator
{
public:
    virtual ~BufferedMaterialActivator(); // 0022F7F4 v00
    static nw::gfx::BufferedMaterialActivator* create(nw::os::IAllocator* allocator); // 002A3BB0

    u8 unk4[0x4];
};
