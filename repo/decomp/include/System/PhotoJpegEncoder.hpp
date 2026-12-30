#pragma once

#include "Library/Nn/JpegPixelFormat.hpp"
#include "System/PhotoEncoderSet.hpp"
#include "Types.hpp"

// Encodes one picture, with a lower quality again until it fits.
// 0x98 bytes, as far as is known
class PhotoJpegEncoder : public PhotoEncoder
{
public:
    PhotoJpegEncoder(void* image, JpegPixelFormat pixelFormat, s32 width, s32 height); // 002FA934
    ~PhotoJpegEncoder(); // 002FA9E4
    bool encode(bool isTwl); // 002FA5A0
    bool setMakerNote(void* makerNote); // 002FF720

    void* mImage; // 7C
    JpegPixelFormat mPixelFormat; // 80
    u8 unk81[0x3];
    s32 mWidth; // 84
    s32 mHeight; // 88
    void* mOutput; // 8C
    u32 mOutputCapacity; // 90
    u32 mOutputSize; // 94
};
