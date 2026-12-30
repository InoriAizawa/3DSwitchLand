#pragma once

#include "Library/Nn/ExifType.hpp"
#include "Types.hpp"

namespace nn { namespace jpeg { class GpsTagSource; } }

// Where a GPS tag's value comes from: the flag and the data at these offsets in GpsInfo.
// 0x8 bytes, as far as is known
class nn::jpeg::GpsTagSource
{
public:
    u16 mTag; // 0
    u8 mIndex; // 2
    ExifType mType; // 3
    u8 mCount; // 4
    u8 mFlagOffset; // 5
    u8 mDataOffset; // 6
    u8 unk7[0x1];
};
