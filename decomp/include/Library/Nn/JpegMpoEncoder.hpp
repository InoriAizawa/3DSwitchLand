#pragma once

#include "Library/Nn/JpegEncoderMcu.hpp"
#include "Library/Nn/JpegError.hpp"
#include "Library/Nn/JpegExif.hpp"
#include "Library/Nn/JpegMpType.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/JpegSampling.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class HiddenMiiReader;
class MiiIconDrawer;
class MiiTextureHolder;
struct S_001FBC8C;
struct S_001FBE74_6D8;
struct S_001FBE74_6F8;
struct S_001FBE74_708;
struct S_001FBE74_718;
struct S_001FBE74_A7C;
struct S_001FBE74_A80;
struct S_001FBE74_A98;
struct S_001FBE74_A9C;
struct S_001FBE74_AB8;
struct S_001FBFB0;
struct S_001FC030_0;
struct S_001FC030_40;
struct S_001FCF10_334;
struct S_001FD0BC_330;
struct S_001FD0BC_334;
struct S_001FDCE0_10;
struct S_001FDCE0_202C;
struct S_001FDCE0_2038;
struct S_001FDCE0_2050;
struct S_001FDCE0_20BC;
struct S_001FDCE0_20C8;
struct S_001FDCE0_54;
namespace al { class MiiSystem; }
namespace nn { namespace jpeg { class ExifJpegEncoder; } }
namespace nn { namespace jpeg { class JpegEncoder; } }
namespace nn { namespace jpeg { class JpegMpoEncoder; } }
namespace nn { namespace jpeg { class ThumbnailWork; } }

// 0x4 bytes, as far as is known
struct S_001FD0BC_334
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001FD0BC_330
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001FBE74_718
{
    u8 unk0[0x8];
};

// 0x8 bytes, as far as is known
struct S_001FBE74_6D8
{
    u8 unk0[0x8];
};

// 0x8 bytes, as far as is known
struct S_001FBE74_6F8
{
    u8 unk0[0x8];
};

// 0x8 bytes, as far as is known
struct S_001FBE74_708
{
    u8 unk0[0x8];
};

// 0x4 bytes, as far as is known
struct S_001FBE74_A80
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001FBE74_A98
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_001FBE74_AB8
{
    u8 unk0[0x8];
};

// 0x10 bytes, as far as is known
struct S_001FBE74_A7C
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3; // 3
    u8 unk4[0xc];
};

// 0x4 bytes, as far as is known
struct S_001FDCE0_10
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_001FDCE0_54
{
    u8 unk0[0xc];
};

// 0x2cc bytes, as far as is known
struct S_001FBC8C
{
    S_001FBC8C* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC[0xc];
    s32 unk18; // 18
    u8 unk1C[0xc];
    s32 unk28; // 28
    s32 unk2C; // 2C
    u8 unk30[0x14];
    sead::Matrix34f unk44; // 44
    u8 unk74[0x258];
};

// 0xc bytes, as far as is known
struct S_001FC030_40
{
    s32 unk0; // 0
    s32 unk4; // 4
    nn::jpeg::ExifJpegEncoder* unk8; // 8
};

// 0x325 bytes, as far as is known
struct S_001FC030_0
{
    u8 unk0[0x324];
    s8 unk324; // 324
};

// Starts the Mii library and holds what makes pictures of Miis.
// 0x24 bytes, as far as is known
class al::MiiSystem
{
public:
    MiiSystem(); // 001EC050
    void initialize(); // 001EBF28
    void createParts(); // 001EBFEC
    void finalize(); // 001EBFA8
    void destroy(); // 001FBB28

    bool mIsInitializing; // 0
    bool mIsInitialized; // 1
    bool mIsPartsCreated; // 2
    bool mIsDatabaseRecreated; // 3
    u8 unk4[0x4];
    s32 mResourceSize; // 8
    void* mResource; // C
    void* mWorkBuffer; // 10
    u8 unk14[0x4];
    MiiIconDrawer* mIconDrawer; // 18
    HiddenMiiReader* mHiddenMiiReader; // 1C
    MiiTextureHolder* mTextureHolder; // 20
};

