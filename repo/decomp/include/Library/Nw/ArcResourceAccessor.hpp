#pragma once

#include "Library/Nw/ArcHandle.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/ResourceAccessor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace font { class ResFont; } }
namespace nw { namespace lyt { class ArcResourceAccessor; } }
namespace nw { namespace lyt { class TextureInfo; } }

// Finds a layout's files in an archive and remembers the fonts and textures it made of them.
// 0x13c bytes, as far as is known
class nw::lyt::ArcResourceAccessor : public nw::lyt::ResourceAccessor
{
public:
    ArcResourceAccessor(); // 002B683C
    virtual void* getResource(u32 type, const char* name, u32* size); // 002B6790 v08
    virtual nw::font::ResFont* getFont(const char* name); // 002B67E8 v0C
    virtual nw::lyt::TextureInfo getTexture(const char* name); // 002B671C v10

    nw::lyt::ArcHandle mHandle; // 4
    s32 unk20; // 20
    nw::ut::internal::LinkListImpl mFonts; // 24
    nw::ut::internal::LinkListImpl mTextures; // 30
    char16 mRootDir[64]; // 3C
    char16 mNameBuffer[64]; // BC
};
