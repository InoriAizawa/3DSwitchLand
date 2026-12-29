#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace font { class ResFont; } }
namespace nw { namespace lyt { class ResourceAccessor; } }
namespace nw { namespace lyt { class TextureInfo; } }

// 0x4 bytes, as far as is known
class nw::lyt::ResourceAccessor
{
public:
    ResourceAccessor(); // 002B5C3C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void* getResource(u32 type, const char* name, u32* size) { return NULL; } // v08
    virtual nw::font::ResFont* getFont(const char* name) { return NULL; } // v0C
    virtual nw::lyt::TextureInfo getTexture(const char* name); // v10
    virtual nw::lyt::TextureInfo loadTexture(const char* name); // 002B5AE4 v14
    virtual nw::font::ResFont* loadFont(const char* name); // 002B5B88 v18

};
