#pragma once

#include "Library/Nn/ExifTagId.hpp"
#include "Library/Nn/ExifType.hpp"
#include "Types.hpp"

namespace nn { namespace jpeg { class EncodedTag; } }

// A tag that will be written into a picture's Exif or MPF data, if its size is not 0.
// 0xc bytes, as far as is known
class nn::jpeg::EncodedTag
{
public:
    u32 mSize; // 0
    void* mData; // 4
    ExifTagId mTag; // 8
    ExifType mType; // A
    bool mIsDataSeparate; // B
};
