#include "Library/Nn/JpegEncoderMcu.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/BitWriter.hpp"
#include "Library/Nn/EncodedTag.hpp"
#include "Library/Nn/ExifTagId.hpp"
#include "Library/Nn/ExifType.hpp"
#include "Library/Nn/HuffmanCodes.hpp"
#include "Library/Nn/IfdInfo.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 sDecodedTypeSizeShifts[11];

// Finds out how much space each list of tags and the data behind it take, and returns the sum.
s32 nn::jpeg::layOutIfds(nn::jpeg::EncodedTag* tags, nn::jpeg::IfdInfo* ifds, u8* ifdEnds, s32 ifdNum, s32 firstTag, s32 lastTag)
{
    s32 offset = 0;
    s32 tagNum = offset;
    s32 ifdStart = offset;
    s32 ifdIndex = offset;
    s32 tagIndex = firstTag;
    u8 ifdEnd = *ifdEnds;
    __aeabi_memclr(ifds, ifdNum << 4);
    nn::jpeg::EncodedTag* encodedTag = &tags[tagIndex];
    for (;;) {
        if (tagIndex == ifdEnd) {
            s32 endedTagNum = tagNum;
            if (endedTagNum != 0) offset += 6;
            nn::jpeg::IfdInfo* ifdInfo = &ifds[ifdIndex];
            ifdInfo->mTagNum = tagNum;
            ifdIndex++;
            ifdInfo->mOffset = ifdStart;
            ifdInfo->mSize = offset - ifdStart;
            ifdEnd = ifdEnds[ifdIndex];
            if (endedTagNum != 0) tagNum = 0;
            ifdStart = offset;
        }
        if (tagIndex == lastTag) break;
        u32 size = encodedTag->mSize;
        if ((s32)size != 0) {
            offset += 0xC;
            if (!encodedTag->mIsDataSeparate && size > 4) {
                if ((s32)(size & 1) != 0) size = (s32)size + 1;
                offset += size;
            }
            tagNum++;
        }
        tagIndex++;
        encodedTag = (nn::jpeg::EncodedTag*)((u8*)encodedTag + 0xC);
    }
    return offset;
}

bool nn::jpeg::keepTag(nn::jpeg::DecodedTag* tags, nn::jpeg::DecodedTag* tag, nn::jpeg::KnownTag* knownTags, s32 knownTagNum)
{
    nn::jpeg::KnownTag* knownTag = knownTags;
    if (knownTagNum != 0) {
        ExifTagId tagId = tag->mTag;
        while (knownTag->mTag != tagId) {
            knownTagNum--;
            knownTag = (nn::jpeg::KnownTag*)((u8*)knownTag + 0x4);
            if (knownTagNum == 0) return true;
        }
        ExifType type = tag->mType;
        if (knownTag->mType == type) {
            u8 index = knownTag->mIndex;
            nn::jpeg::DecodedTag* keptTag = &tags[index];
            if (!keptTag->mIsFound) {
                u32 size = tag->mSize;
                if ((s32)size == 0) return true;
                if (type == cExifType_Ascii) {
                    if (tag->mData[size - 1] != 0) return true;
                } else if (type == cExifType_Rational || type == cExifType_SRational) {
                    u32 dataSize = size;
                    s32 checkedSize = 0;
                    s32 offset = 0;
                    if (dataSize > (u32)checkedSize) {
                        u8* data = tag->mData;
                        do {
                            if ((data[offset + 4] | data[offset + 5] | (data[offset + 6] | data[offset + 7])) == 0) return true;
                            offset += 8;
                            dataSize = size;
                            checkedSize = offset;
                        } while (dataSize > (u32)checkedSize);
                    }
                }
                *keptTag = *tag;
                u8 keptIndex = knownTag->mIndex;
                tags[keptIndex].mIsFound = true;
                return true;
            }
        }
        return false;
    }
    return true;
}

bool nn::jpeg::readIfdEntry(nn::jpeg::DecodedTag* tag, nn::jpeg::IfdEntry* entry, u8* tiffHeader, u8* end, bool isLittleEndian)
{
    s32 type;
    u32* data;
    s32 highByte = 0;
    tag->mSize = 0;
    tag->mData = NULL;
    field<s32>(tag, 0x8) = highByte;
    s32 tagId = entry->mTag;
    if (!isLittleEndian) tagId = rev16(tagId);
    tag->mTag = (ExifTagId)tagId;
    if (!isLittleEndian) {
        type = rev16(entry->mType);
    } else {
        highByte = field<u8>(entry, 0x7);
        type = entry->mType;
    }
    u32 count = entry->mCount;
    s32 elementNum = isLittleEndian ? (s32)(count & 0xFFFFFF | highByte << 0x18) : field<u8>(entry, 0x7) | rev(count) & ~0xFF;
    u32 value = entry->mValue;
    s32 dataOffset = isLittleEndian ? (s32)(value & 0xFFFFFF | field<u8>(entry, 0xB) << 0x18) : rev(value) & ~0xFF | field<u8>(entry, 0xB);
    if ((u32)type < 0xB) {
        tag->mType = (ExifType)type;
        if ((u32)elementNum < 0x10000) {
            s32 dataSize = lsl(elementNum, sDecodedTypeSizeShifts[type]);
            tag->mSize = dataSize;
            if ((u32)dataSize <= 4) {
                data = &entry->mValue;
            } else {
                if ((u32)(s32)&end[(s32)tiffHeader * -1] <= (u32)dataOffset || (u32)(s32)&end[(s32)tiffHeader * -1] < (u32)dataSize || (u32)(s32)&end[(s32)tiffHeader * -1] < (u32)(dataSize + dataOffset)) return false;
                data = (u32*)&tiffHeader[dataOffset];
            }
            tag->mData = (u8*)data;
            return true;
        }
    }
    return false;
}

void nn::jpeg::JpegEncoder::startBits()
{
    u8* output = mOutput;
    s32 lastBits = mLastBits;
    u8 freeBits = mFreeBits;
    u8* outputLast = &output[mOutputSize - 1];
    mBitPosition = &output[mSize];
    mOutputLast = outputLast;
    mBits = lastBits << 0x18;
    mBitCount = freeBits + 0x18;
}

void nn::jpeg::JpegEncoder::finishBits()
{
    u32 bits = mBits;
    s32 bitCount = mBitCount;
    mSize = (s32)&mBitPosition[(s32)mOutput * -1];
    mLastBits = bits >> 0x18;
    mFreeBits = bitCount - 0x18;
}

/// A block's coefficients are written in this order: from the low frequencies to the high ones.
static const u8 sZigzagOrder[64] = {
    0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,
    12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6,  7,  14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
};

/// How many bits a coefficient takes.
static inline s32 getBitSize(s32 value)
{
    return 32 - clz(value < 0 ? -value : value);
}

/// Adds bits to the stream and writes the bytes that are full. A 0xFF gets a 0 behind it, so that it isn't taken for a marker.
/// Returns false when the output is full.
static inline bool writeBits(nn::jpeg::BitWriter* writer, u32 value, s32 size)
{
    s32 freeBits = writer->mBitCount - size;
    u32 bits = writer->mBits | value << freeBits;
    u8* position = writer->mPosition;
    for (s32 i = 0; i < 2 && freeBits <= 24; i++) {
        u32 byte = bits >> 24;
        bits <<= 8;
        *position++ = byte;
        freeBits += 8;
        if (position >= writer->mOutputLast) return false;
        if (byte == 0xFF) *position++ = bits;
    }
    writer->mBitCount = freeBits;
    writer->mBits = bits;
    writer->mPosition = position;
    return true;
}

/// Writes a value's code and behind it the value's own bits. A negative one is written less 1.
static inline bool writeCode(nn::jpeg::BitWriter* writer, const u8* sizes, const u32* codes, s32 symbol, s32 value, s32 size)
{
    s32 codeSize = sizes[symbol];
    if (!writeBits(writer, codes[symbol] & ~(0xFFFFFFFF << codeSize), codeSize)) return false;
    if (size == 0) return true;
    return writeBits(writer, (value < 0 ? value - 1 : value) & ~(0xFFFFFFFF << size), size);
}

bool nn::jpeg::JpegEncoder::encodeBlock(nn::jpeg::EncoderComponent* component)
{
    nn::jpeg::BitWriter* writer = (nn::jpeg::BitWriter*)&mBitCount;
    const nn::jpeg::HuffmanCodes* dcTable = component->mDcTable;
    s32 dc = component->mCoefs[0];
    s32 difference = dc - component->mLastDc;
    component->mLastDc = dc;
    mComponent = component;
    mAcSizes = component->mAcTable->mSizes;
    mAcCodes = component->mAcTable->mCodes;
    s32 size = getBitSize(difference);
    if (!writeCode(writer, dcTable->mSizes, dcTable->mCodes, size, difference, size)) return false;

    s32 zeroNum = 0;
    for (s32 i = 1; i < 64; i++) {
        s32 coef = component->mCoefs[sZigzagOrder[i]];
        if (coef == 0) {
            zeroNum++;
            continue;
        }
        for (; zeroNum >= 16; zeroNum -= 16) {
            if (!writeCode(writer, mAcSizes, mAcCodes, 0xF0, 0, 0)) return false;              // 16 zeros
        }
        size = getBitSize(coef);
        if (!writeCode(writer, mAcSizes, mAcCodes, size | zeroNum << 4, coef, size)) return false;
        zeroNum = 0;
    }
    if (zeroNum == 0) return true;
    return writeCode(writer, mAcSizes, mAcCodes, 0, 0, 0);                                      // the end of the block
}

