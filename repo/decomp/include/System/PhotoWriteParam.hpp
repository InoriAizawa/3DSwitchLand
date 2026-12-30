#pragma once

#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/JpegSampling.hpp"
#include "System/PhotoWriteParamBase.hpp"
#include "Types.hpp"

// What to write a photo with: the pictures, their size and format, the quality and the maker note.
// 0x38 bytes, as far as is known
class PhotoWriteParam : public PhotoWriteParamBase
{
public:
    PhotoWriteParam(); // 0030274C
    ~PhotoWriteParam(); // 003027E0
    void setStereo(bool isStereo); // 0021B1C0
    void setImages(void* imageLeft, void* imageRight, s32 width, s32 height, JpegPixelFormat pixelFormat); // 00302724
    s32 check(); // 00374998

    s32 mQuality; // 14
    JpegSampling mSampling; // 18
    u8 unk19[0x3];
    void* mImageLeft; // 1C
    void* mImageRight; // 20
    s32 mWidth; // 24
    s32 mHeight; // 28
    JpegPixelFormat mPixelFormat; // 2C
    u8 unk2D[0x3];
    f32 unk30; // 30
    const char16* mPath; // 34
};
