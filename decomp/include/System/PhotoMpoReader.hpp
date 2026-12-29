#pragma once

#include "Library/Nn/JpegMpoDecoderTag.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Types.hpp"

// Decodes a file with the pictures of both eyes (MPO).
// 0x6c bytes, as far as is known
class PhotoMpoReader
{
public:
    PhotoMpoReader(void* data, u32 dataSize); // 0021BE60
    virtual ~PhotoMpoReader(); // 0021BDCC v00
    s32 getHeight(); // 0021A70C
    s32 getWidth(); // 0021A748
    bool readHeader(); // 0021A784
    bool readHeader(bool isThumbnail); // 0021A78C
    bool copyPicture(s32 index, void* outData, u32 maxSize, s32* outSize); // 00302A34
    bool copyFirstPicture(void* outData, u32 maxSize, s32* outSize); // 00302B18
    s32 calcPictureSizeMax(); // 00302B88
    s32 getOriginalWidth(); // 00374CE0
    s32 getOriginalHeight(); // 00374CE8

    nn::jpeg::JpegMpoDecoder* mDecoder; // 4
    nn::jpeg::JpegMpoDecoder mDecoderBody; // 8
    void* mWorkBuffer; // 18
    void* mData; // 1C
    u32 mDataSize; // 20
    s32 mMinWidth; // 24
    s32 mMinHeight; // 28
    s32 mMaxWidth; // 2C
    s32 mMaxHeight; // 30
    s32 mThumbnailMinWidth; // 34
    s32 mThumbnailMinHeight; // 38
    s32 mThumbnailMaxWidth; // 3C
    s32 mThumbnailMaxHeight; // 40
    s32 mStride; // 44
    s32 mMaxShrinkShift; // 48
    s32 mThumbnailMaxShrinkShift; // 4C
    bool mIsShrinkEnabled; // 50
    bool mIsThumbnailShrinkEnabled; // 51
    bool mIsImageOwner; // 52
    u8 unk53[0x1];
    void* mImageLeft; // 54
    void* mImageRight; // 58
    u32 mImageSize; // 5C
    u32 mDecodedSize; // 60
    JpegPixelFormat mPixelFormat; // 64
    u8 unk65[0x3];
    s32 mShrinkShift; // 68
};