void nn::jpeg::JpegEncoder::readYuyvMcu444(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    s32 stride = self->mStride;
    u8* pixels = &self->mPicture[(mcuY << 4) * stride + mcuX * 16];
    s16* lumaEnd = &self->mLumaBlocks[1][0];
    s16* chroma = &self->mCbBlock[0];
    do {
        s32 row0 = field<s32>(pixels, 0x0);
        u8* pixels1 = &pixels[stride * 2];
        s32 row1 = field<s32>(pixels1, 0x0);
        u8* pixels2 = &pixels1[stride * 2];
        s32 row2 = field<s32>(pixels2, 0x0);
        u8* pixels3 = &pixels2[stride * 2];
        s32 row3 = field<s32>(pixels3, 0x0);
        u8* pixels4 = &pixels3[stride * 2];
        s32 row4 = field<s32>(pixels4, 0x0);
        u8* pixels5 = &pixels4[stride * 2];
        s32 row5 = field<s32>(pixels5, 0x0);
        u8* pixels6 = &pixels5[stride * 2];
        s32 yCb23 = (u16)row3 | row2 << 16 & (-0x10000);
        s32 yCr23 = row2 & (-0x10000) | (u16)(row3 >> 16);
        s32 yCr45 = row5 & (-0x10000) | (u16)(row4 >> 16);
        s32 yCb45 = (u16)row4 | row5 << 16 & (-0x10000);
        s32 cr45 = uxtb16((u32)yCr45 >> 8);
        s32 cr23 = uxtb16((u32)yCr23 >> 8);
        field<s32>(chroma, 0x88) = cr45;
        field<s32>(chroma, 0x8C) = cr23;
        field<s32>(chroma, 0x98) = cr45;
        field<s32>(chroma, 0x9C) = cr23;
        s32 cb45 = uxtb16((u32)yCb45 >> 8);
        s32 cb23 = uxtb16((u32)yCb23 >> 8);
        field<s32>(chroma, 0x8) = cb45;
        field<s32>(chroma, 0xC) = cb23;
        field<s32>(chroma, 0x18) = cb45;
        field<s32>(chroma, 0x1C) = cb23;
        s32 yCr01 = row1 & (-0x10000) | (u16)(row0 >> 16);
        s32 yCb01 = (u16)row0 | row1 << 16 & (-0x10000);
        s32 row6 = field<s32>(pixels6, 0x0);
        u8* pixels7 = &pixels6[stride * 2];
        s32 row7 = field<s32>(pixels7, 0x0);
        s32 yLeft45 = uxtb16(yCb45);
        s32 yLeft23 = uxtb16(yCb23);
        s32 yCb67 = (u16)row7 | row6 << 16 & (-0x10000);
        s32 yCr67 = row6 & (-0x10000) | (u16)(row7 >> 16);
        s32 cr01 = uxtb16((u32)yCr01 >> 8);
        s32 cr67 = uxtb16((u32)yCr67 >> 8);
        field<s32>(chroma, 0x80) = cr01;
        field<s32>(chroma, 0x84) = cr67;
        field<s32>(chroma, 0x90) = cr01;
        field<s32>(chroma, 0x94) = cr67;
        s32 cb01 = uxtb16((u32)yCb01 >> 8);
        s32 cb67 = uxtb16((u32)yCb67 >> 8);
        field<s32>(chroma, 0x0) = cb01;
        field<s32>(chroma, 0x4) = cb67;
        field<s32>(chroma, 0x10) = cb01;
        field<s32>(chroma, 0x14) = cb67;
        chroma = &chroma[16];
        s32 yRight01 = uxtb16(yCr01);
        s32 yLeft01 = uxtb16(yCb01);
        s32 yLeft67 = uxtb16(yCb67);
        s32 yRight67 = uxtb16(yCr67);
        s32 yRight45 = uxtb16(yCr45);
        s32 yRight23 = uxtb16(yCr23);
        field<s32>(self, 0x0) = yLeft01;
        field<s32>(self, 0x4) = yLeft67;
        field<s32>(self, 0x8) = yLeft45;
        field<s32>(self, 0xC) = yLeft23;
        field<s32>(self, 0x10) = yRight01;
        field<s32>(self, 0x14) = yRight67;
        field<s32>(self, 0x18) = yRight45;
        field<s32>(self, 0x1C) = yRight23;
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        pixels = &pixels7[stride * -14 + 4];
    } while ((s32)self != (s32)lumaEnd);
}

void nn::jpeg::JpegEncoder::readYuyvMcu420(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    s32 stride = self->mStride;
    u8* pixels = &self->mPicture[(mcuY << 5) * stride + mcuX * 32];
    s16* chroma = &self->mCbBlock[0];
    do {
        s32 row0 = field<s32>(pixels, 0x0);
        u8* pixels1 = &pixels[stride * 2];
        s32 row1 = field<s32>(pixels1, 0x0);
        u8* pixels2 = &pixels1[stride * 2];
        s32 row2 = field<s32>(pixels2, 0x0);
        u8* pixels3 = &pixels2[stride * 2];
        s32 row3 = field<s32>(pixels3, 0x0);
        u8* pixels4 = &pixels3[stride * 2];
        s32 row4 = field<s32>(pixels4, 0x0);
        u8* pixels5 = &pixels4[stride * 2];
        s32 row5 = field<s32>(pixels5, 0x0);
        u8* pixels6 = &pixels5[stride * 2];
        s32 row6 = field<s32>(pixels6, 0x0);
        u8* pixels7 = &pixels6[stride * 2];
        s32 row7 = field<s32>(pixels7, 0x0);
        u8* pixels8 = &pixels7[stride * 2];
        s32 yLeft01 = uxtb16((u16)row0 | row1 << 16 & (-0x10000));
        s32 yRight01 = uxtb16(row1 & (-0x10000) | (u16)(row0 >> 16));
        field<s32>(self, 0x0) = yLeft01;
        field<s32>(self, 0x10) = yRight01;
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        s32 yLeft67 = uxtb16((u16)row7 | row6 << 16 & (-0x10000));
        s32 yRight67 = uxtb16(row6 & (-0x10000) | (u16)(row7 >> 16));
        field<s32>(self, -0x1C) = yLeft67;
        field<s32>(self, -0xC) = yRight67;
        s32 yLeft45 = uxtb16((u16)row4 | row5 << 16 & (-0x10000));
        s32 yRight45 = uxtb16(row5 & (-0x10000) | (u16)(row4 >> 16));
        field<s32>(self, -0x18) = yLeft45;
        field<s32>(self, -0x8) = yRight45;
        s32 yLeft23 = uxtb16((u16)row3 | row2 << 16 & (-0x10000));
        s32 yRight23 = uxtb16(row2 & (-0x10000) | (u16)(row3 >> 16));
        field<s32>(self, -0x14) = yLeft23;
        field<s32>(self, -0x4) = yRight23;
        s32 yCb4To7 = uhadd8((u16)row6 | row4 << 16 & (-0x10000), (u16)row7 | row5 << 16 & (-0x10000));
        s32 yCr4To7 = uhadd8(row4 & (-0x10000) | (u16)(row6 >> 16), row5 & (-0x10000) | (u16)(row7 >> 16));
        s32 yCb0To3 = uhadd8((u16)row0 | row2 << 16 & (-0x10000), (u16)row1 | row3 << 16 & (-0x10000));
        s32 yCr0To3 = uhadd8(row2 & (-0x10000) | (u16)(row0 >> 16), row3 & (-0x10000) | (u16)(row1 >> 16));
        s32 cb4To7 = uxtb16((u32)yCb4To7 >> 8);
        field<s32>(chroma, 0xC) = cb4To7;
        s32 cr4To7 = uxtb16((u32)yCr4To7 >> 8);
        field<s32>(chroma, 0x8C) = cr4To7;
        s32 cr0To3 = uxtb16((u32)yCr0To3 >> 8);
        field<s32>(chroma, 0x80) = cr0To3;
        s32 cb0To3 = uxtb16((u32)yCb0To3 >> 8);
        s32 row8 = field<s32>(pixels8, 0x0);
        u8* pixels9 = &pixels8[stride * 2];
        s32 row9 = field<s32>(pixels9, 0x0);
        u8* pixels10 = &pixels9[stride * 2];
        s32 row10 = field<s32>(pixels10, 0x0);
        u8* pixels11 = &pixels10[stride * 2];
        s32 row11 = field<s32>(pixels11, 0x0);
        u8* pixels12 = &pixels11[stride * 2];
        s32 row12 = field<s32>(pixels12, 0x0);
        u8* pixels13 = &pixels12[stride * 2];
        s32 row13 = field<s32>(pixels13, 0x0);
        u8* pixels14 = &pixels13[stride * 2];
        s32 row14 = field<s32>(pixels14, 0x0);
        u8* pixels15 = &pixels14[stride * 2];
        s32 row15 = field<s32>(pixels15, 0x0);
        field<s32>(chroma, 0x0) = cb0To3;
        chroma = &chroma[8];
        s32 yLeft89 = uxtb16((u16)row8 | row9 << 16 & (-0x10000));
        s32 yRight89 = uxtb16(row9 & (-0x10000) | (u16)(row8 >> 16));
        field<s32>(self, 0xE0) = yLeft89;
        field<s32>(self, 0xF0) = yRight89;
        s32 yLeft1415 = uxtb16((u16)row15 | row14 << 16 & (-0x10000));
        s32 yRight1415 = uxtb16(row14 & (-0x10000) | (u16)(row15 >> 16));
        field<s32>(self, 0xE4) = yLeft1415;
        field<s32>(self, 0xF4) = yRight1415;
        s32 yLeft1213 = uxtb16((u16)row12 | row13 << 16 & (-0x10000));
        s32 yRight1213 = uxtb16(row13 & (-0x10000) | (u16)(row12 >> 16));
        field<s32>(self, 0xE8) = yLeft1213;
        field<s32>(self, 0xF8) = yRight1213;
        s32 yLeft1011 = uxtb16((u16)row11 | row10 << 16 & (-0x10000));
        s32 yRight1011 = uxtb16(row10 & (-0x10000) | (u16)(row11 >> 16));
        field<s32>(self, 0xEC) = yLeft1011;
        field<s32>(self, 0xFC) = yRight1011;
        s32 yCb12To15 = uhadd8((u16)row14 | row12 << 16 & (-0x10000), (u16)row15 | row13 << 16 & (-0x10000));
        s32 yCr12To15 = uhadd8(row12 & (-0x10000) | (u16)(row14 >> 16), row13 & (-0x10000) | (u16)(row15 >> 16));
        s32 yCb8To11 = uhadd8((u16)row8 | row10 << 16 & (-0x10000), (u16)row9 | row11 << 16 & (-0x10000));
        s32 yCr8To11 = uhadd8(row10 & (-0x10000) | (u16)(row8 >> 16), row11 & (-0x10000) | (u16)(row9 >> 16));
        s32 cb12To15 = uxtb16((u32)yCb12To15 >> 8);
        field<s32>(chroma, -0xC) = cb12To15;
        s32 cr12To15 = uxtb16((u32)yCr12To15 >> 8);
        field<s32>(chroma, 0x74) = cr12To15;
        s32 cr8To11 = uxtb16((u32)yCr8To11 >> 8);
        field<s32>(chroma, 0x78) = cr8To11;
        s32 cb8To11 = uxtb16((u32)yCb8To11 >> 8);
        field<s32>(chroma, -0x8) = cb8To11;
        pixels = &pixels15[stride * -30 + 4];
    } while ((s32)((u8*)chroma + -(s32)self) != 0x180);
}

