#pragma once

#include "Library/Nn/BitWriter.hpp"
#include "Library/Nn/ExifTagId.hpp"
#include "Library/Nn/ExifType.hpp"
#include "Types.hpp"

struct S_002365A0;
struct S_0023686C;
struct S_002368A8;
struct S_002368D4;
struct S_002368D4_344;
struct S_00236F98;
struct S_00236F98_;
struct S_00236F98__35C;
struct S_00237124;
struct S_00237358;
struct S_00237358_;
struct S_00237540;
struct S_00237798;
struct S_00237798_;
struct S_00237798__364;
struct S_00237934;
struct S_00237B78;
struct S_00237B78_;
struct S_00237D70;
struct S_00237FC8;
struct S_00237FC8_;
namespace nn { namespace jpeg { class DecodedTag; } }
namespace nn { namespace jpeg { class EncodedTag; } }
namespace nn { namespace jpeg { class EncoderComponent; } }
namespace nn { namespace jpeg { class HuffmanCodes; } }
namespace nn { namespace jpeg { class IfdEntry; } }
namespace nn { namespace jpeg { class IfdInfo; } }
namespace nn { namespace jpeg { class KnownTag; } }

// 0x10 bytes, as far as is known
struct S_002365A0
{
    u8 unk0[0x10];
};

// 0x35c bytes, as far as is known
struct S_0023686C
{
    u8 unk0[0x310];
    s32 unk310; // 310
    s32 unk314; // 314
    s32 unk318; // 318
    s32 unk31C; // 31C
    u8 unk320; // 320
    u8 unk321[0x2b];
    s32 unk34C; // 34C
    s32 unk350; // 350
    s32 unk354; // 354
    s32 unk358; // 358
};

// 0x358 bytes, as far as is known
struct S_002368A8
{
    u8 unk0[0x310];
    s32 unk310; // 310
    s32 unk314; // 314
    u8 unk318[0x4];
    s32 unk31C; // 31C
    u8 unk320; // 320
    u8 unk321[0x2b];
    s32 unk34C; // 34C
    s32 unk350; // 350
    s32 unk354; // 354
};

// 0x35c bytes, as far as is known
struct S_002368D4
{
    u8 unk0[0x340];
    nn::jpeg::EncoderComponent* unk340; // 340
    S_002368D4_344* unk344; // 344
    s32 unk348; // 348
    nn::jpeg::BitWriter unk34C; // 34C
};

// 0x360 bytes, as far as is known
struct S_00236F98_
{
    u8 unk0[0x308];
    s32 unk308; // 308
    u8 unk30C[0x50];
    s32 unk35C; // 35C
};

// 0x82 bytes, as far as is known
struct S_00236F98
{
    u16 unk0; // 0
    u8 unk2[0x7e];
    u16 unk80; // 80
};

// 0x364 bytes, as far as is known
struct S_00237124
{
    u16 unk0; // 0
    u8 unk2[0xe];
    u16 unk10; // 10
    u8 unk12[0x2f6];
    s32 unk308; // 308
    u8 unk30C[0x54];
    s32 unk360; // 360
};

// 0x32c bytes, as far as is known
struct S_00237358_
{
    u8 unk0[0x308];
    s32 unk308; // 308
    u8 unk30C[0x1c];
    s32 unk328; // 328
};

// 0x82 bytes, as far as is known
struct S_00237358
{
    u16 unk0; // 0
    u8 unk2[0x7e];
    u16 unk80; // 80
};

// 0x32c bytes, as far as is known
struct S_00237540
{
    u16 unk0; // 0
    u8 unk2[0xe];
    u16 unk10; // 10
    u8 unk12[0x2f6];
    s32 unk308; // 308
    u8 unk30C[0x1c];
    s32 unk328; // 328
};

// 0x368 bytes, as far as is known
struct S_00237798_
{
    u8 unk0[0x308];
    s32 unk308; // 308
    u8 unk30C[0x58];
    s32 unk364; // 364
};

