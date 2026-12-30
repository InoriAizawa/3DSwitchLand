#pragma once

#include "Library/Nn/JpegMpoDecoderTag.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Types.hpp"

namespace nn { namespace fnd { class DateTime; } }

// Decodes a JPEG file, shrunk by a power of two if it is larger than wanted.
// 0x68 bytes, as far as is known
class PhotoJpegReader
{
public:
    PhotoJpegReader(void* data, u32 dataSize); // 0021C2BC
    virtual ~PhotoJpegReader(); // 0021BF3C v00
    s32 getHeight(); // 0021A63C
    s32 getWidth(); // 0021A678
    bool getDateTime(nn::fnd::DateTime* outDateTime); // 0021A6B4
    void* getMakerNote(); // 002194FC
    s32 getOriginalHeight(); // 0021DEB8
    s32 getOriginalWidth(); // 0021DEEC
    bool readHeader(bool isThumbnail); // 002FA0B8
    bool decode(JpegPixelFormat pixelFormat); // 002FA28C
    bool readHeader(); // 002FA1B0
    s32 getUserDataSize(); // 00338758
    void* getUserData(); // 003387B0
    const char* getSoftware(); // 00338704
    bool readMakerNote(u8* makerNote); // 003745CC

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
    void* mImage; // 54
    u32 mImageSize; // 58
    u32 mDecodedSize; // 5C
    JpegPixelFormat mPixelFormat; // 60
    u8 unk61[0x3];
    s32 mShrinkShift; // 64
};