// 0x4 bytes, as far as is known
struct S_001FCF10_334
{
    u8 unk0; // 0
    u8 unk1[0x3];
};

// 0x4 bytes, as far as is known
struct S_001FDCE0_202C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001FDCE0_2050
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001FDCE0_2038
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001FDCE0_20BC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001FDCE0_20C8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001FBE74_A9C
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_001FBFB0
{
    u8 unk0[0x13];
    u8 unk13; // 13
};

// Writes a baseline JPEG picture; for a thumbnail that is all it takes. A thumbnail's blocks are first shrunk from the full picture into mShrunkMcu, as RGB565, and then read from there.
// 0x69c bytes, as far as is known
class nn::jpeg::JpegEncoder
{
public:
    void readYuyvMcu444(s32 mcuX, s32 mcuY); // 00236AE4
    void readYuyvMcu420(s32 mcuX, s32 mcuY); // 00236BD0
    void readYuyvMcu422(s32 mcuX, s32 mcuY); // 00236DB0
    void readRgb565Mcu444(s32 mcuX, s32 mcuY); // 00236E84
    void readRgb565Mcu420(s32 mcuX, s32 mcuY); // 00236F98
    void readRgb565Mcu422(s32 mcuX, s32 mcuY); // 00237124
    void readRgb565BlockMcu444(s32 mcuX, s32 mcuY); // 00237228
    void readRgb565BlockMcu420(s32 mcuX, s32 mcuY); // 00237358
    void readRgb565BlockMcu422(s32 mcuX, s32 mcuY); // 00237540
    void readRgb888Mcu444(s32 mcuX, s32 mcuY); // 00237678
    void readRgb888Mcu420(s32 mcuX, s32 mcuY); // 00237798
    void readRgb888Mcu422(s32 mcuX, s32 mcuY); // 00237934
    void readBgr888BlockMcu444(s32 mcuX, s32 mcuY); // 00237A44
    void readBgr888BlockMcu420(s32 mcuX, s32 mcuY); // 00237B78
    void readBgr888BlockMcu422(s32 mcuX, s32 mcuY); // 00237D70
    void readRgba8888Mcu444(s32 mcuX, s32 mcuY); // 00237EB4
    void readRgba8888Mcu420(s32 mcuX, s32 mcuY); // 00237FC8
    void readRgba8888Mcu422(s32 mcuX, s32 mcuY); // 00238158
    void readAbgr8888BlockMcu444(s32 mcuX, s32 mcuY); // 0023825C
    void readAbgr8888BlockMcu420(s32 mcuX, s32 mcuY); // 00238388
    void readAbgr8888BlockMcu422(s32 mcuX, s32 mcuY); // 00238574
    void readBgr888Mcu444(s32 mcuX, s32 mcuY); // 002386AC
    void readBgr888Mcu420(s32 mcuX, s32 mcuY); // 002387CC
    void readBgr888Mcu422(s32 mcuX, s32 mcuY); // 00238968
    void readAbgr8888Mcu444(s32 mcuX, s32 mcuY); // 00238A78
    void readAbgr8888Mcu420(s32 mcuX, s32 mcuY); // 00238B8C
    void readAbgr8888Mcu422(s32 mcuX, s32 mcuY); // 00238D1C
    void readShrunkYuyv(s32 mcuX, s32 mcuY); // 001FD0BC
    void readShrunkRgb565(s32 mcuX, s32 mcuY); // 001FD554
    void readShrunkRgb565Block(s32 mcuX, s32 mcuY); // 001FDB08
    void readShrunkRgb888(s32 mcuX, s32 mcuY); // 001FCBA4
    void readShrunkBgr888Block(s32 mcuX, s32 mcuY); // 001FD6D8
    void readShrunkRgba8888(s32 mcuX, s32 mcuY); // 001FCF10
    void readShrunkAbgr8888Block(s32 mcuX, s32 mcuY); // 001FD8F4
    void readShrunkBgr888(s32 mcuX, s32 mcuY); // 001FC9E8
    void readShrunkAbgr8888(s32 mcuX, s32 mcuY); // 001FCD5C
    bool setUp(void* output, u32 outputSize, void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, s32 stride, nn::jpeg::EncodeParam* param); // 001FD230
    void startBits(); // 0023686C
    void finishBits(); // 002368A8
    s32 encode(); // 00239038
    bool encodeBlock(nn::jpeg::EncoderComponent* component); // 002368D4

