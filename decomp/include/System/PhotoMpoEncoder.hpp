#pragma once

#include "Library/Nn/JpegPixelFormat.hpp"
#include "System/PhotoEncoderSet.hpp"
#include "Types.hpp"

// Encodes the pictures of both eyes into one file (MPO), with a lower quality again until it fits.
// 0x9c bytes, as far as is known
class PhotoMpoEncoder : public PhotoEncoder
{
public:
    PhotoMpoEncoder(void* imageLeft, void* imageRight, JpegPixelFormat pixelFormat, s32 width, s32 height); // 0030307C
    ~PhotoMpoEncoder(); // 00219030
    bool setMakerNote(void* makerNote); // 002FF784
    bool encode(); // 00302C90

    void* mImageLeft; // 7C
    void* mImageRight; // 80
    JpegPixelFormat mPixelFormat; // 84
    u8 unk85[0x3];
    s32 mWidth; // 88
    s32 mHeight; // 8C
    void* mOutput; // 90
    u32 mOutputCapacity; // 94
    u32 mOutputSize; // 98
};
