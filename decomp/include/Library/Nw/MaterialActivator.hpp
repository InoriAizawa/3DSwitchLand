#pragma once


namespace nw { namespace gfx { class MaterialActivator; } }
namespace nw { namespace os { class IAllocator; } }

// Sends materials to the graphics chip. This is the base; the buffered and the unbuffered one are for materials with and without copies of their changed parts.
// 0x8 bytes, as far as is known
class nw::gfx::MaterialActivator
{
public:
    virtual ~MaterialActivator(); // 002A7B8C v00

    nw::os::IAllocator* mAllocator; // 4
};
