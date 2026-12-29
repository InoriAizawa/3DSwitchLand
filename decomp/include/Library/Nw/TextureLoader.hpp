#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class TextureImageResource; } }
namespace nw { namespace lyt { class TextureInfo; } }

// 0xc bytes, as far as is known
class nw::lyt::TextureImageResource
{
public:
    void* mImage; // 0
    void* mImageBlock; // 4
    u32* mImageSize; // 8
};

// 0x14 bytes, as far as is known
class nw::lyt::TextureInfo
{
public:
    s32 mTexture; // 0
    void* mAddress; // 4
    u16 mWidth; // 8
    u16 mHeight; // A
    u16 mBufferWidth; // C
    u16 mBufferHeight; // E
    u8 mFormat; // 10
    u8 unk11[0x3];
};

namespace nw { namespace lyt { void loadTexture(nw::lyt::TextureInfo* out, void* data, u32 size, s32 loadFlag); } } // 002B4FB0
namespace nw { namespace lyt { bool parseTextureImage(nw::lyt::TextureImageResource* out, void* data, u32 size); } } // 002B52F4