// 0x82 bytes, as far as is known
struct S_00237798
{
    u16 unk0; // 0
    u8 unk2[0x7e];
    u16 unk80; // 80
};

// 0x36c bytes, as far as is known
struct S_00237934
{
    u16 unk0; // 0
    u8 unk2[0xe];
    u16 unk10; // 10
    u8 unk12[0x2f6];
    s32 unk308; // 308
    u8 unk30C[0x5c];
    s32 unk368; // 368
};

// 0x378 bytes, as far as is known
struct S_00237B78_
{
    u8 unk0[0x308];
    s32 unk308; // 308
    u8 unk30C[0x68];
    s32 unk374; // 374
};

// 0x82 bytes, as far as is known
struct S_00237B78
{
    u16 unk0; // 0
    u8 unk2[0x7e];
    u16 unk80; // 80
};

// 0x378 bytes, as far as is known
struct S_00237D70
{
    u16 unk0; // 0
    u8 unk2[0xe];
    u16 unk10; // 10
    u8 unk12[0x2f6];
    s32 unk308; // 308
    u8 unk30C[0x68];
    s32 unk374; // 374
};

// 0x370 bytes, as far as is known
struct S_00237FC8_
{
    u8 unk0[0x308];
    s32 unk308; // 308
    u8 unk30C[0x60];
    s32 unk36C; // 36C
};

// 0x82 bytes, as far as is known
struct S_00237FC8
{
    u16 unk0; // 0
    u8 unk2[0x7e];
    u16 unk80; // 80
};

// 0x104 bytes, as far as is known
struct S_002368D4_344
{
    u8 unk0[0x104];
};

// 0x10 bytes, as far as is known
struct S_00236F98__35C
{
    u8 unk0[0x10];
};

// 0x18 bytes, as far as is known
struct S_00237798__364
{
    u8 unk0[0x18];
};

// A tag of a picture's Exif or MPF data that has been read: what it holds still lies in the file.
// 0xc bytes, as far as is known
class nn::jpeg::DecodedTag
{
public:
    u32 mSize; // 0
    u8* mData; // 4
    ExifTagId mTag; // 8
    ExifType mType; // A
    bool mIsFound; // B
};

// A tag as it lies in the file, in the byte order of its TIFF header.
// 0xc bytes, as far as is known
class nn::jpeg::IfdEntry
{
public:
    u16 mTag; // 0
    u16 mType; // 2
    u32 mCount; // 4
    u32 mValue; // 8
};

// A tag that the decoder keeps, with its place in the list of read tags.
// 0x4 bytes, as far as is known
class nn::jpeg::KnownTag
{
public:
    u8 mIndex; // 0
    ExifType mType; // 1
    ExifTagId mTag; // 2
};

// One of the color channels while it is encoded: a quantized block, the last DC value and the Huffman tables.
// 0x8c bytes, as far as is known
class nn::jpeg::EncoderComponent
{
public:
    s16 mCoefs[64]; // 0
    s32 mLastDc; // 80
    nn::jpeg::HuffmanCodes* mDcTable; // 84
    nn::jpeg::HuffmanCodes* mAcTable; // 88
};

namespace nn { namespace jpeg { s32 layOutIfds(nn::jpeg::EncodedTag* tags, nn::jpeg::IfdInfo* ifds, u8* ifdEnds, s32 ifdNum, s32 firstTag, s32 lastTag); } } // 002365A0
namespace nn { namespace jpeg { bool keepTag(nn::jpeg::DecodedTag* tags, nn::jpeg::DecodedTag* tag, nn::jpeg::KnownTag* knownTags, s32 knownTagNum); } } // 00236668
namespace nn { namespace jpeg { bool readIfdEntry(nn::jpeg::DecodedTag* tag, nn::jpeg::IfdEntry* entry, u8* tiffHeader, u8* end, bool isLittleEndian); } } // 0023677C
