#pragma once


namespace nw { namespace gfx { class UnbufferedMaterialActivator; } }
namespace nw { namespace os { class IAllocator; } }

// 0x8 bytes, as far as is known
class nw::gfx::UnbufferedMaterialActivator
{
public:
    virtual ~UnbufferedMaterialActivator(); // 002A7820 v00
    static nw::gfx::UnbufferedMaterialActivator* create(nw::os::IAllocator* allocator); // 002A77E8

    nw::os::IAllocator* mAllocator; // 4
};