    s16 mLumaBlocks[4][64]; // 0
    s16 mCbBlock[64]; // 200
    s16 mCrBlock[64]; // 280
    void* mReadMcu; // 300
    u8 mLumaBlockNum; // 304
    u8 mMcuNumX; // 305
    u8 mMcuNumY; // 306
    bool mIsHuffmanTableOmitted; // 307
    u8* mPicture; // 308
    u16 mWidth; // 30C
    u16 mHeight; // 30E
    u8* mOutput; // 310
    u32 mSize; // 314
    u32 mOutputSize; // 318
    s32 mLastBits; // 31C
    u8 mFreeBits; // 320
    u8 mQuality; // 321
    u8 mSamplingH; // 322
    u8 mSamplingV; // 323
    JpegError mError; // 324
    JpegSampling mSampling; // 325
    JpegPixelFormat mPixelFormat; // 326
    u8 unk327[0x1];
    s32 mStride; // 328
    void* mReadShrunkMcu; // 32C
    u16* mShrunkMcu; // 330
    u8* mFullPicture; // 334
    u16 mFullWidth; // 338
    u16 mFullHeight; // 33A
    s32 mFullStride; // 33C
    nn::jpeg::EncoderComponent* mComponent; // 340
    u8* mAcSizes; // 344
    u32* mAcCodes; // 348
    s32 mBitCount; // 34C
    u32 mBits; // 350
    u8* mBitPosition; // 354
    u8* mOutputLast; // 358
    s32 mRowSkips[3][2]; // 35C
    s32 mRowSize24Bit; // 374
    nn::jpeg::EncoderComponent mLuma; // 378
    nn::jpeg::EncoderComponent mCb; // 404
    nn::jpeg::EncoderComponent mCr; // 490
    u8 mLumaQuantTable[64]; // 51C
    u8 mChromaQuantTable[64]; // 55C
    u16 mLumaScales[64]; // 59C
    u16 mChromaScales[64]; // 61C
};

// The part of the output buffer where the thumbnail is made before anything else is written.
// 0x89c bytes, as far as is known
class nn::jpeg::ThumbnailWork
{
public:
    u16 mMcu[256]; // 0
    nn::jpeg::JpegEncoder mEncoder; // 200
};

// What the program uses to encode JPEG and MPO pictures.
// 0x100 bytes, as far as is known
class nn::jpeg::JpegMpoEncoder
{
public:
    bool initialize(void* workBuffer, u32 size, s32 maxPictureNum); // 001FBE74
    void setUserData(void* data, s32 size, s32 index); // 001FBF78
    void setFirstUserData(void* data, s32 size); // 001FC030
    s32 startJpegEncoder(void* output, u32 outputSize, void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, bool hasThumbnail); // 001FC060
    static s32 getWorkBufferSize(s32 maxPictureNum); // 001FC0F0
    s32 addMpoPicture(void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, bool hasThumbnail, JpegMpType mpType, bool hasLargeThumbnailSize); // 001FC124
    s32 startMpoEncoder(void* output, u32 outputSize, void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, bool hasThumbnail, s32 pictureNum, JpegMpType mpType, bool hasImageUids, bool hasTotalFrameNum); // 001FC2D4
    void resetParam(); // 002393EC
    s32 getError(); // 00338808

    nn::jpeg::ExifJpegEncoder* mEncoder; // 0
    bool mIsInitialized; // 4
    u8 unk5[0x3];
    nn::jpeg::EncodeParam mParam; // 8
};

namespace nn { namespace jpeg { void writeDateTime(const char* dateTime); } } // 001FBFB0

extern u8 sStandardChromaQuantTable[64];
