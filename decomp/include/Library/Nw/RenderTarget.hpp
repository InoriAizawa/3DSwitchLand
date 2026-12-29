#pragma once

#include "Library/Nw/FrameBufferObjectSend.hpp"
#include "Library/Nw/RenderTargetDescription.hpp"
#include "Types.hpp"

namespace nn { namespace gr { class RenderBuffer; } }
namespace nw { namespace gfx { class RenderTarget; } }
namespace nw { namespace os { class IAllocator; } }

// 0x48 bytes, as far as is known
class nw::gfx::RenderTarget
{
public:
    RenderTarget(nw::os::IAllocator* allocator, nn::gr::RenderBuffer* renderBuffer, s32 height, s32 width); // 002DE414
    virtual ~RenderTarget(); // 002DE534 v00
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual nw::gfx::RenderTargetDescription* getDescription(); // 0036E5E4 v0C
    virtual nw::gfx::FrameBufferObject* getFrameBufferObject(); // 0036E5EC v10

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::RenderTargetDescription mDescription; // 8
    nw::gfx::FrameBufferObject mFrameBufferObject; // 28
};