void nn::jpeg::JpegEncoder::readYuyvMcu422(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    s32 stride = self->mStride;
    u8* pixels = &self->mPicture[(mcuY << 4) * stride + mcuX * 32];
    s16* chroma = &self->mCbBlock[0];
    do {
        s32 row0 = field<s32>(pixels, 0x0);
        u8* pixels1 = &pixels[stride * 2];
        s32 row1 = field<s32>(pixels1, 0x0);
        u8* pixels2 = &pixels1[stride * 2];
        s32 row2 = field<s32>(pixels2, 0x0);
        u8* pixels3 = &pixels2[stride * 2];
        s32 row3 = field<s32>(pixels3, 0x0);
        u8* pixels4 = &pixels3[stride * 2];
        s32 row4 = field<s32>(pixels4, 0x0);
        u8* pixels5 = &pixels4[stride * 2];
        s32 row5 = field<s32>(pixels5, 0x0);
        u8* pixels6 = &pixels5[stride * 2];
        s32 yCb23 = (u16)row3 | row2 << 16 & (-0x10000);
        s32 yCr23 = row2 & (-0x10000) | (u16)(row3 >> 16);
        s32 yCr45 = row5 & (-0x10000) | (u16)(row4 >> 16);
        s32 yCb45 = (u16)row4 | row5 << 16 & (-0x10000);
        s32 cr45 = uxtb16((u32)yCr45 >> 8);
        s32 cr23 = uxtb16((u32)yCr23 >> 8);
        field<s32>(chroma, 0x88) = cr45;
        field<s32>(chroma, 0x8C) = cr23;
        s32 cb45 = uxtb16((u32)yCb45 >> 8);
        s32 cb23 = uxtb16((u32)yCb23 >> 8);
        field<s32>(chroma, 0x8) = cb45;
        field<s32>(chroma, 0xC) = cb23;
        s32 yCr01 = row1 & (-0x10000) | (u16)(row0 >> 16);
        s32 yCb01 = (u16)row0 | row1 << 16 & (-0x10000);
        s32 row6 = field<s32>(pixels6, 0x0);
        u8* pixels7 = &pixels6[stride * 2];
        s32 row7 = field<s32>(pixels7, 0x0);
        s32 yLeft45 = uxtb16(yCb45);
        s32 yLeft23 = uxtb16(yCb23);
        s32 yCb67 = (u16)row7 | row6 << 16 & (-0x10000);
        s32 yCr67 = row6 & (-0x10000) | (u16)(row7 >> 16);
        s32 cr01 = uxtb16((u32)yCr01 >> 8);
        s32 cr67 = uxtb16((u32)yCr67 >> 8);
        field<s32>(chroma, 0x80) = cr01;
        field<s32>(chroma, 0x84) = cr67;
        s32 cb01 = uxtb16((u32)yCb01 >> 8);
        s32 cb67 = uxtb16((u32)yCb67 >> 8);
        field<s32>(chroma, 0x0) = cb01;
        field<s32>(chroma, 0x4) = cb67;
        chroma = &chroma[8];
        s32 yRight01 = uxtb16(yCr01);
        s32 yLeft01 = uxtb16(yCb01);
        s32 yLeft67 = uxtb16(yCb67);
        s32 yRight67 = uxtb16(yCr67);
        s32 yRight45 = uxtb16(yCr45);
        s32 yRight23 = uxtb16(yCr23);
        field<s32>(self, 0x0) = yLeft01;
        field<s32>(self, 0x4) = yLeft67;
        field<s32>(self, 0x8) = yLeft45;
        field<s32>(self, 0xC) = yLeft23;
        field<s32>(self, 0x10) = yRight01;
        field<s32>(self, 0x14) = yRight67;
        field<s32>(self, 0x18) = yRight45;
        field<s32>(self, 0x1C) = yRight23;
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        pixels = &pixels7[stride * -14 + 4];
    } while ((s32)((u8*)chroma + -(s32)self) != 0x180);
}

