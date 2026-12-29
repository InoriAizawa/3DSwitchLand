#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class TextureFormatInfo; } }

// 0x14 bytes, as far as is known
class nw::lyt::TextureFormatInfo
{
public:
    s32 mFormat; // 0
    s32 mGlFormat; // 4
    s32 mGlType; // 8
    u16 mMinSize; // C
    u8 unkE[0x2];
    bool mIsCompressed; // 10
    u8 unk11[0x3];
};
