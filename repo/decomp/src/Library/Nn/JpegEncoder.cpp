#include "Library/Nn/JpegEncoder.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/ExifTagId.hpp"
#include "Library/Nn/ExifType.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/JpegEncoderMcu.hpp"
#include "Library/Nn/JpegError.hpp"
#include "Library/Nn/JpegExif.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/JpegSampling.hpp"
#include "Library/Nn/JpegWriteMcu.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 sStandardHuffmanTables[6144];
extern u8 sQuantTablePositions[64];
extern s16 sIdctScales[64];
extern void* sWriteMcuFunctions[36];
extern void* sWriteMcuClippedFunctions[36];
extern void* sWriteMcuShrunkFunctions[39];
extern u8 sStandardHuffmanSegment[420];
extern u8 sFrameHeaderTemplate[23];
extern u8 sScanHeaderTemplate[14];
extern u16 sExifResolutionUnitInch;
extern u16 sExifYCbCrPositioningCentered;
extern u16 sExifColorSpaceSrgb;
extern u16 sExifCompressionJpeg;
extern char sExifVersion[4];
extern char sFlashpixVersion[4];
extern char sInteroperabilityVersion[4];
extern u8 sComponentsConfiguration[4];
extern u32 sExifResolution72Dpi[2];

void nn::jpeg::JpegEncoder::readRgba8888Mcu422(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    s32 rowSkips = self->mRowSkips[2][1];
    u8* pixels = &self->mPicture[(mcuY << 3) * (rowSkips + 64) + mcuX * 64];
    s32 counter = 16;
    s16* chroma = &self->mCbBlock[0];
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
        s32 chromaRound = 0x100000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        s32 blueSum = blues + ((u32)blues >> 16);
        pixel0 = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][0] = pixel0;
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        s32 cbSum = (s16)blueSum * (s16)redGreenToCr + ((s16)(redGreen0 + redGreen1) * (s16)pixel1 + (redGreen0 + redGreen1 >> 16) * (pixel1 >> 16) + chromaRound);
        s32 skipTable = 0x23822C;
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        counter += 0x20000000;
        s32 lastCounter = counter + (s32)(s32)0xE0000000;
        if ((u32)(lastCounter + 0x20000000) >= (u32)0x20000000) {
            pixel0 = field<s32>(nextPixels, 0x0);
            pixel1 = field<s32>(nextPixels, 0x4);
            nextPixels = &nextPixels[8];
        }
        chroma[64] = usat<8>((s16)blueSum * (blueToYCr >> 16) + ((s16)(redGreen0 + redGreen1) * (s16)redGreenToCr + (redGreen0 + redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xD);
        *chroma = usat<8>(cbSum >> 0xD);
        chroma = &chroma[8];
        if ((u32)(lastCounter + 0x20000000) < (u32)0x20000000) {
            s16 skip = field<s16>(skipTable, counter);
            counter -= 2;
            if (counter == 0) break;
            pixel0 = field<s32>(nextPixels, rowSkips);
            pixel1 = field<s32>(nextPixels, rowSkips + 0x4);
            nextPixels = &nextPixels[rowSkips + 8];
            self = (nn::jpeg::JpegEncoder*)((u8*)self + skip);
            chroma = &self->mCbBlock[0];
        }
    }
}

