#pragma once

#include "Types.hpp"

namespace nn { namespace jpeg { class IfdInfo; } }

// How one of the lists of tags will lie in the file.
// 0x10 bytes, as far as is known
class nn::jpeg::IfdInfo
{
public:
    u16 mTagNum; // 0
    u8 unk2[0x2];
    s32 mOffset; // 4
    s32 mSize; // 8
    s32 mNextOffset; // C
};
