#pragma once

#include "Library/Nw/ArcResourceAccessor.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class LayoutResourceAccessor; }
namespace al { class Resource; }
namespace nw { namespace font { class ResFont; } }
namespace nw { namespace lyt { class TextureInfo; } }

// 0x14c bytes
class al::LayoutResourceAccessor : public nw::lyt::ArcResourceAccessor
{
public:
    LayoutResourceAccessor(const char* archiveName); // 001CA26C
    virtual void* getResource(u32 type, const char* name, u32* size); // 001C9F38 v08
    virtual nw::font::ResFont* getFont(const char* name); // 0024FE90 v0C
    virtual nw::lyt::TextureInfo loadTexture(const char* name); // 001CA0D4 v14
    s32 getAnimNum(); // 00332620
    void* findLayoutData(); // 001CA1F4
    void* getAnimByIndex(sead::BufferedSafeString* outName, s32 index, u32* outSize); // 001CA174

    sead::SafeString mName; // 13C
    sead::SafeString* mArchivePath; // 144
    al::Resource* mResource; // 148
};