void nn::jpeg::JpegEncoder::readAbgr8888BlockMcu444(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    u8* pixels = &self->mPicture[(mcuY << 5) * self->mStride + mcuX * 256];
    s32 counter = 8;
    s32 pixel0 = field<s32>(pixels, 0x0);
    u8* p2 = (u8*)field<s32>(pixels, 0x4);
    s32 redGreenToY = 0x96404C9;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEB301D3;
    for (;;) {
        s32 redGreen0 = uxtb16(pixel0 & (-0x10000) | (u16)(pixel0 >> 0x18));
        s32 redGreen1 = uxtb16((s32)p2 & (-0x10000) | (u16)((s32)p2 >> 0x18));
        s32 blues = uxtb16((u32)((u16)pixel0 | (s32)p2 << 16 & (-0x10000)) >> 8);
        s32 redGreenToCb = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x80000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        self->mLumaBlocks[0][0] = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        s32 cbOffset = 0x1E0;
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        pixel0 = field<u8>(ror(counter, 0x1E), 0x238364);
        counter += 0x40000000;
        p2 = &pixels[pixel0 * 4];
        s32 nextOffset = pixel0 ^ 0;
        s32 isLineEnd = ((u32)(counter) < (u32)0x40000000);
        if (nextOffset != 0) {
            pixel0 = field<s32>(p2, 0x0);
            p2 = (u8*)field<s32>(p2, 0x4);
        }
        field<u16>(self, cbOffset) = usat<8>((s16)blues * (s16)redGreenToCr + ((s16)redGreen0 * (s16)redGreenToCb + (redGreen0 >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xC);
        field<u16>(self, cbOffset + 0x80) = usat<8>((s16)blues * (blueToYCr >> 16) + ((s16)redGreen0 * (s16)redGreenToCr + (redGreen0 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xC);
        field<u16>(self, cbOffset + 0x10) = usat<8>((blues >> 16) * (s16)redGreenToCr + ((s16)redGreen1 * (s16)redGreenToCb + (redGreen1 >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xC);
        field<u16>(self, cbOffset + 0x90) = usat<8>((blues >> 16) * (blueToYCr >> 16) + ((s16)redGreen1 * (s16)redGreenToCr + (redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xC);
        if (isLineEnd != 0) {
            s32 skipTable = (counter << 1) + 0x238358;
            counter--;
            if (counter == 0) break;
            self = (nn::jpeg::JpegEncoder*)((u8*)self + field<s16>(skipTable, -0x1E));
        }
    }
}

void nn::jpeg::JpegEncoder::readAbgr8888BlockMcu420(s32 mcuX, s32 mcuY)
{
    s32 stride = mStride;
    u8* pixels = &mPicture[(mcuY << 6) * stride + mcuX * 512];
    s32 counter = 8;
    u8* pixelPair = &pixels[8];
    s32 pixel1 = field<s32>(pixelPair, 0x4);
    s32 redGreenToY = 0x96404C9;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEB301D3;
    u8* blockPixels = &pixelPair[-8];
    nn::jpeg::JpegEncoder* luma = this;
    s16* lumaNextLine = &mLumaBlocks[0][1];
    s16* chroma = &mCbBlock[0];
    u8* p6 = (u8*)field<s32>(pixels, 0x8);
    for (;;) {
        s32 lowerRedGreen0 = uxtb16((s32)p6 & (-0x10000) | (u16)((s32)p6 >> 0x18));
        s32 lowerRedGreen1 = uxtb16(pixel1 & (-0x10000) | (u16)(pixel1 >> 0x18));
        s32 lowerBlues = uxtb16((u32)((u16)(s32)p6 | pixel1 << 16 & (-0x10000)) >> 8);
        s32 upperPixel0 = field<s32>(pixelPair, -0x8);
        s32 upperPixel1 = field<s32>(pixelPair, -0x4);
        u8 nextPair = field<u8>(ror(counter, 0x1D), 0x23852C);
        *lumaNextLine = usat<8>((s16)lowerBlues * (s16)blueToYCr + ((s16)lowerRedGreen0 * (s16)redGreenToY + (lowerRedGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine[8] = usat<8>((lowerBlues >> 16) * (s16)blueToYCr + ((s16)lowerRedGreen1 * (s16)redGreenToY + (lowerRedGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine = &lumaNextLine[16];
        s32 upperRedGreen0 = uxtb16(upperPixel0 & (-0x10000) | (u16)(upperPixel0 >> 0x18));
        s32 upperRedGreen1 = uxtb16(upperPixel1 & (-0x10000) | (u16)(upperPixel1 >> 0x18));
        pixel1 = uxtb16((u32)((u16)upperPixel0 | upperPixel1 << 16 & (-0x10000)) >> 8);
        s32 redGreenToCb = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x200000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        s32 redGreenSum = lowerRedGreen0 + lowerRedGreen1 + upperRedGreen0 + upperRedGreen1;
        luma->mLumaBlocks[0][0] = usat<8>((s16)pixel1 * (s16)blueToYCr + ((s16)upperRedGreen0 * (s16)redGreenToY + (upperRedGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        luma->mLumaBlocks[0][8] = usat<8>((pixel1 >> 16) * (s16)blueToYCr + ((s16)upperRedGreen1 * (s16)redGreenToY + (upperRedGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        luma = (nn::jpeg::JpegEncoder*)&luma->mLumaBlocks[0][16];
        s32 blueSum = lowerBlues + pixel1 + ((u32)(lowerBlues + pixel1) >> 16);
        s16* currentChroma = chroma;
        p6 = blockPixels;
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        counter += 0x20000000;
        pixelPair = &p6[nextPair * 4];
        s32 nextOffset = (s32)pixelPair ^ (s32)p6;
        s32 isLineEnd = ((u32)(counter) < (u32)0x20000000);
        if (nextOffset != 0) {
            p6 = (u8*)field<s32>(pixelPair, 0x0);
            pixel1 = field<s32>(pixelPair, 0x4);
        }
        currentChroma[64] = usat<8>((s16)blueSum * (blueToYCr >> 16) + ((s16)redGreenSum * (s16)redGreenToCr + (redGreenSum >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xE);
        *currentChroma = usat<8>((s16)blueSum * (s16)redGreenToCr + ((s16)redGreenSum * (s16)redGreenToCb + (redGreenSum >> 16) * (redGreenToCb >> 16) + chromaRound) >> 0xE);
        chroma = &currentChroma[8];
        if (isLineEnd != 0) {
            counter--;
            if (counter == 0) break;
            s32 skips = *(s32*)((counter << 2) + 0x2384FC);
            s32 nextLuma = (s32)((u8*)luma + (skips >> 16));
            chroma = (s16*)((u8*)chroma + -(u8)skips);
            luma = (nn::jpeg::JpegEncoder*)nextLuma;
            lumaNextLine = (s16*)(nextLuma + (s8)((u32)skips >> 8));
            if (counter == 4) {
                u8* lowerBlocks = &pixels[stride * 32];
                pixelPair = &lowerBlocks[8];
                blockPixels = lowerBlocks;
                p6 = (u8*)field<s32>(pixelPair, 0x0);
                pixel1 = field<s32>(pixelPair, 0x4);
            }
        }
    }
}

void nn::jpeg::JpegEncoder::readAbgr8888BlockMcu422(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    u8* pixels = &self->mPicture[(mcuY << 5) * self->mStride + mcuX * 512];
    s32 counter = 8;
    s16* chroma = &self->mCbBlock[0];
    u8* p3 = (u8*)field<s32>(pixels, 0x0);
    s32 pixel1 = field<s32>(pixels, 0x4);
    s32 redGreenToY = 0x96404C9;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEB301D3;
    for (;;) {
        s32 redGreen0 = uxtb16((s32)p3 & (-0x10000) | (u16)((s32)p3 >> 0x18));
        s32 redGreen1 = uxtb16(pixel1 & (-0x10000) | (u16)(pixel1 >> 0x18));
        s32 blues = uxtb16((u32)((u16)(s32)p3 | pixel1 << 16 & (-0x10000)) >> 8);
        pixel1 = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x100000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        s32 blueSum = blues + ((u32)blues >> 16);
        self->mLumaBlocks[0][0] = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        u8 nextPair = field<u8>(ror(counter, 0x1D), 0x238664);
        s32 cbSum = (s16)blueSum * (s16)redGreenToCr + ((s16)(redGreen0 + redGreen1) * (s16)pixel1 + (redGreen0 + redGreen1 >> 16) * (pixel1 >> 16) + chromaRound);
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        counter += 0x20000000;
        p3 = &pixels[nextPair * 4];
        s32 nextOffset = (s32)p3 ^ (s32)pixels;
        s32 isLineEnd = ((u32)(counter) < (u32)0x20000000);
        if (nextOffset != 0) {
            pixel1 = field<s32>(p3, 0x4);
            p3 = (u8*)field<s32>(p3, 0x0);
        }
        chroma[64] = usat<8>((s16)blueSum * (blueToYCr >> 16) + ((s16)(redGreen0 + redGreen1) * (s16)redGreenToCr + (redGreen0 + redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xD);
        *chroma = usat<8>(cbSum >> 0xD);
        chroma = &chroma[8];
        if (isLineEnd != 0) {
            s32 skipTable = (counter << 1) + 0x238660;
            counter--;
            s16 skip = field<s16>(skipTable, -0x1E);
            if (counter == 0) break;
            self = (nn::jpeg::JpegEncoder*)((u8*)self + skip);
            chroma = &self->mCbBlock[0];
        }
    }
}

void nn::jpeg::JpegEncoder::readBgr888Mcu444(s32 mcuX, s32 mcuY)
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
        s32 redGreen0 = uxtb16(ror((u16)firstWord | firstWord << 8 & (-0x10000), 0x18));
        s32 redGreen1 = uxtb16(ror(secondWord & (-0x10000) | (u16)(secondWord >> 8), 0x18));
        s32 blues = uxtb16((u16)firstWord | secondWord << 8 & (-0x10000));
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
            self = (nn::jpeg::JpegEncoder*)((u8*)self + field<s16>(skipIndex, 0x2387BC));
        }
    }
}

void nn::jpeg::JpegEncoder::readBgr888Mcu420(s32 mcuX, s32 mcuY)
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
        s32 lowerRedGreen0 = uxtb16(ror((u16)firstWord | firstWord << 8 & (-0x10000), 0x18));
        s32 lowerRedGreen1 = uxtb16(ror(secondWord & (-0x10000) | (u16)(secondWord >> 8), 0x18));
        s32 lowerBlues = uxtb16((u16)firstWord | secondWord << 8 & (-0x10000));
        s32 upperFirstWord = field<s32>(pixels, 0x0);
        s32 upperSecondWord = field<s32>(pixels, 0x2);
        pixels = &pixels[6];
        *lumaNextLine = usat<8>((s16)lowerBlues * (s16)blueToYCr + ((s16)lowerRedGreen0 * (s16)redGreenToY + (lowerRedGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine[8] = usat<8>((lowerBlues >> 16) * (s16)blueToYCr + ((s16)lowerRedGreen1 * (s16)redGreenToY + (lowerRedGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine = &lumaNextLine[16];
        s32 upperRedGreen0 = uxtb16(ror((u16)upperFirstWord | upperFirstWord << 8 & (-0x10000), 0x18));
        secondWord = uxtb16(ror(upperSecondWord & (-0x10000) | (u16)(upperSecondWord >> 8), 0x18));
        firstWord = uxtb16((u16)upperFirstWord | upperSecondWord << 8 & (-0x10000));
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
            s32 skips = field<s32>(counter, 0x238930);
            firstWord = field<s32>(nextLine, (s32)pixels);
            secondWord = field<s32>(nextLine, (s32)pixels + 0x2);
            s32 nextLuma = (s32)((u8*)luma + (skips >> 16));
            chroma = (s16*)((u8*)chroma + -(u8)skips);
            luma = (nn::jpeg::JpegEncoder*)nextLuma;
            lumaNextLine = (s16*)(nextLuma + (s8)((u32)skips >> 8));
        }
    }
}

void nn::jpeg::JpegEncoder::readBgr888Mcu422(s32 mcuX, s32 mcuY)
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
        s32 redGreen0 = uxtb16(ror((u16)firstWord | firstWord << 8 & (-0x10000), 0x18));
        s32 redGreen1 = uxtb16(ror(secondWord & (-0x10000) | (u16)(secondWord >> 8), 0x18));
        s32 blues = uxtb16((u16)firstWord | secondWord << 8 & (-0x10000));
        secondWord = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x100000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        s32 blueSum = blues + ((u32)blues >> 16);
        firstWord = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][0] = firstWord;
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        s32 cbSum = (s16)blueSum * (s16)redGreenToCr + ((s16)(redGreen0 + redGreen1) * (s16)secondWord + (redGreen0 + redGreen1 >> 16) * (secondWord >> 16) + chromaRound);
        s32 skipTable = 0x238A48;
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

void nn::jpeg::JpegEncoder::readAbgr8888Mcu444(s32 mcuX, s32 mcuY)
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
        s32 redGreen0 = uxtb16(pixel0 & (-0x10000) | (u16)(pixel0 >> 0x18));
        s32 redGreen1 = uxtb16(pixel1 & (-0x10000) | (u16)(pixel1 >> 0x18));
        s32 blues = uxtb16((u32)((u16)pixel0 | pixel1 << 16 & (-0x10000)) >> 8);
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
            self = (nn::jpeg::JpegEncoder*)((u8*)self + field<s16>(skipIndex, 0x238B7C));
        }
    }
}

void nn::jpeg::JpegEncoder::readAbgr8888Mcu420(s32 mcuX, s32 mcuY)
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
        s32 lowerRedGreen0 = uxtb16(pixel0 & (-0x10000) | (u16)(pixel0 >> 0x18));
        s32 lowerRedGreen1 = uxtb16(pixel1 & (-0x10000) | (u16)(pixel1 >> 0x18));
        s32 lowerBlues = uxtb16((u32)((u16)pixel0 | pixel1 << 16 & (-0x10000)) >> 8);
        s32 upperPixel0 = field<s32>(pixels, 0x0);
        s32 upperPixel1 = field<s32>(pixels, 0x4);
        pixels = &pixels[8];
        *lumaNextLine = usat<8>((s16)lowerBlues * (s16)blueToYCr + ((s16)lowerRedGreen0 * (s16)redGreenToY + (lowerRedGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine[8] = usat<8>((lowerBlues >> 16) * (s16)blueToYCr + ((s16)lowerRedGreen1 * (s16)redGreenToY + (lowerRedGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        lumaNextLine = &lumaNextLine[16];
        s32 upperRedGreen0 = uxtb16(upperPixel0 & (-0x10000) | (u16)(upperPixel0 >> 0x18));
        pixel0 = uxtb16(upperPixel1 & (-0x10000) | (u16)(upperPixel1 >> 0x18));
        pixel1 = uxtb16((u32)((u16)upperPixel0 | upperPixel1 << 16 & (-0x10000)) >> 8);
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
            s32 skips = field<s32>(counter, 0x238CE4);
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

void nn::jpeg::JpegEncoder::readAbgr8888Mcu422(s32 mcuX, s32 mcuY)
{
    nn::jpeg::JpegEncoder* self = this;
    s32 rowSkips = self->mRowSkips[2][1];
    u8* pixels = &self->mPicture[(mcuY << 3) * (rowSkips + 64) + mcuX * 64];
    s32 counter = 16;
    s16* chroma = &self->mCbBlock[0];
    s32 pixel0 = field<s32>(pixels, 0x0);
    s32 pixel1 = field<s32>(pixels, 0x4);
    u8* nextPixels = &pixels[8];
    s32 redGreenToY = 0x96404C9;
    s32 yRound = 0x800;
    s32 blueToYCr = (s32)(s32)0xFEB301D3;
    for (;;) {
        s32 redGreen0 = uxtb16(pixel0 & (-0x10000) | (u16)(pixel0 >> 0x18));
        s32 redGreen1 = uxtb16(pixel1 & (-0x10000) | (u16)(pixel1 >> 0x18));
        s32 blues = uxtb16((u32)((u16)pixel0 | pixel1 << 16 & (-0x10000)) >> 8);
        pixel1 = (s32)(s32)0xFAB3FD4D;
        s32 chromaRound = 0x100000;
        s32 redGreenToCr = (s32)(s32)0xF94D0800;
        s32 blueSum = blues + ((u32)blues >> 16);
        pixel0 = usat<8>((s16)blues * (s16)blueToYCr + ((s16)redGreen0 * (s16)redGreenToY + (redGreen0 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self->mLumaBlocks[0][0] = pixel0;
        self->mLumaBlocks[0][8] = usat<8>((blues >> 16) * (s16)blueToYCr + ((s16)redGreen1 * (s16)redGreenToY + (redGreen1 >> 16) * (redGreenToY >> 16) + yRound) >> 0xC);
        self = (nn::jpeg::JpegEncoder*)&self->mLumaBlocks[0][16];
        s32 cbSum = (s16)blueSum * (s16)redGreenToCr + ((s16)(redGreen0 + redGreen1) * (s16)pixel1 + (redGreen0 + redGreen1 >> 16) * (pixel1 >> 16) + chromaRound);
        s32 skipTable = 0x238DF0;
        redGreenToY = 0x96404C9;
        yRound = 0x800;
        counter += 0x20000000;
        s32 lastCounter = counter + (s32)(s32)0xE0000000;
        if ((u32)(lastCounter + 0x20000000) >= (u32)0x20000000) {
            pixel0 = field<s32>(nextPixels, 0x0);
            pixel1 = field<s32>(nextPixels, 0x4);
            nextPixels = &nextPixels[8];
        }
        chroma[64] = usat<8>((s16)blueSum * (blueToYCr >> 16) + ((s16)(redGreen0 + redGreen1) * (s16)redGreenToCr + (redGreen0 + redGreen1 >> 16) * (redGreenToCr >> 16) + chromaRound) >> 0xD);
        *chroma = usat<8>(cbSum >> 0xD);
        chroma = &chroma[8];
        if ((u32)(lastCounter + 0x20000000) < (u32)0x20000000) {
            s16 skip = field<s16>(skipTable, counter);
            counter -= 2;
            if (counter == 0) break;
            pixel0 = field<s32>(nextPixels, rowSkips);
            pixel1 = field<s32>(nextPixels, rowSkips + 0x4);
            nextPixels = &nextPixels[rowSkips + 8];
            self = (nn::jpeg::JpegEncoder*)((u8*)self + skip);
            chroma = &self->mCbBlock[0];
        }
    }
}

void nn::jpeg::transformBlock(s16* block, u16* scales, nn::jpeg::EncoderComponent* component)
{
    s32 work[66];
    u8 nextColumn;
    s16* blockEnd = &block[64];
    s32 nextLines = 0x238FF8;
    field<s32>(work, 0x0) = (s32)scales;
    field<s32>(work, 0x4) = (s32)component;
    s32 line = (s32)work + 8;
    s32 levelShift = -0x40000;
    s32 cos4 = 0xB50100;
    do {
        s32 samples01 = field<s32>(block, 0x0);
        s32 samples76 = field<s32>(block, 0x4);
        s32 samples45 = field<s32>(block, 0x8);
        s32 samples32 = field<s32>(block, 0xC);
        block = &block[8];
        s32 sums0716 = sadd16(samples01, samples76);
        s32 diffs0716 = ssub16(samples01, samples76);
        s32 sums3425 = sadd16(samples32, samples45);
        s32 diffs3425 = ssub16(samples32, samples45);
        s32 evenDiffs = ssub16(sums0716, sums3425);
        s32 evenSums = sadd16(sums0716, sums3425);
        s32 evenTerms = evenDiffs * 0x10001;
        s32 oddSums = sadd16(diffs3425, diffs0716);
        field<s32>(line, 0x0) = (s16)evenSums * (s16)0x1000100 + (evenSums >> 16) * (0x1000100 >> 16) + levelShift;
        field<s32>(line, 0x4) = (s16)evenSums * (s16)0x1000100 - (evenSums >> 16) * (0x1000100 >> 16);
        field<s32>(line, 0x8) = (s16)evenTerms * (s16)cos4 + (evenTerms >> 16) * (cos4 >> 16);
        field<s32>(line, 0xC) = (s16)evenTerms * (s16)cos4 - (evenTerms >> 16) * (cos4 >> 16);
        s32 oddPair = (u16)diffs0716 | oddSums & (-0x10000);
        s32 oddScales1 = 0x8B0062;
        s32 oddScales2 = (s32)(s32)0xFEB200ED;
        s32 oddScales3 = 0x14EFF13;
        s32 oddScales4 = (s32)(s32)0xFF75FF9E;
        s32 oddTerms = (u16)(oddSums + (oddSums >> 16)) | diffs0716 * 0x10001 & (-0x10000);
        s32 oddPlusLine = (s16)oddPair * (s16)cos4 + (oddPair >> 16) * (cos4 >> 16);
        s32 oddMinusLine = (s16)oddPair * (s16)cos4 - (oddPair >> 16) * (cos4 >> 16);
        u8 nextLine = field<u8>(nextLines, 0x0);
        nextLines++;
        field<s32>(line, 0x10) = (s16)oddTerms * (s16)oddScales1 + (oddTerms >> 16) * (oddScales1 >> 16) + oddPlusLine;
        field<s32>(line, 0x14) = (s16)oddTerms * (s16)oddScales2 + (oddTerms >> 16) * (oddScales2 >> 16) + oddMinusLine;
        field<s32>(line, 0x18) = (s16)oddTerms * (s16)oddScales3 + (oddTerms >> 16) * (oddScales3 >> 16) + oddMinusLine;
        field<s32>(line, 0x1C) = (s16)oddTerms * (s16)oddScales4 + (oddTerms >> 16) * (oddScales4 >> 16) + oddPlusLine;
        line = (s32)work + nextLine;
    } while (block < blockEnd);
    do {
        s32 value0 = field<s32>(line, 0x0);
        s32 value7 = field<s32>(line, 0x20);
        s32 value1 = field<s32>(line, 0x40);
        s32 value6 = field<s32>(line, 0x60);
        s32 value2 = field<s32>(line, 0x80);
        s32 value5 = field<s32>(line, 0xA0);
        s32 value3 = field<s32>(line, 0xC0);
        s32 value4 = field<s32>(line, 0xE0);
        s32 evenDiff = value0 + value7 - (value3 + value4);
        s32 sum1625 = value1 + value6 + (value2 + value5);
        s32 evenTerm = value1 + value6 - (value2 + value5) + evenDiff;
        s32 sum0734 = value0 + value7 + (value3 + value4) + 128;
        s32 coefs04 = (u16)(sum0734 + sum1625 >> 8) | (sum0734 - sum1625) * 0x100 & (-0x10000);
        s32 cos4Single = 0xB5;
        s32 negativeCos4 = -0xB5;
        s32 oddMiddle = value2 - value5 + (value1 - value6);
        s32 oddOuter = value1 - value6 + (value0 - value7);
        s32 oddSum = value3 - value4 + (value0 - value7) + oddMiddle;
        s32 oddPlus = cos4Single * oddMiddle + (value0 - value7) * 0x100 + 0x8000;
        s32 oddMinus = negativeCos4 * oddMiddle + (value0 - value7) * 0x100 + 0x8000;
        s32 currentScales = field<s32>(work, 0x0);
        s32 coefs = field<s32>(work, 0x4);
        s32 oddTerm17 = oddOuter * 0x8B + oddSum * 0x62;
        s32 oddTerm35 = oddOuter * 0x14E + oddSum * (-0xED);
        s32 scales01 = field<s32>(currentScales, 0x0);
        s32 scales23 = field<s32>(currentScales, 0x4);
        s32 scales45 = field<s32>(currentScales, 0x8);
        s32 scales67 = field<s32>(currentScales, 0xC);
        nextColumn = field<u8>(nextLines, 0x0);
        nextLines++;
        field<s32>(coefs, 0x0) = (u16)((s16)coefs04 * (s16)scales01 + 0x800 >> 0xC) | ((oddPlus + oddTerm17 >> 16) * (scales01 >> 16) + 0x800) * 16 & (-0x10000);
        field<s32>(coefs, 0x4) = (u16)((cos4Single * evenTerm + (evenDiff << 8) + 0x8000 >> 16) * (s16)scales23 + 0x800 >> 0xC) | ((oddMinus + oddTerm35 >> 16) * (scales23 >> 16) + 0x800) * 16 & (-0x10000);
        field<s32>(coefs, 0x8) = (u16)((coefs04 >> 16) * (s16)scales45 + 0x800 >> 0xC) | ((oddMinus - oddTerm35 >> 16) * (scales45 >> 16) + 0x800) * 16 & (-0x10000);
        field<s32>(coefs, 0xC) = (u16)((negativeCos4 * evenTerm + (evenDiff << 8) + 0x8000 >> 16) * (s16)scales67 + 0x800 >> 0xC) | ((oddPlus - oddTerm17 >> 16) * (scales67 >> 16) + 0x800) * 16 & (-0x10000);
        field<s32>(work, 0x0) = currentScales + 16;
        field<s32>(work, 0x4) = coefs + 16;
        line = (s32)work + nextColumn;
    } while (nextColumn != 0xFF);
}

s32 nn::jpeg::JpegEncoder::encode()
{
    s32 freeBits;
    u32 size;
    s32 error;
    s32 huffmanSize = 0;
    u8* output = mOutput;
    u8* header = &output[mSize];
    u32 outputSize = mOutputSize;
    if (!mIsHuffmanTableOmitted) huffmanSize = 0x1A4;
    if (&output[outputSize] > &header[huffmanSize + 167]) {
        memcpy(header, (void*)sFrameHeaderTemplate, 0x17);
        header[5] = mHeight >> 8;
        s32 i = 32;
        header[6] = mHeight;
        header[7] = mWidth >> 8;
        header[8] = mWidth;
        header[11] = mSamplingV | mSamplingH << 4;
        u8* lumaOut = &header[24];
        u8* lumaZigzag = &sStandardChromaQuantTable[63];
        header[23] = 0;
        do {
            u8* lumaOut2 = &lumaOut[1];
            i--;
            *lumaOut = mLumaQuantTable[lumaZigzag[1]];
            lumaOut = &lumaOut[2];
            u8 lumaPosition = lumaZigzag[2];
            lumaZigzag = &lumaZigzag[2];
            *lumaOut2 = mLumaQuantTable[lumaPosition];
        } while (i != 0);
        u8* out = &lumaOut[1];
        *lumaOut = 1;
        u8* chromaZigzag = &sStandardChromaQuantTable[63];
        s32 j = 32;
        do {
            u8* out2 = &out[1];
            j--;
            *out = mChromaQuantTable[chromaZigzag[1]];
            out = &out[2];
            u8 chromaPosition = chromaZigzag[2];
            chromaZigzag = &chromaZigzag[2];
            *out2 = mChromaQuantTable[chromaPosition];
        } while (j != 0);
        if (huffmanSize != 0) {
            memcpy(out, (void*)sStandardHuffmanSegment, 0x1A4);
            out = &out[420];
        }
        memcpy(out, (void*)sScanHeaderTemplate, 0xE);
        mSize = (s32)&out[(s32)mOutput * -1 + 14];
        mLastBits = 0;
        mFreeBits = 8;
        mLuma.mLastDc = 0;
        mCb.mLastDc = 0;
        mCr.mLastDc = 0;
        startBits();
        for (s32 mcuY = 0; mMcuNumY > (u32)mcuY; mcuY++) {
            for (s32 mcuX = 0; mMcuNumX > (u32)mcuX; mcuX++) {
                ((void (*)(s32, s32, s32))mReadMcu)((s32)this, mcuX, mcuY);
                for (s32 blockIndex = 0; mLumaBlockNum > (u32)blockIndex; blockIndex++) {
                    nn::jpeg::transformBlock(&mLumaBlocks[blockIndex][0], &mLumaScales[0], &mLuma);
                    if (!encodeBlock(&mLuma)) goto LE2;
                }
                nn::jpeg::transformBlock(&mCbBlock[0], &mChromaScales[0], &mCb);
                if (!encodeBlock(&mCb)) goto LE2;
                nn::jpeg::transformBlock(&mCrBlock[0], &mChromaScales[0], &mCr);
                if (!encodeBlock(&mCr)) goto LE2;
            }
        }
        finishBits();
        s32 v21 = mFreeBits;
        s32 v22 = 8;
        if (v21 != v22) {
            s32 padBits = 7;
            for (;;) {
                freeBits = (u8)(mFreeBits - 1);
                mFreeBits = freeBits;
                if (freeBits == 0) {
                    mOutput[mSize] = mLastBits;
                    size = mSize;
                    if (mLastBits != 0xFF) {
                        mSize = (s32)size + 1;
                        if ((s32)size + 1 >= mOutputSize) {
                            error = -9;
                            if (mError != cJpegError_None) goto LE2;
                            goto LCA;
                        }
                    } else {
                        if ((s32)size + 2 >= mOutputSize) break;
                        mOutput[size + 1] = 0;
                        mSize = (s32)mSize + 2;
                    }
                    mLastBits = 0;
                    mFreeBits = 8;
                    goto LCE;
                LCA:;
                    mError = (JpegError)error;
                    goto LE2;
                }
            LCE:;
                padBits--;
                v21 = padBits + 1;
                v22 = 1;
                if (v21 == v22) goto LD0;
            }
            error = -9;
            if (mError != cJpegError_None) goto LE2;
            goto LCA;
        }
    LD0:;
        u32 endPosition = mSize;
        if ((s32)endPosition + 2 <= mOutputSize) {
            mOutput[endPosition] = 0xFF;
            mOutput[mSize + 1] = 0xD9;
            s32 finalSize = (s32)mSize + 2;
            mSize = finalSize;
            return finalSize;
        }
    }
LE2:;
    if (mError == cJpegError_None) mError = (JpegError)247;
    return 0;
}

void nn::jpeg::JpegMpoEncoder::resetParam()
{
    s32 dateTime0 = field<s32>(this, 0x4C);
    s32 dateTime1 = field<s32>(this, 0x50);
    s32 dateTime2 = field<s32>(this, 0x54);
    s32 dateTime3 = field<s32>(this, 0x58);
    s32 dateTime4 = field<s32>(this, 0x5C);
    __aeabi_memclr(&mParam, 0xF8);
    field<s32>(this, 0x4C) = dateTime0;
    field<s32>(this, 0x50) = dateTime1;
    field<s32>(this, 0x54) = dateTime2;
    field<s32>(this, 0x58) = dateTime3;
    field<s32>(this, 0x5C) = dateTime4;
    mParam.mThumbnailWidth = 0xA0;
    mParam.mThumbnailHeight = 0x78;
    mParam.mThumbnailSampling = cJpegSampling_Yuv422;
    mEncoder->clearExifTags();
}

void nn::jpeg::ExifJpegEncoder::clearExifTags()
{
    __aeabi_memclr((void*)mExifTags, 0x33C);
    mExifTags[0].mTag = cExifTagId_Make;
    mExifTags[0].mType = cExifType_Ascii;
    mExifTags[0].mSize = 9;
    mExifTags[0].mData = (void*)"Nintendo";
    mExifTags[1].mTag = cExifTagId_Model;
    mExifTags[1].mType = cExifType_Ascii;
    mExifTags[1].mSize = 0xD;
    s32 yResolutionTag = 0x11A | 2 >> 1;
    mExifTags[1].mData = (void*)"Nintendo 3DS";
    mExifTags[3].mTag = cExifTagId_XResolution;
    mExifTags[3].mType = cExifType_Rational;
    mExifTags[3].mSize = 8;
    mExifTags[3].mData = (void*)sExifResolution72Dpi;
    mExifTags[4].mTag = (ExifTagId)yResolutionTag;
    mExifTags[4].mType = cExifType_Rational;
    mExifTags[4].mSize = 8;
    mExifTags[4].mData = (void*)sExifResolution72Dpi;
    mExifTags[5].mTag = cExifTagId_ResolutionUnit;
    mExifTags[5].mType = cExifType_Short;
    mExifTags[5].mData = (void*)&sExifResolutionUnitInch;
    mExifTags[5].mSize = 2;
    mExifTags[8].mTag = cExifTagId_YCbCrPositioning;
    mExifTags[8].mType = cExifType_Short;
    mExifTags[8].mData = (void*)&sExifYCbCrPositioningCentered;
    mExifTags[8].mSize = 2;
    mExifTags[9].mTag = cExifTagId_ExifIfd;
    mExifTags[9].mType = cExifType_Long;
    mExifTags[9].mSize = 4;
    mExifTags[9].mData = &mExifIfdOffset;
    mExifTags[11].mTag = cExifTagId_ExifVersion;
    mExifTags[11].mType = cExifType_Undefined;
    mExifTags[11].mSize = 4;
    mExifTags[11].mData = (void*)sExifVersion;
    mExifTags[14].mTag = cExifTagId_ComponentsConfiguration;
    mExifTags[14].mType = cExifType_Undefined;
    mExifTags[14].mSize = 4;
    mExifTags[14].mData = (void*)sComponentsConfiguration;
    mExifTags[16].mTag = cExifTagId_FlashpixVersion;
    mExifTags[16].mType = cExifType_Undefined;
    mExifTags[16].mSize = 4;
    mExifTags[16].mData = (void*)sFlashpixVersion;
    mExifTags[17].mTag = cExifTagId_ColorSpace;
    mExifTags[17].mType = cExifType_Short;
    mExifTags[17].mSize = 2;
    mExifTags[17].mData = (void*)&sExifColorSpaceSrgb;
    mExifTags[18].mTag = cExifTagId_PixelXDimension;
    mExifTags[18].mType = cExifType_Long;
    mExifTags[18].mSize = 4;
    mExifTags[18].mData = &mExifWidth;
    s32 pixelYDimensionTag = 0xA002 | 4 >> 2;
    mExifTags[19].mTag = (ExifTagId)pixelYDimensionTag;
    mExifTags[19].mType = cExifType_Long;
    mExifTags[19].mSize = 4;
    mExifTags[19].mData = &mExifHeight;
    mExifTags[20].mTag = (ExifTagId)(pixelYDimensionTag + (4 >> 1));
    mExifTags[20].mType = cExifType_Long;
    mExifTags[20].mSize = 4;
    mExifTags[20].mData = &mInteroperabilityIfdOffset;
    mExifTags[29].mTag = (ExifTagId)1;
    mExifTags[29].mType = cExifType_Ascii;
    mExifTags[29].mSize = 4;
    mExifTags[29].mData = (void*)"R98";
    mExifTags[30].mTag = (ExifTagId)2;
    mExifTags[30].mType = cExifType_Undefined;
    mExifTags[30].mSize = 4;
    mExifTags[30].mData = (void*)sInteroperabilityVersion;
    mExifTags[31].mTag = cExifTagId_DsiSignature;
    mExifTags[31].mType = cExifType_Ascii;
    mExifTags[31].mSize = 0x12;
    mExifTags[31].mData = (void*)"JPEG Exif Ver 2.2";
    mExifTags[63].mTag = cExifTagId_Compression;
    mExifTags[63].mType = cExifType_Short;
    mExifTags[63].mSize = 2;
    mExifTags[63].mData = (void*)&sExifCompressionJpeg;
    mExifTags[64].mTag = cExifTagId_XResolution;
    mExifTags[64].mType = cExifType_Rational;
    mExifTags[64].mSize = 8;
    mExifTags[64].mData = (void*)sExifResolution72Dpi;
    mExifTags[65].mTag = (ExifTagId)yResolutionTag;
    mExifTags[65].mType = cExifType_Rational;
    mExifTags[65].mSize = 8;
    mExifTags[65].mData = (void*)sExifResolution72Dpi;
    mExifTags[66].mTag = cExifTagId_ResolutionUnit;
    mExifTags[66].mType = cExifType_Short;
    mExifTags[66].mSize = 2;
    mExifTags[66].mData = (void*)&sExifResolutionUnitInch;
    mExifTags[67].mTag = cExifTagId_ThumbnailOffset;
    mExifTags[67].mType = cExifType_Long;
    mExifTags[67].mSize = 4;
    mExifTags[67].mData = &mThumbnailOffset;
    mExifTags[68].mTag = (ExifTagId)((4 >> 2) + 0x201);
    mExifTags[68].mType = cExifType_Long;
    mExifTags[68].mSize = 4;
    mExifTags[68].mData = &mThumbnailSize;
}

s32 nn::jpeg::calcPictureSize(s32 width, s32 height, JpegPixelFormat format)
{
    s32 bytesPerPixel = 0;
    s32 paddedWidth = width + 7;
    s32 paddedHeight = height + 7;
    switch (format) {
    case cJpegPixelFormat_Yuyv422:
        width = width + 1 & ~1;
        break;
    case cJpegPixelFormat_Rgb565:
        break;
    case cJpegPixelFormat_Rgb565Block8:
        width = paddedWidth & ~7;
        height = paddedHeight & ~7;
        break;
    case cJpegPixelFormat_Rgb888: case cJpegPixelFormat_Bgr888:
        bytesPerPixel = 3;
        goto L22;
    case cJpegPixelFormat_Bgr888Block8:
        width = paddedWidth & ~7;
        height = paddedHeight & ~7;
        bytesPerPixel = 3;
        goto L22;
    case cJpegPixelFormat_Rgba8888: case cJpegPixelFormat_Abgr8888:
        bytesPerPixel = 4;
        goto L22;
    case cJpegPixelFormat_Abgr8888Block8:
        width = paddedWidth & ~7;
        height = paddedHeight & ~7;
        bytesPerPixel = 4;
        goto L22;
    default:
        goto L22;
    }
    bytesPerPixel = 2;
L22:;
    s32 rowSize = (s32)((s64)((u64)(u32)width * (u32)bytesPerPixel));
    s32 size = (s32)((s64)((u64)(u32)height * (u32)rowSize));
    s32 v6 = size;
    s32 v7 = size;
    if (0 != height * (s32)(((s64)((u64)(u32)width * (u32)bytesPerPixel)) >> 32) + (s32)(((s64)((u64)(u32)height * (u32)rowSize)) >> 32) || v7 != v6) size = 0;
    return size;
}

enum JpegMarker
{
    cJpegMarker_Start = 0xFF,
    cJpegMarker_BaselineFrame = 0xC0,
    cJpegMarker_ExtendedFrame = 0xC1,
    cJpegMarker_HuffmanTables = 0xC4,
    cJpegMarker_StartOfImage = 0xD8,
    cJpegMarker_EndOfImage = 0xD9,
    cJpegMarker_StartOfScan = 0xDA,
    cJpegMarker_QuantTables = 0xDB,
    cJpegMarker_RestartInterval = 0xDD,
    cJpegMarker_App1 = 0xE1,        // Exif
    cJpegMarker_App2 = 0xE2,        // Multi-Picture Format
};

// What was found of a picture so far (mFoundParts, mRequiredParts).
enum JpegPart
{
    cJpegPart_Frame = 0x1,
    cJpegPart_LumaDcTable = 0x10,
    cJpegPart_ChromaDcTable = 0x20,
    cJpegPart_LumaAcTable = 0x40,
    cJpegPart_ChromaAcTable = 0x80,
    cJpegPart_HuffmanTables = 0xF0,
    cJpegPart_QuantTables = 0x1000,
    cJpegPart_Picture = 0x10000,
};

enum { cJpegFlag_StandardHuffmanTables = 0x1 };
enum { cQuantTableNum = 3, cBlockSize = 64 };
enum { cHuffmanCodeSizeMax = 16, cHuffmanCodeNumMax = 256, cShortCodeSizeMax = 8 };

// The two parts of a Huffman table in mHuffmanTables; first those of this kind for all four tables...
struct HuffmanSymbols
{
    u8 mCodeNums[cHuffmanCodeSizeMax + 1];                              // for each size
    u8 mPadding[3];
    u8 mSymbols[cHuffmanCodeNumMax];                                    // only 16 for the tables of the first coefficient
};

// ... and then those of this kind.
struct HuffmanSearch
{
    s32 mFirstCodes[cHuffmanCodeSizeMax + 1];                           // for each size
    s32 mLastCodes[cHuffmanCodeSizeMax + 2];
    u16 mFirstIndices[cHuffmanCodeSizeMax + 1];
    u8 mShortSizes[1 << cShortCodeSizeMax];                             // for each value of the next eight bits
    u8 mShortSymbols[1 << cShortCodeSizeMax];
};

enum
{
    cHuffmanSymbolsOffset_Ac = 0x24,
    cHuffmanSymbolsOffset_Chroma = 0x138,
    cHuffmanSearchOffset = 0x270,
    cHuffmanSearchOffset_Ac = sizeof(HuffmanSearch),
    cHuffmanSearchOffset_Chroma = 2 * sizeof(HuffmanSearch),
    cHuffmanTablesSize = 0x1800,
    // of the last table's symbols for short codes
    cLastShortSymbolsOffset = cHuffmanSearchOffset + 3 * sizeof(HuffmanSearch) + 0x1AE,
};

static bool failDecoding(nn::jpeg::JpegDecoder* decoder, JpegError error)
{
    if (decoder->mError == cJpegError_None) decoder->mError = error;
    return false;
}

static u32 readBigEndian16(const u8* data)
{
    return data[0] << 8 | data[1];
}

static s32 alignToFormat(s32 size, JpegPixelFormat format, bool isWidth)
{
    switch (format) {
    case cJpegPixelFormat_Yuyv422:
        return isWidth ? size + 1 & ~1 : size;
    case cJpegPixelFormat_Rgb565:
    case cJpegPixelFormat_Rgb888:
    case cJpegPixelFormat_Rgba8888:
    case cJpegPixelFormat_Bgr888:
    case cJpegPixelFormat_Abgr8888:
        return size;
    case cJpegPixelFormat_Rgb565Block8:
    case cJpegPixelFormat_Bgr888Block8:
    case cJpegPixelFormat_Abgr8888Block8:
        return size + 7 & ~7;
    default:
        return 0;
    }
}

static bool chooseMcuWriter(nn::jpeg::JpegDecoder* decoder)
{
    // The tables' first entry is for a sampling of 1 by 1.
    const s32 index = decoder->mPixelFormat * 4 + decoder->mSamplingV * 2 + decoder->mSamplingH;
    decoder->mWriteMcu = NULL;
    const bool isWhole = (decoder->mWidth & decoder->mMcuWidth - 1) == 0 && (decoder->mHeight & decoder->mMcuHeight - 1) == 0;
    if (isWhole) decoder->mWriteMcu = sWriteMcuFunctions[index];
    if (decoder->mWriteMcu == NULL) {
        decoder->mWriteMcu = sWriteMcuClippedFunctions[index];
        if (decoder->mWriteMcu == NULL) return failDecoding(decoder, cJpegError_Internal);
    }
    if (decoder->mShrinkShift != 0) {
        decoder->mWriteMcu = sWriteMcuShrunkFunctions[index];
        if (decoder->mWriteMcu == NULL) return failDecoding(decoder, cJpegError_Internal);
    }
    return true;
}

// The picture's size and how its colors are stored.
static bool readFrame(nn::jpeg::JpegDecoder* decoder, u32 segmentSize)
{
    const u8* segment = &decoder->mData[decoder->mPosition];
    decoder->mHeight = readBigEndian16(&segment[3]);
    decoder->mWidth = readBigEndian16(&segment[5]);
    const u8 sampling = segment[9];
    decoder->mPosition += segmentSize;
    if (decoder->mIsHeaderOnly) return true;

    if (sampling != 0x11 && sampling != 0x21 && sampling != 0x12 && sampling != 0x22) return failDecoding(decoder, cJpegError_UnsupportedSampling);
    decoder->mSamplingH = sampling >> 4;
    decoder->mSamplingV = sampling & 0xF;
    decoder->mMcuWidth = (sampling >> 4) * 8;
    decoder->mMcuHeight = (sampling & 0xF) * 8;

    const s32 width = decoder->mWidth;
    const s32 height = decoder->mHeight;
    if (width == 0 || height == 0 || width > decoder->mMaxWidth || height > decoder->mMaxHeight) return failDecoding(decoder, cJpegError_PictureTooLarge);
    if (decoder->mRequiredWidth != 0 && decoder->mRequiredWidth != width) return failDecoding(decoder, cJpegError_WrongSize);
    if (decoder->mRequiredHeight != 0 && decoder->mRequiredHeight != height) return failDecoding(decoder, cJpegError_WrongSize);

    const s32 roundUp = lsl(1, decoder->mShrinkShift) - 1;
    const u32 outputWidth = alignToFormat(asr(width + roundUp, decoder->mShrinkShift), decoder->mPixelFormat, true);
    const u32 outputHeight = alignToFormat(asr(height + roundUp, decoder->mShrinkShift), decoder->mPixelFormat, false);
    if ((u32)decoder->mStride < outputWidth) decoder->mStride = outputWidth;
    if ((u32)decoder->mOutputHeight < outputHeight) decoder->mOutputHeight = outputHeight;
    const u32 outputSize = nn::jpeg::calcPictureSize(decoder->mStride, decoder->mOutputHeight, decoder->mPixelFormat);
    if (outputSize > decoder->mOutputSize) return failDecoding(decoder, cJpegError_Internal);

    if (decoder->mSamplingH == 0 || decoder->mSamplingH > 2 || decoder->mSamplingV == 0 || decoder->mSamplingV > 2) return failDecoding(decoder, cJpegError_UnsupportedSampling);
    decoder->mLumaBlockNum = decoder->mSamplingH * decoder->mSamplingV;
    if (!chooseMcuWriter(decoder)) return false;
    decoder->mFoundParts |= cJpegPart_Frame;
    decoder->mRequiredParts |= cJpegPart_Picture;
    return true;
}

// Gives each symbol its code: they count up, and get a bit longer where the next size starts.
static bool makeHuffmanCodes(nn::jpeg::JpegDecoder* decoder, const HuffmanSymbols* table)
{
    s32 num = 0;
    for (s32 size = 1; size <= cHuffmanCodeSizeMax; size++) {
        for (s32 i = 1; i <= table->mCodeNums[size] && num <= cHuffmanCodeNumMax; i++) decoder->mHuffmanSizes[num++] = size;
    }
    if (num > cHuffmanCodeNumMax) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
    decoder->mHuffmanSizes[num] = 0;

    s32 code = 0;
    s32 index = 0;
    for (s32 size = decoder->mHuffmanSizes[0]; decoder->mHuffmanSizes[index] != 0; size++) {
        while (decoder->mHuffmanSizes[index] == size) {
            decoder->mHuffmanCodes[index++] = code++;
            if (index > cHuffmanCodeNumMax) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
        }
        code <<= 1;
    }
    return true;
}

static bool makeHuffmanSearch(nn::jpeg::JpegDecoder* decoder, HuffmanSearch* search, const HuffmanSymbols* table)
{
    s32 index = 0;
    for (s32 size = 1; size <= cHuffmanCodeSizeMax; size++) {
        if (table->mCodeNums[size] == 0) {
            search->mLastCodes[size] = -1;
            continue;
        }
        search->mFirstIndices[size] = index;
        search->mFirstCodes[size] = decoder->mHuffmanCodes[index];
        index += table->mCodeNums[size];
        if (index > cHuffmanCodeNumMax) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
        search->mLastCodes[size] = decoder->mHuffmanCodes[index - 1];
    }
    search->mLastCodes[cHuffmanCodeSizeMax + 1] = 0xFFFFF;              // no code is above it: a search ends here
    return true;
}

// Short codes are looked up with the next eight bits, whatever follows the code.
static bool makeShortHuffmanCodes(nn::jpeg::JpegDecoder* decoder, HuffmanSearch* search, const HuffmanSymbols* table)
{
    const s32 sizesOffset = search->mShortSizes - decoder->mHuffmanTables;
    const s32 symbolsOffset = search->mShortSymbols - decoder->mHuffmanTables;
    s32 index = 0;
    for (s32 size = 1; size <= cShortCodeSizeMax; size++) {
        for (s32 i = 1; i <= table->mCodeNums[size]; i++, index++) {
            if (index > cHuffmanCodeNumMax) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
            const s32 num = 1 << cShortCodeSizeMax - size;
            const s32 first = decoder->mHuffmanCodes[index] << cShortCodeSizeMax - size;
            if (first + cLastShortSymbolsOffset < 0 || first + num - 1 + cLastShortSymbolsOffset >= cHuffmanTablesSize) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
            for (s32 entry = first; entry < first + num; entry++) {
                if (sizesOffset + entry < 0 || symbolsOffset + entry >= cHuffmanTablesSize) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
                decoder->mHuffmanTables[sizesOffset + entry] = size;
                decoder->mHuffmanTables[symbolsOffset + entry] = table->mSymbols[index];
            }
        }
    }
    return true;
}

static bool readHuffmanTables(nn::jpeg::JpegDecoder* decoder, u32 segmentSize)
{
    const u8* data = decoder->mData;
    u32 position = decoder->mPosition + 2;
    if (position >= decoder->mDataSize) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
    decoder->mPosition += segmentSize;
    while (position < decoder->mPosition) {
        if (position + 1 + cHuffmanCodeSizeMax >= decoder->mDataSize) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
        const u8 id = data[position++];
        const bool isChroma = (id & 0x1) != 0;
        const bool isAc = (id & 0x10) != 0;
        HuffmanSymbols* table = (HuffmanSymbols*)&decoder->mHuffmanTables[(isChroma ? cHuffmanSymbolsOffset_Chroma : 0) + (isAc ? cHuffmanSymbolsOffset_Ac : 0)];
        HuffmanSearch* search = (HuffmanSearch*)&decoder->mHuffmanTables[cHuffmanSearchOffset + (isChroma ? cHuffmanSearchOffset_Chroma : 0) + (isAc ? cHuffmanSearchOffset_Ac : 0)];

        s32 symbolNum = 0;
        table->mCodeNums[0] = 0;
        for (s32 size = 1; size <= cHuffmanCodeSizeMax; size++) {
            table->mCodeNums[size] = data[position++];
            symbolNum += table->mCodeNums[size];
        }
        if (position + symbolNum >= decoder->mDataSize) return failDecoding(decoder, cJpegError_BrokenHuffmanTable);
        for (s32 i = 0; i < symbolNum; i++) table->mSymbols[i] = data[position++];

        if (!makeHuffmanCodes(decoder, table)) return false;
        if (!makeHuffmanSearch(decoder, search, table)) return false;
        if (!makeShortHuffmanCodes(decoder, search, table)) return false;

        switch (id) {
        case 0x00:
            decoder->mFoundParts |= cJpegPart_LumaDcTable;
            break;
        case 0x01:
            decoder->mFoundParts |= cJpegPart_ChromaDcTable;
            break;
        case 0x10:
            decoder->mFoundParts |= cJpegPart_LumaAcTable;
            break;
        case 0x11:
            decoder->mFoundParts |= cJpegPart_ChromaAcTable;
            break;
        default:
            return failDecoding(decoder, cJpegError_Internal);
        }
    }
    return true;
}

// What each coefficient is multiplied with, together with what the transformation of a block leaves out.
static bool readQuantTables(nn::jpeg::JpegDecoder* decoder, u32 segmentSize)
{
    const u8* data = decoder->mData;
    u32 position = decoder->mPosition + 2;
    decoder->mPosition += segmentSize;
    while (position < decoder->mPosition) {
        const u8 info = data[position];
        const u32 id = info & 0xF;
        if (id >= cQuantTableNum) return failDecoding(decoder, cJpegError_BrokenQuantTable);
        position++;
        s16* table = decoder->mQuantTables[id];
        if ((info & 0xF0) != 0) {
            if (position + 2 * cBlockSize >= decoder->mDataSize) return failDecoding(decoder, cJpegError_QuantTableCutOff);
            for (s32 i = 0; i < cBlockSize; i++, position += 2) table[sQuantTablePositions[i]] = ((s32)readBigEndian16(&data[position]) * sIdctScales[i] * 0x20 + 0x8000) >> 16;
        } else {
            if (position + cBlockSize >= decoder->mDataSize) return failDecoding(decoder, cJpegError_QuantTableCutOff);
            for (s32 i = 0; i < cBlockSize; i++, position++) table[sQuantTablePositions[i]] = (data[position] * sIdctScales[i] + 0x400) >> 11;
        }
    }
    decoder->mFoundParts |= cJpegPart_QuantTables;
    return true;
}

// After each interval the picture's data starts anew at a whole byte, behind a marker.
static void restartScan(nn::jpeg::JpegDecoder* decoder)
{
    decoder->mRestartCounter = decoder->mRestartInterval;
    decoder->finishBits();
    if (decoder->mFreeBits > 7) decoder->mPosition -= decoder->mLastByte == cJpegMarker_Start ? 2 : 1;
    decoder->mPosition += 2;
    decoder->mFreeBits = 0;
    decoder->mLastDcs[2] = 0;
    decoder->mLastDcs[1] = 0;
    decoder->mLastDcs[0] = 0;
    decoder->startBits();
}

static bool decodeMcu(nn::jpeg::JpegDecoder* decoder)
{
    for (s32 i = 0; i < decoder->mLumaBlockNum; i++) {
        decoder->decodeBlock(0, &decoder->mLastDcs[0]);
        decoder->transformBlock(decoder->mLuma[i], 0);
    }
    decoder->decodeBlock(2, &decoder->mLastDcs[1]);
    decoder->transformBlock(decoder->mCb, cBlockSize);
    decoder->decodeBlock(2, &decoder->mLastDcs[2]);
    decoder->transformBlock(decoder->mCr, cBlockSize);
    return *(const s32*)&decoder->mError == 0;                          // mMcuError too, with one look
}

static bool decodeScan(nn::jpeg::JpegDecoder* decoder)
{
    enum { cScanHeadSize = 12 };

    if ((decoder->mFoundParts & cJpegPart_Picture) != 0) return failDecoding(decoder, cJpegError_BrokenScan);
    if ((decoder->mFoundParts & cJpegPart_Frame) == 0) return failDecoding(decoder, cJpegError_NoFrame);
    if ((decoder->mFoundParts & cJpegPart_QuantTables) == 0) return failDecoding(decoder, cJpegError_NoQuantTable);
    if ((cJpegPart_HuffmanTables & ~decoder->mFoundParts) != 0) {
        if ((decoder->mFlags & cJpegFlag_StandardHuffmanTables) == 0) return failDecoding(decoder, cJpegError_NoHuffmanTable);
        memcpy(decoder->mHuffmanTables, sStandardHuffmanTables, cHuffmanTablesSize);
    }
    if (decoder->mPosition + cScanHeadSize >= decoder->mDataSize) return failDecoding(decoder, cJpegError_BrokenScan);
    decoder->mPosition += cScanHeadSize;

    decoder->startBits();
    if (decoder->mWriteMcu == NULL) return failDecoding(decoder, cJpegError_Internal);
    for (s32 y = 0; y < decoder->mHeight; y += decoder->mMcuHeight) {
        for (s32 x = 0; x < decoder->mWidth; x += decoder->mMcuWidth) {
            if (decoder->mRestartInterval != 0 && --decoder->mRestartCounter == 0) restartScan(decoder);
            if (!decodeMcu(decoder)) {
                decoder->finishBits();
                if (decoder->mMcuError != 0) failDecoding(decoder, cJpegError_BrokenBlock);
                return false;
            }
            ((void (*)(nn::jpeg::JpegDecoder*, s32, s32))decoder->mWriteMcu)(decoder, x, y);
        }
    }
    decoder->finishBits();
    decoder->mFoundParts |= cJpegPart_Picture;
    return true;
}

// What went wrong is in mError.
void nn::jpeg::JpegDecoder::decode()
{
    const u8* data = mData;
    if (mPosition + 2 >= mDataSize || data[mPosition] != cJpegMarker_Start || data[mPosition + 1] != cJpegMarker_StartOfImage) {
        failDecoding(this, cJpegError_NoJpeg);
        return;
    }
    mPosition += 2;

    bool isInThumbnail = false;
    mRestartCounter = 0;
    mRestartInterval = 0;
    while (mPosition + 1 < mDataSize) {
        if (data[mPosition++] != cJpegMarker_Start) continue;
        const u8 marker = data[mPosition++];
        if (marker == cJpegMarker_EndOfImage) break;
        if (mPosition + 1 >= mDataSize) {
            failDecoding(this, cJpegError_SegmentCutOff);
            return;
        }
        const u32 segmentSize = readBigEndian16(&data[mPosition]);

        // The thumbnail is a whole picture inside the Exif data.
        if (marker == cJpegMarker_StartOfImage && !isInThumbnail) {
            if (mIsThumbnail) {
                isInThumbnail = true;
                mFoundParts = 0;
                mRequiredParts = 0;
                mRestartCounter = 0;
                mRestartInterval = 0;
            }
            continue;
        }
        if (marker == cJpegMarker_App1 && !isInThumbnail && !mHasExif) {
            mHasExif = true;
            if (!readExif(segmentSize)) {
                failDecoding(this, cJpegError_BrokenExif);
                return;
            }
            continue;
        }
        if (marker == cJpegMarker_App2 && !isInThumbnail) {
            if (!readMpf(segmentSize)) {
                failDecoding(this, cJpegError_BrokenMpf);
                return;
            }
            mPosition += segmentSize;
            continue;
        }

        if (marker == cJpegMarker_StartOfScan) {
            if (mIsHeaderOnly) {
                if (mIsThumbnail && !isInThumbnail) failDecoding(this, cJpegError_NoThumbnail);
                return;
            }
            if (!decodeScan(this)) return;
            break;
        }
        switch (marker) {
        case cJpegMarker_BaselineFrame:
        case cJpegMarker_ExtendedFrame:
            if (mPosition + 9 >= mDataSize) {
                failDecoding(this, cJpegError_BrokenFrame);
                return;
            }
            if (mIsThumbnail && !isInThumbnail) {
                failDecoding(this, cJpegError_NoThumbnail);
                return;
            }
            if (!readFrame(this, segmentSize)) return;
            break;
        case cJpegMarker_HuffmanTables:
            if (!readHuffmanTables(this, segmentSize)) return;
            break;
        case cJpegMarker_QuantTables:
            if (!readQuantTables(this, segmentSize)) return;
            break;
        case cJpegMarker_RestartInterval:
            if (mPosition + 3 >= mDataSize) {
                failDecoding(this, cJpegError_BrokenRestartInterval);
                return;
            }
            mRestartInterval = readBigEndian16(&data[mPosition + 2]);
            mRestartCounter = mRestartInterval + 1;
            mPosition += segmentSize;
            break;
        default:
            mPosition += segmentSize;
            break;
        }
    }

    if (mPosition > mDataSize) {
        failDecoding(this, cJpegError_PictureCutOff);
    } else if ((mFoundParts & cJpegPart_Picture) == 0) {
        failDecoding(this, cJpegError_NoScan);
    } else if ((mRequiredParts & ~mFoundParts) != 0) {
        failDecoding(this, cJpegError_MissingPart);
    }
}