void nn::jpeg::JpegEncoder::readRgb565Mcu444(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    s32 rowSkips = self->mRowSkips[0][0];
    s32 counter = 16;
    u8* pixels = &self->mPicture[(mcuY << 3) * (rowSkips + 16) + mcuX * 16];
    s32 pixelPair = field<s32>(pixels, 0x0);
    u8* nextPixels = &pixels[4];
    s32 greenMask = 0xFC00FC;
    s32 redGreenToY = 0x98104EB;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEAA01E0;
    for (;;) {
        s32 greens = greenMask & (u32)pixelPair >> 3;
        s32 redBlueMask = greenMask & greenMask << 1;
        s32 reds = redBlueMask & (u32)pixelPair >> 8;
        s32 redGreen0 = (u16)reds | greens << 16 & (-0x10000);
        s32 redGreen1 = greens & (-0x10000) | (u16)(reds >> 16);
        s32 blues = redBlueMask & pixelPair << 3;
        s32 redGreenToCb = (s32)(s32)0xFAA3FD3A;
        s32 chromaRound = 0x80000;
        s32 redGreenToCr = (s32)(s32)0xF939083A;
        self->mLumaBlocks[0][0] = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        pixelPair = (s16)redGreen1 * (s16)redGreenToCr + (redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound;
        s32 cbOffset = 0x1E0;
        greenMask = 0xFC00FC;
        redGreenToY = 0x98104EB;
        yRound = 0x800;
        s32 cr1 = usat<8>((blues >> 16) * (blueToYCr >> 16) + pixelPair >> 0xC);
        counter += 0x40000000;
        s32 lastCounter = counter + (s32)(s32)0xC0000000;
        if ((u32)(lastCounter + 0x40000000) >= (u32)0x40000000) {
            pixelPair = field<s32>(nextPixels, 0x0);
            nextPixels = &nextPixels[4];
        }
        field<u16>(self, cbOffset) = usat<8>((s16)blues * (s16)redGreenToCr + ((s16)redGreen0 * (s16)redGreenToCb + (redGreen0 >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xC);
        field<u16>(self, cbOffset + 0x80) = usat<8>((s16)blues * (blueToYCr >> 16) + ((s16)redGreen0 * (s16)redGreenToCr + (redGreen0 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xC);
        field<u16>(self, cbOffset + 0x10) = usat<8>((blues >> 16) * (s16)redGreenToCr + ((s16)redGreen1 * (s16)redGreenToCb + (redGreen1 >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xC);
        field<u16>(self, cbOffset + 0x90) = cr1;
        if ((u32)(lastCounter + 0x40000000) < (u32)0x40000000) {
            s32 skipIndex = counter - 0x1E;
            counter -= 2;
            if (counter == 0) break;
            pixelPair = field<s32>(nextPixels, rowSkips);
            nextPixels = &nextPixels[rowSkips + 4];
            self = (nn::jpeg::JpegEncoder*)((u8*)self + field<s16>(skipIndex, 0x236F84));
        }
    }
}

void nn::jpeg::JpegEncoder::readRgb565Mcu420(s32 mcuX, s32 mcuY)
{
    s32 rowSkips = mRowSkips[0][0];
    s32 counter = 32;
    u8* pixels = &mPicture[(mcuY << 4) * (rowSkips + 16) + mcuX * 32];
    s32 greenMask = 0xFC00FC;
    s32 redGreenToY = 0x98104EB;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEAA01E0;
    s16* chroma = &mCbBlock[0];
    nn::jpeg::JpegEncoder* luma = this;
    s16* lumaNextLine = &mLumaBlocks[0][1];
    s32 lowerPixels = field<s32>(pixels, rowSkips + 0x10);
    for (;;) {
        s32 lowerGreens = greenMask & (u32)lowerPixels >> 3;
        s32 redBlueMask = greenMask & greenMask << 1;
        s32 lowerReds = redBlueMask & (u32)lowerPixels >> 8;
        s32 lowerRedGreen0 = (u16)lowerReds | lowerGreens << 16 & (-0x10000);
        s32 lowerRedGreen1 = lowerGreens & (-0x10000) | (u16)(lowerReds >> 16);
        s32 lowerBlues = redBlueMask & lowerPixels << 3;
        s32 upperPixels = field<s32>(pixels, 0x0);
        pixels = &pixels[4];
        *lumaNextLine = usat<8>((s16)lowerBlues * (s16)blueToYCr + ((s16)lowerRedGreen0 * (s16)redGreenToY + (lowerRedGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine[8] = usat<8>((lowerBlues >> 16) * (s16)blueToYCr + ((s16)lowerRedGreen1 * (s16)redGreenToY + (lowerRedGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine = &lumaNextLine[16];
        s32 upperGreens = greenMask & (u32)upperPixels >> 3;
        s32 redBlueMask2 = greenMask & greenMask << 1;
        s32 upperReds = redBlueMask2 & (u32)upperPixels >> 8;
        s32 upperBlues = redBlueMask2 & upperPixels << 3;
        s32 upperRedGreen0 = (u16)upperReds | upperGreens << 16 & (-0x10000);
        s32 upperRedGreen1 = upperGreens & (-0x10000) | (u16)(upperReds >> 16);
        s32 redGreenToCb = (s32)(s32)0xFAA3FD3A;
        s32 chromaRound = 0x200000;
        s32 redGreenToCr = (s32)(s32)0xF939083A;
        s32 redGreenSum = lowerRedGreen0 + lowerRedGreen1 + upperRedGreen0 + upperRedGreen1;
        luma->mLumaBlocks[0][0] = usat<8>((s16)upperBlues * (s16)blueToYCr + ((s16)upperRedGreen0 * (s16)redGreenToY + (upperRedGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        luma->mLumaBlocks[0][8] = usat<8>((upperBlues >> 16) * (s16)blueToYCr + ((s16)upperRedGreen1 * (s16)redGreenToY + (upperRedGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        luma = (nn::jpeg::JpegEncoder*)&luma->mLumaBlocks[0][16];
        s32 blueSum = lowerBlues + upperBlues + ((u32)(lowerBlues + upperBlues) >> 16);
        s16* currentChroma = chroma;
        lowerPixels = rowSkips + 16;
        greenMask = 0xFC00FC;
        redGreenToY = 0x98104EB;
        yRound = 0x800;
        counter += 0x20000000;
        s32 lastCounter = counter + (s32)(s32)0xE0000000;
        if ((u32)(lastCounter + 0x20000000) >= (u32)0x20000000) lowerPixels = field<s32>(pixels, lowerPixels);
        currentChroma[64] = usat<8>((s16)blueSum * (blueToYCr >> 16) + ((s16)redGreenSum * (s16)redGreenToCr + (redGreenSum >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xE);
        *currentChroma = usat<8>((s16)blueSum * (s16)redGreenToCr + ((s16)redGreenSum * (s16)redGreenToCb + (redGreenSum >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xE);
        chroma = &currentChroma[8];
        if ((u32)(lastCounter + 0x20000000) < (u32)0x20000000) {
            counter -= 4;
            if (counter == 0) break;
            pixels = &pixels[rowSkips * 2];
            s32 skips = field<s32>(counter, 0x2370E8);
            lowerPixels = field<s32>(pixels, lowerPixels);
            s32 nextLuma = (s32)((u8*)luma + (skips >> 16));
            chroma = (s16*)((u8*)chroma + -(u8)skips);
            luma = (nn::jpeg::JpegEncoder*)nextLuma;
            lumaNextLine = (s16*)(nextLuma + (s8)((u32)skips >> 8));
        }
    }
}

void nn::jpeg::JpegEncoder::readRgb565Mcu422(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    s32 rowSkips = self->mRowSkips[0][1];
    u8* pixels = &self->mPicture[(mcuY << 3) * (rowSkips + 32) + mcuX * 32];
    s32 counter = 16;
    s16* chroma = &self->mCbBlock[0];
    s32 pixelPair = field<s32>(pixels, 0x0);
    u8* nextPixels = &pixels[4];
    s32 greenMask = 0xFC00FC;
    s32 redGreenToY = 0x98104EB;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEAA01E0;
    for (;;) {
        s32 greens = greenMask & (u32)pixelPair >> 3;
        s32 redBlueMask = greenMask & greenMask << 1;
        s32 reds = redBlueMask & (u32)pixelPair >> 8;
        s32 redGreen0 = (u16)reds | greens << 16 & (-0x10000);
        s32 redGreen1 = greens & (-0x10000) | (u16)(reds >> 16);
        s32 blues = redBlueMask & pixelPair << 3;
        s32 redGreenToCb = (s32)(s32)0xFAA3FD3A;
        s32 chromaRound = 0x100000;
        s32 redGreenToCr = (s32)(s32)0xF939083A;
        s32 blueSum = blues + ((u32)blues >> 16);
        pixelPair = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][0] = pixelPair;
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        s32 skipTable = 0x2371F4;
        greenMask = 0xFC00FC;
        redGreenToY = 0x98104EB;
        yRound = 0x800;
        counter += 0x20000000;
        s32 lastCounter = counter + (s32)(s32)0xE0000000;
        if ((u32)(lastCounter + 0x20000000) >= (u32)0x20000000) {
            pixelPair = field<s32>(nextPixels, 0x0);
            nextPixels = &nextPixels[4];
        }
        chroma[64] = usat<8>((s16)blueSum * (blueToYCr >> 16) + ((s16)(redGreen0 + redGreen1) * (s16)redGreenToCr + (redGreen0 + redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xD);
        *chroma = usat<8>((s16)blueSum * (s16)redGreenToCr + ((s16)(redGreen0 + redGreen1) * (s16)redGreenToCb + (redGreen0 + redGreen1 >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xD);
        chroma = &chroma[8];
        if ((u32)(lastCounter + 0x20000000) < (u32)0x20000000) {
            s16 skip = field<s16>(skipTable, counter);
            counter -= 2;
            if (counter == 0) break;
            pixelPair = field<s32>(nextPixels, rowSkips);
            nextPixels = &nextPixels[rowSkips + 4];
            self = (nn::jpeg::JpegEncoder*)((u8*)self + skip);
            chroma = &self->mCbBlock[0];
        }
    }
}

void nn::jpeg::JpegEncoder::readRgb565BlockMcu444(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    u8* pixels = &self->mPicture[(mcuY << 4) * self->mStride + mcuX * 128];
    s32 counter = 8;
    s32 pixelPair = field<s32>(pixels, 0x0);
    s32 greenMask = 0xFC00FC;
    s32 redGreenToY = 0x98104EB;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEAA01E0;
    for (;;) {
        s32 greens = greenMask & (u32)pixelPair >> 3;
        s32 redBlueMask = greenMask & greenMask << 1;
        s32 reds = redBlueMask & (u32)pixelPair >> 8;
        s32 redGreen0 = (u16)reds | greens << 16 & (-0x10000);
        s32 redGreen1 = greens & (-0x10000) | (u16)(reds >> 16);
        s32 blues = redBlueMask & pixelPair << 3;
        s32 redGreenToCb = (s32)(s32)0xFAA3FD3A;
        s32 chromaRound = 0x80000;
        s32 redGreenToCr = (s32)(s32)0xF939083A;
        self->mLumaBlocks[0][0] = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        s32 cbOffset = 0x1E0;
        greenMask = 0xFC00FC;
        redGreenToY = 0x98104EB;
        yRound = 0x800;
        pixelPair = field<u8>(ror(counter, 0x1E), 0x237334);
        counter += 0x40000000;
        s32 nextOffset = pixelPair ^ 0;
        s32 isLineEnd = ((u32)(counter) < (u32)0x40000000);
        if (nextOffset != 0) pixelPair = field<s32>(pixels, pixelPair);
        field<u16>(self, cbOffset) = usat<8>((s16)blues * (s16)redGreenToCr + ((s16)redGreen0 * (s16)redGreenToCb + (redGreen0 >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xC);
        field<u16>(self, cbOffset + 0x80) = usat<8>((s16)blues * (blueToYCr >> 16) + ((s16)redGreen0 * (s16)redGreenToCr + (redGreen0 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xC);
        field<u16>(self, cbOffset + 0x10) = usat<8>((blues >> 16) * (s16)redGreenToCr + ((s16)redGreen1 * (s16)redGreenToCb + (redGreen1 >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xC);
        field<u16>(self, cbOffset + 0x90) = usat<8>((blues >> 16) * (blueToYCr >> 16) + ((s16)redGreen1 * (s16)redGreenToCr + (redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xC);
        if (isLineEnd != 0) {
            s32 skipTable = (counter << 1) + 0x237324;
            counter--;
            if (counter == 0) break;
            self = (nn::jpeg::JpegEncoder*)((u8*)self + field<s16>(skipTable, -0x1E));
        }
    }
}

void nn::jpeg::JpegEncoder::readRgb565BlockMcu420(s32 mcuX, s32 mcuY)
{
    s32 q1;
    s32 stride = mStride;
    u8* p = &mPicture[(mcuY << 5) * stride + mcuX * 256];
    s32 i = 8;
    u8* p2 = &p[4];
    s32 v = 0xFC00FC;
    s32 v2 = 0x98104EB;
    s32 v3 = 0x800;
    s32 v4 = (s32)(s32)0xFEAA01E0;
    u8* p3 = &p2[-4];
    nn::jpeg::JpegEncoder* jpegEncoder = this;
    s16* p4 = &mLumaBlocks[0][1];
    s16* p5 = &mCbBlock[0];
    u8* p6 = (u8*)field<s32>(p, 0x4);
    for (;;) {
        s32 v5 = v & (s32)p6 >> 3;
        s32 v6 = v & v << 1;
        s32 v7 = v6 & (s32)p6 >> 8;
        s32 v8 = (u16)v7 | v5 << 16 & (-0x10000);
        s32 v9 = v5 & (-0x10000) | (u16)(v7 >> 16);
        s32 v10 = v6 & (s32)p6 << 3;
        s32 v11 = field<s32>(p2, -0x4);
        p2 = (u8*)field<u8>(ror(i, 0x1D), 0x2374F8);
        *p4 = usat<8>((s16)v10 * (s16)v4 + ((s16)v8 * (s16)v2 + (v8 >> 16) * (v2 >> 16) + v3) >> 0xC);
        p4[8] = usat<8>((v10 >> 16) * (s16)v4 + ((s16)v9 * (s16)v2 + (v9 >> 16) * (v2 >> 16) + v3) >> 0xC);
        p4 = &p4[16];
        s32 v12 = v & (u32)v11 >> 3;
        s32 v13 = v & v << 1;
        s32 v14 = v13 & (u32)v11 >> 8;
        s32 v15 = v13 & v11 << 3;
        s32 v16 = (u16)v14 | v12 << 16 & (-0x10000);
        s32 v17 = v12 & (-0x10000) | (u16)(v14 >> 16);
        s32 v20 = (s32)(s32)0xFAA3FD3A;
        s32 v18 = 0x200000;
        s32 v19 = (s32)(s32)0xF939083A;
        s32 v21 = v8 + v9 + v16 + v17;
        jpegEncoder->mLumaBlocks[0][0] = usat<8>((s16)v15 * (s16)v4 + ((s16)v16 * (s16)v2 + (v16 >> 16) * (v2 >> 16) + v3) >> 0xC);
        jpegEncoder->mLumaBlocks[0][8] = usat<8>((v15 >> 16) * (s16)v4 + ((s16)v17 * (s16)v2 + (v17 >> 16) * (v2 >> 16) + v3) >> 0xC);
        jpegEncoder = (nn::jpeg::JpegEncoder*)&jpegEncoder->mLumaBlocks[0][16];
        s32 v22 = v10 + v15 + ((u32)(v10 + v15) >> 16);
        s16* p7 = p5;
        p6 = p3;
        v = 0xFC00FC;
        v2 = 0x98104EB;
        v3 = 0x800;
        i += 0x20000000;
        s32 v23 = (s32)p2 ^ 0;
        s32 v24 = ((u32)(i) < (u32)0x20000000);
        if (v23 != 0) {
            q1 = (s32)p6;
            p6 = (u8*)field<s32>(p2, (s32)p6);
            p2 = &p2[q1];
        }
        p7[64] = usat<8>((s16)v22 * (v4 >> 16) + ((s16)v21 * (s16)v19 + (v21 >> 16) * (v19 >> 16) + v18) >> 0xE);
        *p7 = usat<8>((s16)v22 * (s16)v19 + ((s16)v21 * (s16)v20 + (v21 >> 16) * (v20 >> 16) + v18) >> 0xE);
        p5 = &p7[8];
        if (v24 != 0) {
            i--;
            if (i == 0) break;
            s32 v25 = *(s32*)((i << 2) + 0x2374C4);
            s32 v26 = (s32)((u8*)jpegEncoder + (v25 >> 16));
            p5 = (s16*)((u8*)p5 + -(u8)v25);
            jpegEncoder = (nn::jpeg::JpegEncoder*)v26;
            p4 = (s16*)(v26 + (s8)((u32)v25 >> 8));
            if (i == 4) {
                u8* p8 = &p[stride * 16];
                p3 = p8;
                p6 = (u8*)field<s32>(p8, 0x4);
                p2 = &p8[4];
            }
        }
    }
}

void nn::jpeg::JpegEncoder::readRgb565BlockMcu422(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    u8* pixels = &self->mPicture[(mcuY << 4) * self->mStride + mcuX * 256];
    s32 counter = 8;
    s16* chroma = &self->mCbBlock[0];
    s32 pixelPair = field<s32>(pixels, 0x0);
    s32 greenMask = 0xFC00FC;
    s32 redGreenToY = 0x98104EB;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEAA01E0;
    for (;;) {
        s32 greens = greenMask & (u32)pixelPair >> 3;
        s32 redBlueMask = greenMask & greenMask << 1;
        s32 reds = redBlueMask & (u32)pixelPair >> 8;
        s32 redGreen0 = (u16)reds | greens << 16 & (-0x10000);
        s32 redGreen1 = greens & (-0x10000) | (u16)(reds >> 16);
        s32 blues = redBlueMask & pixelPair << 3;
        s32 redGreenToCb = (s32)(s32)0xFAA3FD3A;
        s32 chromaRound = 0x100000;
        s32 redGreenToCr = (s32)(s32)0xF939083A;
        s32 blueSum = blues + ((u32)blues >> 16);
        self->mLumaBlocks[0][0] = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        pixelPair = field<u8>(ror(counter, 0x1D), 0x237630);
        greenMask = 0xFC00FC;
        redGreenToY = 0x98104EB;
        yRound = 0x800;
        counter += 0x20000000;
        s32 nextOffset = pixelPair ^ 0;
        s32 isLineEnd = ((u32)(counter) < (u32)0x20000000);
        if (nextOffset != 0) pixelPair = field<s32>(pixels, pixelPair);
        chroma[64] = usat<8>((s16)blueSum * (blueToYCr >> 16) + ((s16)(redGreen0 + redGreen1) * (s16)redGreenToCr + (redGreen0 + redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xD);
        *chroma = usat<8>((s16)blueSum * (s16)redGreenToCr + ((s16)(redGreen0 + redGreen1) * (s16)redGreenToCb + (redGreen0 + redGreen1 >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xD);
        chroma = &chroma[8];
        if (isLineEnd != 0) {
            s32 skipTable = (counter << 1) + 0x237628;
            counter--;
            s16 skip = field<s16>(skipTable, -0x1E);
            if (counter == 0) break;
            self = (nn::jpeg::JpegEncoder*)((u8*)self + skip);
            chroma = &self->mCbBlock[0];
        }
    }
}

void nn::jpeg::JpegEncoder::readRgb888Mcu444(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    s32 rowSkips = self->mRowSkips[1][0];
    u8* pixels = &self->mPicture[(mcuY << 3) * (rowSkips + 0x18) + mcuX * 24];
    s32 counter = 16;
    s32 firstWord = field<s32>(pixels, 0x0);
    s32 secondWord = field<s32>(pixels, 0x2);
    u8* nextPixels = &pixels[6];
    s32 redGreenToY = 0x96404C9;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEB301D3;
    for (;;) {
        s32 redGreen0 = uxtb16((u16)firstWord | firstWord << 8 & (-0x10000));
        s32 redGreen1 = uxtb16((u32)((u16)secondWord | secondWord << 8 & (-0x10000)) >> 8);
        s32 blues = uxtb16(ror(firstWord & (-0x10000) | (u16)(secondWord >> 0x18), 16));
        secondWord = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x80000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        self->mLumaBlocks[0][0] = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        firstWord = (s16)redGreen1 * (s16)redGreenToCr + (redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound;
        s32 cbOffset = 0x1E0;
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        s32 cb0 = usat<8>((s16)blues * (s16)redGreenToCr + ((s16)redGreen0 * (s16)secondWord + (redGreen0 >> 16) * (secondWord >> 16) + chromaRound) >> 0xC);
        s32 cb1 = usat<8>((blues >> 16) * (s16)redGreenToCr + ((s16)redGreen1 * (s16)secondWord + (redGreen1 >> 16) * (secondWord >> 16) + chromaRound) >> 0xC);
        s32 cr1 = usat<8>((blues >> 16) * (blueToYCr >> 16) + firstWord >> 0xC);
        counter += 0x40000000;
        s32 lastCounter = counter + (s32)(s32)0xC0000000;
        if ((u32)(lastCounter + 0x40000000) >= (u32)0x40000000) {
            firstWord = field<s32>(nextPixels, 0x0);
            secondWord = field<s32>(nextPixels, 0x2);
            nextPixels = &nextPixels[6];
        }
        field<u16>(self, cbOffset) = cb0;
        field<u16>(self, cbOffset + 0x80) = usat<8>((s16)blues * (blueToYCr >> 16) + ((s16)redGreen0 * (s16)redGreenToCr + (redGreen0 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xC);
        field<u16>(self, cbOffset + 0x10) = cb1;
        field<u16>(self, cbOffset + 0x90) = cr1;
        if ((u32)(lastCounter + 0x40000000) < (u32)0x40000000) {
            s32 skipIndex = counter - 0x1E;
            counter -= 2;
            if (counter == 0) break;
            firstWord = field<s32>(nextPixels, rowSkips);
            secondWord = field<s32>(nextPixels, rowSkips + 0x2);
            nextPixels = &nextPixels[rowSkips + 6];
            self = (nn::jpeg::JpegEncoder*)((u8*)self + field<s16>(skipIndex, 0x237788));
        }
    }
}

void nn::jpeg::JpegEncoder::readRgb888Mcu420(s32 mcuX, s32 mcuY)
{
    s32 rowSkips = mRowSkips[1][0];
    u8* pixels = &mPicture[(mcuY << 4) * (rowSkips + 0x18) + mcuX * 48];
    s32 counter = 32;
    u8* lowerPixels = &pixels[rowSkips + 24];
    s32 firstWord = field<s32>(lowerPixels, 0x0);
    s32 secondWord = field<s32>(lowerPixels, 0x2);
    s32 redGreenToY = 0x96404C9;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEB301D3;
    s16* chroma = &mCbBlock[0];
    nn::jpeg::JpegEncoder* luma = this;
    s16* lumaNextLine = &mLumaBlocks[0][1];
    for (;;) {
        s32 lowerRedGreen0 = uxtb16((u16)firstWord | firstWord << 8 & (-0x10000));
        s32 lowerRedGreen1 = uxtb16((u32)((u16)secondWord | secondWord << 8 & (-0x10000)) >> 8);
        s32 lowerBlues = uxtb16(ror(firstWord & (-0x10000) | (u16)(secondWord >> 0x18), 16));
        s32 upperFirstWord = field<s32>(pixels, 0x0);
        s32 upperSecondWord = field<s32>(pixels, 0x2);
        pixels = &pixels[6];
        *lumaNextLine = usat<8>((s16)lowerBlues * (s16)blueToYCr + ((s16)lowerRedGreen0 * (s16)redGreenToY + (lowerRedGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine[8] = usat<8>((lowerBlues >> 16) * (s16)blueToYCr + ((s16)lowerRedGreen1 * (s16)redGreenToY + (lowerRedGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine = &lumaNextLine[16];
        s32 upperRedGreen0 = uxtb16((u16)upperFirstWord | upperFirstWord << 8 & (-0x10000));
        secondWord = uxtb16((u32)((u16)upperSecondWord | upperSecondWord << 8 & (-0x10000)) >> 8);
        firstWord = uxtb16(ror(upperFirstWord & (-0x10000) | (u16)(upperSecondWord >> 0x18), 16));
        s32 redGreenToCb = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x200000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        s32 redGreenSum = lowerRedGreen0 + lowerRedGreen1 + upperRedGreen0 + secondWord;
        luma->mLumaBlocks[0][0] = usat<8>((s16)firstWord * (s16)blueToYCr + ((s16)upperRedGreen0 * (s16)redGreenToY + (upperRedGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        luma->mLumaBlocks[0][8] = usat<8>((firstWord >> 16) * (s16)blueToYCr + ((s16)secondWord * (s16)redGreenToY + (secondWord >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        luma = (nn::jpeg::JpegEncoder*)&luma->mLumaBlocks[0][16];
        s32 blueSum = lowerBlues + firstWord + ((u32)(lowerBlues + firstWord) >> 16);
        s16* currentChroma = chroma;
        u8* nextLine = (u8*)(rowSkips + 0x18);
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        counter += 0x20000000;
        s32 lastCounter = counter + (s32)(s32)0xE0000000;
        if ((u32)(lastCounter + 0x20000000) >= (u32)0x20000000) {
            firstWord = field<s32>(nextLine, (s32)pixels);
            nextLine = &pixels[(s32)nextLine];
            secondWord = field<s32>(nextLine, 0x2);
        }
        currentChroma[64] = usat<8>((s16)blueSum * (blueToYCr >> 16) + ((s16)redGreenSum * (s16)redGreenToCr + (redGreenSum >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xE);
        *currentChroma = usat<8>((s16)blueSum * (s16)redGreenToCr + ((s16)redGreenSum * (s16)redGreenToCb + (redGreenSum >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xE);
        chroma = &currentChroma[8];
        if ((u32)(lastCounter + 0x20000000) < (u32)0x20000000) {
            counter -= 4;
            if (counter == 0) break;
            pixels = &pixels[rowSkips * 2];
            s32 skips = field<s32>(counter, 0x2378FC);
            firstWord = field<s32>(nextLine, (s32)pixels);
            secondWord = field<s32>(nextLine, (s32)pixels + 0x2);
            s32 nextLuma = (s32)((u8*)luma + (skips >> 16));
            chroma = (s16*)((u8*)chroma + -(u8)skips);
            luma = (nn::jpeg::JpegEncoder*)nextLuma;
            lumaNextLine = (s16*)(nextLuma + (s8)((u32)skips >> 8));
        }
    }
}

void nn::jpeg::JpegEncoder::readRgb888Mcu422(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    s32 rowSkips = self->mRowSkips[1][1];
    u8* pixels = &self->mPicture[(mcuY << 3) * (rowSkips + 0x30) + mcuX * 48];
    s32 counter = 16;
    s16* chroma = &self->mCbBlock[0];
    s32 firstWord = field<s32>(pixels, 0x0);
    s32 secondWord = field<s32>(pixels, 0x2);
    u8* nextPixels = &pixels[6];
    s32 redGreenToY = 0x96404C9;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEB301D3;
    for (;;) {
        s32 redGreen0 = uxtb16((u16)firstWord | firstWord << 8 & (-0x10000));
        s32 redGreen1 = uxtb16((u32)((u16)secondWord | secondWord << 8 & (-0x10000)) >> 8);
        s32 blues = uxtb16(ror(firstWord & (-0x10000) | (u16)(secondWord >> 0x18), 16));
        secondWord = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x100000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        s32 blueSum = blues + ((u32)blues >> 16);
        firstWord = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][0] = firstWord;
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        s32 cbSum = (s16)blueSum * (s16)redGreenToCr + ((s16)(redGreen0 + redGreen1) * (s16)secondWord + (redGreen0 + redGreen1 >> 16) * (secondWord >> 16) + chromaRound);
        s32 skipTable = 0x237A14;
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        counter += 0x20000000;
        s32 lastCounter = counter + (s32)(s32)0xE0000000;
        if ((u32)(lastCounter + 0x20000000) >= (u32)0x20000000) {
            firstWord = field<s32>(nextPixels, 0x0);
            secondWord = field<s32>(nextPixels, 0x2);
            nextPixels = &nextPixels[6];
        }
        chroma[64] = usat<8>((s16)blueSum * (blueToYCr >> 16) + ((s16)(redGreen0 + redGreen1) * (s16)redGreenToCr + (redGreen0 + redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xD);
        *chroma = usat<8>(cbSum >> 0xD);
        chroma = &chroma[8];
        if ((u32)(lastCounter + 0x20000000) < (u32)0x20000000) {
            s16 skip = field<s16>(skipTable, counter);
            counter -= 2;
            if (counter == 0) break;
            firstWord = field<s32>(nextPixels, rowSkips);
            secondWord = field<s32>(nextPixels, rowSkips + 0x2);
            nextPixels = &nextPixels[rowSkips + 6];
            self = (nn::jpeg::JpegEncoder*)((u8*)self + skip);
            chroma = &self->mCbBlock[0];
        }
    }
}

void nn::jpeg::JpegEncoder::readBgr888BlockMcu444(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    u8* pixels = &self->mPicture[(mcuY << 3) * self->mRowSize24Bit + mcuX * 192];
    s32 counter = 8;
    s32 firstWord = field<s32>(pixels, 0x0);
    s32 secondWord = field<s32>(pixels, 0x2);
    s32 redGreenToY = 0x96404C9;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEB301D3;
    for (;;) {
        s32 redGreen0 = uxtb16(ror((u16)firstWord | firstWord << 8 & (-0x10000), 0x18));
        s32 redGreen1 = uxtb16(ror(secondWord & (-0x10000) | (u16)(secondWord >> 8), 0x18));
        s32 blues = uxtb16((u16)firstWord | secondWord << 8 & (-0x10000));
        firstWord = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x80000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        self->mLumaBlocks[0][0] = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        s32 cbOffset = 0x1E0;
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        s32 cb0 = usat<8>((s16)blues * (s16)redGreenToCr + ((s16)redGreen0 * (s16)firstWord + (redGreen0 >> 16) * (firstWord >> 16) + chromaRound) >> 0xC);
        secondWord = field<u8>(ror(counter, 0x1E), 0x237B54);
        s32 cb1 = usat<8>((blues >> 16) * (s16)redGreenToCr + ((s16)redGreen1 * (s16)firstWord + (redGreen1 >> 16) * (firstWord >> 16) + chromaRound) >> 0xC);
        counter += 0x40000000;
        s32 nextOffset = secondWord ^ 0;
        s32 isLineEnd = ((u32)(counter) < (u32)0x40000000);
        if (nextOffset != 0) {
            firstWord = field<s32>(pixels, secondWord);
            secondWord = field<s32>(pixels, secondWord + 0x2);
        }
        field<u16>(self, cbOffset) = cb0;
        field<u16>(self, cbOffset + 0x80) = usat<8>((s16)blues * (blueToYCr >> 16) + ((s16)redGreen0 * (s16)redGreenToCr + (redGreen0 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xC);
        field<u16>(self, cbOffset + 0x10) = cb1;
        field<u16>(self, cbOffset + 0x90) = usat<8>((blues >> 16) * (blueToYCr >> 16) + ((s16)redGreen1 * (s16)redGreenToCr + (redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xC);
        if (isLineEnd != 0) {
            s32 skipTable = (counter << 1) + 0x237B48;
            counter--;
            if (counter == 0) break;
            self = (nn::jpeg::JpegEncoder*)((u8*)self + field<s16>(skipTable, -0x1E));
        }
    }
}

void nn::jpeg::JpegEncoder::readBgr888BlockMcu420(s32 mcuX, s32 mcuY)
{
    s32 rowSize24Bit = mRowSize24Bit;
    u8* pixels = &mPicture[(mcuY << 4) * rowSize24Bit + mcuX * 384];
    s32 counter = 8;
    s32 firstWord = field<s32>(pixels, 0x6);
    u8* p2 = &pixels[6];
    s32 redGreenToY = 0x96404C9;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEB301D3;
    u8* blockPixels = &p2[-6];
    nn::jpeg::JpegEncoder* luma = this;
    s16* lumaNextLine = &mLumaBlocks[0][1];
    s16* chroma = &mCbBlock[0];
    u8* p6 = (u8*)field<s32>(pixels, 0x8);
    for (;;) {
        s32 lowerRedGreen0 = uxtb16(ror((u16)firstWord | firstWord << 8 & (-0x10000), 0x18));
        s32 lowerRedGreen1 = uxtb16(ror((s32)p6 & (-0x10000) | (u16)((s32)p6 >> 8), 0x18));
        s32 lowerBlues = uxtb16((u16)firstWord | (s32)p6 << 8 & (-0x10000));
        s32 upperFirstWord = field<s32>(p2, -0x6);
        s32 upperSecondWord = field<s32>(p2, -0x4);
        p2 = (u8*)field<u8>(ror(counter, 0x1D), 0x237D28);
        *lumaNextLine = usat<8>((s16)lowerBlues * (s16)blueToYCr + ((s16)lowerRedGreen0 * (s16)redGreenToY + (lowerRedGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine[8] = usat<8>((lowerBlues >> 16) * (s16)blueToYCr + ((s16)lowerRedGreen1 * (s16)redGreenToY + (lowerRedGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine = &lumaNextLine[16];
        s32 upperRedGreen0 = uxtb16(ror((u16)upperFirstWord | upperFirstWord << 8 & (-0x10000), 0x18));
        s32 upperRedGreen1 = uxtb16(ror(upperSecondWord & (-0x10000) | (u16)(upperSecondWord >> 8), 0x18));
        firstWord = uxtb16((u16)upperFirstWord | upperSecondWord << 8 & (-0x10000));
        s32 redGreenToCb = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x200000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        s32 redGreenSum = lowerRedGreen0 + lowerRedGreen1 + upperRedGreen0 + upperRedGreen1;
        luma->mLumaBlocks[0][0] = usat<8>((s16)firstWord * (s16)blueToYCr + ((s16)upperRedGreen0 * (s16)redGreenToY + (upperRedGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        luma->mLumaBlocks[0][8] = usat<8>((firstWord >> 16) * (s16)blueToYCr + ((s16)upperRedGreen1 * (s16)redGreenToY + (upperRedGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        luma = (nn::jpeg::JpegEncoder*)&luma->mLumaBlocks[0][16];
        s32 blueSum = lowerBlues + firstWord + ((u32)(lowerBlues + firstWord) >> 16);
        s16* currentChroma = chroma;
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        counter += 0x20000000;
        p6 = &blockPixels[(s32)p2 * 2];
        s32 nextOffset = (s32)p2 ^ 0;
        s32 isLineEnd = ((u32)(counter) < (u32)0x20000000);
        if (nextOffset != 0) {
            firstWord = field<s32>(p2, (s32)p6);
            p2 = &p6[(s32)p2];
            p6 = (u8*)field<s32>(p2, 0x2);
        }
        currentChroma[64] = usat<8>((s16)blueSum * (blueToYCr >> 16) + ((s16)redGreenSum * (s16)redGreenToCr + (redGreenSum >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xE);
        *currentChroma = usat<8>((s16)blueSum * (s16)redGreenToCr + ((s16)redGreenSum * (s16)redGreenToCb + (redGreenSum >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xE);
        chroma = &currentChroma[8];
        if (isLineEnd != 0) {
            counter--;
            if (counter == 0) break;
            s32 skips = *(s32*)((counter << 2) + 0x237CF8);
            s32 nextLuma = (s32)((u8*)luma + (skips >> 16));
            chroma = (s16*)((u8*)chroma + -(u8)skips);
            luma = (nn::jpeg::JpegEncoder*)nextLuma;
            lumaNextLine = (s16*)(nextLuma + (s8)((u32)skips >> 8));
            if (counter == 4) {
                u8* lowerBlocks = &pixels[rowSize24Bit * 8];
                blockPixels = lowerBlocks;
                firstWord = field<s32>(lowerBlocks, 0x6);
                p2 = &lowerBlocks[6];
                p6 = (u8*)field<s32>(p2, 0x2);
            }
        }
    }
}

void nn::jpeg::JpegEncoder::readBgr888BlockMcu422(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    u8* pixels = &self->mPicture[(mcuY << 3) * self->mRowSize24Bit + mcuX * 384];
    s32 counter = 8;
    s16* chroma = &self->mCbBlock[0];
    s32 firstWord = field<s32>(pixels, 0x0);
    s32 secondWord = field<s32>(pixels, 0x2);
    s32 redGreenToY = 0x96404C9;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEB301D3;
    for (;;) {
        s32 redGreen0 = uxtb16(ror((u16)firstWord | firstWord << 8 & (-0x10000), 0x18));
        s32 redGreen1 = uxtb16(ror(secondWord & (-0x10000) | (u16)(secondWord >> 8), 0x18));
        s32 blues = uxtb16((u16)firstWord | secondWord << 8 & (-0x10000));
        firstWord = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x100000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        s32 blueSum = blues + ((u32)blues >> 16);
        self->mLumaBlocks[0][0] = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        u8 nextPair = field<u8>(ror(counter, 0x1D), 0x237E6C);
        s32 cbSum = (s16)blueSum * (s16)redGreenToCr + ((s16)(redGreen0 + redGreen1) * (s16)firstWord + (redGreen0 + redGreen1 >> 16) * (firstWord >> 16) + chromaRound);
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        counter += 0x20000000;
        secondWord = nextPair * 3;
        s32 nextOffset = secondWord ^ 0;
        s32 isLineEnd = ((u32)(counter) < (u32)0x20000000);
        if (nextOffset != 0) {
            firstWord = field<s32>(pixels, secondWord);
            secondWord = field<s32>(pixels, secondWord + 0x2);
        }
        chroma[64] = usat<8>((s16)blueSum * (blueToYCr >> 16) + ((s16)(redGreen0 + redGreen1) * (s16)redGreenToCr + (redGreen0 + redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xD);
        *chroma = usat<8>(cbSum >> 0xD);
        chroma = &chroma[8];
        if (isLineEnd != 0) {
            s32 skipTable = (counter << 1) + 0x237E68;
            counter--;
            s16 skip = field<s16>(skipTable, -0x1E);
            if (counter == 0) break;
            self = (nn::jpeg::JpegEncoder*)((u8*)self + skip);
            chroma = &self->mCbBlock[0];
        }
    }
}

void nn::jpeg::JpegEncoder::readRgba8888Mcu444(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    s32 rowSkips = self->mRowSkips[2][0];
    u8* pixels = &self->mPicture[(mcuY << 3) * (rowSkips + 32) + mcuX * 32];
    s32 counter = 16;
    s32 pixel0 = field<s32>(pixels, 0x0);
    s32 pixel1 = field<s32>(pixels, 0x4);
    u8* nextPixels = &pixels[8];
    s32 redGreenToY = 0x96404C9;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEB301D3;
    for (;;) {
        s32 redGreen0 = uxtb16((u16)pixel0 | pixel0 << 8 & (-0x10000));
        s32 redGreen1 = uxtb16((u16)pixel1 | pixel1 << 8 & (-0x10000));
        s32 blues = uxtb16(pixel1 & (-0x10000) | (u16)(pixel0 >> 16));
        pixel1 = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x80000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        self->mLumaBlocks[0][0] = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        pixel0 = (s16)redGreen1 * (s16)redGreenToCr + (redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound;
        s32 cbOffset = 0x1E0;
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        s32 cb0 = usat<8>((s16)blues * (s16)redGreenToCr + ((s16)redGreen0 * (s16)pixel1 + (redGreen0 >> 16) * (pixel1 >> 16) + chromaRound) >> 0xC);
        s32 cb1 = usat<8>((blues >> 16) * (s16)redGreenToCr + ((s16)redGreen1 * (s16)pixel1 + (redGreen1 >> 16) * (pixel1 >> 16) + chromaRound) >> 0xC);
        s32 cr1 = usat<8>((blues >> 16) * (blueToYCr >> 16) + pixel0 >> 0xC);
        counter += 0x40000000;
        s32 lastCounter = counter + (s32)(s32)0xC0000000;
        if ((u32)(lastCounter + 0x40000000) >= (u32)0x40000000) {
            pixel0 = field<s32>(nextPixels, 0x0);
            pixel1 = field<s32>(nextPixels, 0x4);
            nextPixels = &nextPixels[8];
        }
        field<u16>(self, cbOffset) = cb0;
        field<u16>(self, cbOffset + 0x80) = usat<8>((s16)blues * (blueToYCr >> 16) + ((s16)redGreen0 * (s16)redGreenToCr + (redGreen0 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xC);
        field<u16>(self, cbOffset + 0x10) = cb1;
        field<u16>(self, cbOffset + 0x90) = cr1;
        if ((u32)(lastCounter + 0x40000000) < (u32)0x40000000) {
            s32 skipIndex = counter - 0x1E;
            counter -= 2;
            if (counter == 0) break;
            pixel0 = field<s32>(nextPixels, rowSkips);
            pixel1 = field<s32>(nextPixels, rowSkips + 0x4);
            nextPixels = &nextPixels[rowSkips + 8];
            self = (nn::jpeg::JpegEncoder*)((u8*)self + field<s16>(skipIndex, 0x237FB8));
        }
    }
}

void nn::jpeg::JpegEncoder::readRgba8888Mcu420(s32 mcuX, s32 mcuY)
{
    s32 rowSkips = mRowSkips[2][0];
    u8* pixels = &mPicture[(mcuY << 4) * (rowSkips + 32) + mcuX * 64];
    s32 counter = 32;
    u8* lowerPixels = &pixels[rowSkips + 32];
    s32 pixel0 = field<s32>(lowerPixels, 0x0);
    s32 pixel1 = field<s32>(lowerPixels, 0x4);
    s32 redGreenToY = 0x96404C9;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEB301D3;
    s16* chroma = &mCbBlock[0];
    nn::jpeg::JpegEncoder* luma = this;
    s16* lumaNextLine = &mLumaBlocks[0][1];
    for (;;) {
        s32 lowerRedGreen0 = uxtb16((u16)pixel0 | pixel0 << 8 & (-0x10000));
        s32 lowerRedGreen1 = uxtb16((u16)pixel1 | pixel1 << 8 & (-0x10000));
        s32 lowerBlues = uxtb16(pixel1 & (-0x10000) | (u16)(pixel0 >> 16));
        s32 upperPixel0 = field<s32>(pixels, 0x0);
        s32 upperPixel1 = field<s32>(pixels, 0x4);
        pixels = &pixels[8];
        *lumaNextLine = usat<8>((s16)lowerBlues * (s16)blueToYCr + ((s16)lowerRedGreen0 * (s16)redGreenToY + (lowerRedGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine[8] = usat<8>((lowerBlues >> 16) * (s16)blueToYCr + ((s16)lowerRedGreen1 * (s16)redGreenToY + (lowerRedGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine = &lumaNextLine[16];
        s32 upperRedGreen0 = uxtb16((u16)upperPixel0 | upperPixel0 << 8 & (-0x10000));
        pixel0 = uxtb16((u16)upperPixel1 | upperPixel1 << 8 & (-0x10000));
        pixel1 = uxtb16(upperPixel1 & (-0x10000) | (u16)(upperPixel0 >> 16));
        s32 redGreenToCb = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x200000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        s32 redGreenSum = lowerRedGreen0 + lowerRedGreen1 + upperRedGreen0 + pixel0;
        luma->mLumaBlocks[0][0] = usat<8>((s16)pixel1 * (s16)blueToYCr + ((s16)upperRedGreen0 * (s16)redGreenToY + (upperRedGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        luma->mLumaBlocks[0][8] = usat<8>((pixel1 >> 16) * (s16)blueToYCr + ((s16)pixel0 * (s16)redGreenToY + (pixel0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        luma = (nn::jpeg::JpegEncoder*)&luma->mLumaBlocks[0][16];
        s32 blueSum = lowerBlues + pixel1 + ((u32)(lowerBlues + pixel1) >> 16);
        s16* currentChroma = chroma;
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        counter += 0x20000000;
        s32 lastCounter = counter + (s32)(s32)0xE0000000;
        if ((u32)(lastCounter + 0x20000000) >= (u32)0x20000000) {
            u8* nextLowerPixels = &pixels[rowSkips + 32];
            pixel0 = field<s32>(nextLowerPixels, 0x0);
            pixel1 = field<s32>(nextLowerPixels, 0x4);
        }
        currentChroma[64] = usat<8>((s16)blueSum * (blueToYCr >> 16) + ((s16)redGreenSum * (s16)redGreenToCr + (redGreenSum >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xE);
        *currentChroma = usat<8>((s16)blueSum * (s16)redGreenToCr + ((s16)redGreenSum * (s16)redGreenToCb + (redGreenSum >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xE);
        chroma = &currentChroma[8];
        if ((u32)(lastCounter + 0x20000000) < (u32)0x20000000) {
            counter -= 4;
            if (counter == 0) break;
            pixels = &pixels[rowSkips * 2];
            s32 skips = field<s32>(counter, 0x238120);
            u8* nextLowerLine = &pixels[rowSkips + 32];
            pixel0 = field<s32>(nextLowerLine, 0x0);
            pixel1 = field<s32>(nextLowerLine, 0x4);
            s32 nextLuma = (s32)((u8*)luma + (skips >> 16));
            chroma = (s16*)((u8*)chroma + -(u8)skips);
            luma = (nn::jpeg::JpegEncoder*)nextLuma;
            lumaNextLine = (s16*)(nextLuma + (s8)((u32)skips >> 8));
        }
    }
}
