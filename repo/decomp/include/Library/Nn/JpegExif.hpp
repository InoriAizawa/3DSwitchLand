#pragma once

#include "Library/Nn/JpegDecodeMcuRgb888.hpp"
#include "Library/Nn/JpegSampling.hpp"
#include "Types.hpp"

struct S_001FE5D8_2248;
struct S_001FE5D8_2254;
struct S_001FE5D8_2260;
struct S_001FE5D8_226C;
struct S_001FE5D8_2278;
struct S_001FE5D8_2284;
struct S_001FE5D8_229C;
namespace nn { namespace jpeg { class EncodeParam; } }
namespace nn { namespace jpeg { class EncodedTag; } }
namespace nn { namespace jpeg { class GpsInfo; } }
namespace nn { namespace jpeg { class JpegDecoder; } }
namespace nn { namespace jpeg { class TagData; } }

// 0x4 bytes, as far as is known
struct S_001FE5D8_2260
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001FE5D8_226C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001FE5D8_2248
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3; // 3
};

// 0x4 bytes, as far as is known
struct S_001FE5D8_2254
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001FE5D8_2278
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001FE5D8_2284
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001FE5D8_229C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
class nn::jpeg::TagData
{
public:
    void* mData; // 0
    s32 mSize; // 4
};

// What the caller may set before it encodes a picture. Bit 31 of mFlags leaves out the Exif data, bit 30 the Huffman tables.
// 0xf8 bytes, as far as is known
class nn::jpeg::EncodeParam
{
public:
    u16 mDependentImage1; // 0
    u16 mDependentImage2; // 2
    u16 mOrientation; // 4
    bool mHasOrientation; // 6
    u8 unk7[0x1];
    s32 mThumbnailWidth; // 8
    s32 mThumbnailHeight; // C
    s32 mStride; // 10
    u32 mFlags; // 14
    nn::jpeg::TagData mUserData[4]; // 18
    void* mDsiData; // 38
    const char* mSoftware; // 3C
    nn::jpeg::GpsInfo* mGpsInfo; // 40
    char mDateTime[20]; // 44
    char mImageUid[33]; // 58
    bool mHasImageUid; // 79
    bool mHasDateTime; // 7A
    JpegSampling mThumbnailSampling; // 7B
    bool mIsDependentParent; // 7C
    bool mIsDependentChild; // 7D
    bool mHasRepresentativeFlag; // 7E
    bool mIsRepresentative; // 7F
    u8 unk80[0x1];
    bool mHasIndividualImageNum; // 81
    bool mHasPanOrientation; // 82
    bool mHasPanOverlapH; // 83
    bool mHasPanOverlapV; // 84
    bool mHasBaseViewpointNum; // 85
    bool mHasConvergenceAngle; // 86
    bool mHasBaselineLength; // 87
    bool mHasVerticalDivergence; // 88
    bool mHasAxisDistanceX; // 89
    bool mHasAxisDistanceY; // 8A
    bool mHasAxisDistanceZ; // 8B
    bool mHasYawAngle; // 8C
    bool mHasPitchAngle; // 8D
    bool mHasRollAngle; // 8E
    u8 unk8F[0x5];
    s32 mIndividualImageNum; // 94
    s32 mPanOrientation; // 98
    nn::jpeg::Rational mPanOverlapH; // 9C
    nn::jpeg::Rational mPanOverlapV; // A4
    s32 mBaseViewpointNum; // AC
    nn::jpeg::Rational mConvergenceAngle; // B0
    nn::jpeg::Rational mBaselineLength; // B8
    nn::jpeg::Rational mVerticalDivergence; // C0
    nn::jpeg::Rational mAxisDistanceX; // C8
    nn::jpeg::Rational mAxisDistanceY; // D0
    nn::jpeg::Rational mAxisDistanceZ; // D8
    nn::jpeg::Rational mYawAngle; // E0
    nn::jpeg::Rational mPitchAngle; // E8
    nn::jpeg::Rational mRollAngle; // F0
};

namespace nn { namespace jpeg { s32 copyDateTime(const char* dateTime, nn::jpeg::JpegDecoder* decoder, s32 a2, s32 a3); } } // 001FE580
namespace nn { namespace jpeg { bool getSoftware(nn::jpeg::TagData* software, nn::jpeg::JpegDecoder* decoder); } } // 001FFA38
namespace nn { namespace jpeg { bool setGpsTags(nn::jpeg::EncodedTag* tags, nn::jpeg::GpsInfo* gpsInfo); } } // 001FFA8C

extern u8 sMpIndexIfdEnds[3];
extern char sMpfVersion[4];
