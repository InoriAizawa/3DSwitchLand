#include "Library/Nn/JpegWriteMcuRgb565.hpp"

#include "Library/Nn/JpegWriteMcu.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::jpeg::JpegDecoder::writeRgb565Mcu420Clipped(s32 x, s32 y)
{
    u8* output = &mOutput[mStride * y * 2 + x * 2];
    for (s32 i = 0; i < 2; i++) {
        s32 blockY = y + (i << 3);
        for (s32 j = 0; j < 2; j++) {
            s32 row = 0;
            s32 lumaBlock = j + (i << 1);
            s32 blockX = x + (j << 3);
            while (blockY + row < mHeight) {
                s32 pixelIndex = (row + (i << 3)) * mStride + (j << 3);
                s32 lumaIndex = (row + (lumaBlock << 3)) * 8;
                s32 k = 0;
                s32 chromaRow = row >> 1;
                while (blockX + k < mWidth) {
                    s32 chroma = (s32)((u8*)this + (k >> 1) + j * 4 + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 cr = field<u8>(chroma, 0x3C0);
                    u8 luma = mLuma[0][lumaIndex];
                    k++;
                    u8* pixel = &output[pixelIndex * 2];
                    lumaIndex++;
                    pixelIndex++;
                    field<u16>(pixel, 0x0) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
                    if (k >= 8) break;
                }
                s32 nextRow = row + 1;
                row++;
                if (nextRow >= 8) break;
            }
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565Mcu444Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y && lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 row = 0;
        u8* output = &mOutput[asr(y, shrinkShift) * mStride * 2 + asr(x, shrinkShift) * 2];
        while (y + row < mHeight) {
            s32 lumaIndex = row << 3;
            s32 pixelIndex = asr(row, shrinkShift) * mStride;
            s32 column = 0;
            while (x + column < mWidth) {
                u8 luma = mLuma[0][lumaIndex];
                u8 cb = mCb[lumaIndex];
                u8 cr = mCr[lumaIndex];
                column += lsl(1, shrinkShift);
                u8* pixel = &output[pixelIndex * 2];
                lumaIndex += lsl(1, shrinkShift);
                pixelIndex++;
                field<u16>(pixel, 0x0) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
                if (column >= 8) break;
            }
            row += lsl(1, shrinkShift);
            if (row >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565Mcu440Shrunk(s32 x, s32 y)
{
    s32 v13;
    s32 v14;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 i = 0;
        u8* output = &mOutput[asr(y, shrinkShift) * mStride * 2 + asr(x, shrinkShift) * 2];
        do {
            s32 row = 0;
            s32 blockY = y + (i << 3);
            s32 blockTop = blockY;
            while (blockY + row < mHeight) {
                s32 mcuRow = row + (i << 3);
                s32 pixelIndex = asr(mcuRow, shrinkShift) * mStride;
                s32 lumaIndex = mcuRow << 3;
                s32 column = 0;
                s32 chromaRow = row >> 1;
                while (x + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + column + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 cr = field<u8>(chroma, 0x3C0);
                    u8 luma = mLuma[0][lumaIndex];
                    column += lsl(1, shrinkShift);
                    u8* pixel = &output[pixelIndex * 2];
                    lumaIndex += lsl(1, shrinkShift);
                    pixelIndex++;
                    field<u16>(pixel, 0x0) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
                    if (column >= 8) break;
                }
                s32 nextRow = row + lsl(1, shrinkShift);
                row = nextRow;
                if (nextRow >= 8) break;
                blockY = blockTop;
            }
            v13 = lsr(8, shrinkShift);
            v14 = 0;
            if (v13 != v14) {
                i++;
                v13 = i;
                v14 = 2;
            }
        } while (v13 < v14);
    }
}

void nn::jpeg::JpegDecoder::writeRgb565Mcu422Shrunk(s32 x, s32 y)
{
    s32 v9;
    s32 v10;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y) {
        s32 i = 0;
        u8* output = &mOutput[asr(y, shrinkShift) * mStride * 2 + asr(x, shrinkShift) * 2];
        do {
            s32 row = 0;
            s32 blockX = x + (i << 3);
            while (y + row < mHeight) {
                s32 pixelIndex = i * lsr(8, shrinkShift) + asr(row, shrinkShift) * mStride;
                s32 lumaIndex = (row + (i << 3)) * 8;
                s32 column = 0;
                while (blockX + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + (column >> 1) + i * 4 + row * 8);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 cr = field<u8>(chroma, 0x3C0);
                    u8 luma = mLuma[0][lumaIndex];
                    column += lsl(1, shrinkShift);
                    u8* pixel = &output[pixelIndex * 2];
                    lumaIndex += lsl(1, shrinkShift);
                    pixelIndex++;
                    field<u16>(pixel, 0x0) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
                    if (column >= 8) break;
                }
                row += lsl(1, shrinkShift);
                if (row >= 8) break;
            }
            v9 = lsr(8, shrinkShift);
            v10 = 0;
            if (v9 != v10) {
                i++;
                v9 = i;
                v10 = 2;
            }
        } while (v9 < v10);
    }
}

void nn::jpeg::JpegDecoder::writeRgb565Mcu420Shrunk(s32 x, s32 y)
{
    s32 i = 0;
    u8 shrinkShift = mShrinkShift;
    u8* output = &mOutput[asr(y, shrinkShift) * mStride * 2 + asr(x, shrinkShift) * 2];
L15:;
    for (;;) {
        s32 j = 0;
        s32 blockY = y + (i << 3);
        for (;;) {
            s32 row = 0;
            s32 lumaBlock = j + (i << 1);
            s32 blockX = x + (j << 3);
            while (blockY + row < mHeight) {
                s32 pixelIndex = j * lsr(8, shrinkShift) + asr(row + (i << 3), shrinkShift) * mStride;
                s32 lumaIndex = (row + (lumaBlock << 3)) * 8;
                s32 column = 0;
                s32 chromaRow = row >> 1;
                while (blockX + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + (column >> 1) + j * 4 + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 cr = field<u8>(chroma, 0x3C0);
                    u8 luma = mLuma[0][lumaIndex];
                    column += lsl(1, shrinkShift);
                    u8* pixel = &output[pixelIndex * 2];
                    lumaIndex += lsl(1, shrinkShift);
                    pixelIndex++;
                    field<u16>(pixel, 0x0) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
                    if (column >= 8) break;
                }
                s32 nextRow = row + lsl(1, shrinkShift);
                row = nextRow;
                if (nextRow >= 8) break;
            }
            if (lsr(8, shrinkShift) == 0) break;
            j++;
            if (j >= 2) {
                i++;
                if (i < 2) goto L15;
                break;
            }
        }
        break;
    }
}

void nn::jpeg::JpegDecoder::writeBgr888BlockMcu444Clipped(s32 x, s32 y)
{
    s32 row = 0;
    s32 start = mStride * y + (x << 3);
    u8* output = &mOutput[start * 3];
    while (y + row < mHeight) {
        u8 sBlock8ByteOffsets2 = sBlock8ByteOffsets[row * 8];
        s32 lumaIndex = row << 3;
        s32 i = 0;
        while (x + i < mWidth) {
            u8 cb = mCb[lumaIndex];
            u8 luma = mLuma[0][lumaIndex];
            u8 cr = mCr[lumaIndex];
            lumaIndex++;
            output[sBlock8ByteOffsets[i] + sBlock8ByteOffsets2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
            output[sBlock8ByteOffsets[i] + sBlock8ByteOffsets2 + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
            u8 sBlock8ByteOffsets3 = sBlock8ByteOffsets[i];
            i++;
            output[sBlock8ByteOffsets3 + sBlock8ByteOffsets2 + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
            if (i >= 8) break;
        }
        s32 nextRow = row + 1;
        row++;
        if (nextRow >= 8) break;
    }
}

void nn::jpeg::JpegDecoder::writeBgr888BlockMcu440Clipped(s32 x, s32 y)
{
    s32 start = mStride * y + (x << 3);
    u8* output = &mOutput[start * 3];
    for (s32 i = 0; i < 2; i++) {
        s32 row = 0;
        s32 blockY = y + (i << 3);
        s32 v4 = i * 0x18;
        while (blockY + row < mHeight) {
            s32 v5 = mStride * v4 + sBlock8ByteOffsets[row * 8];
            s32 lumaIndex = (row + (i << 3)) * 8;
            s32 j = 0;
            s32 chromaRow = row >> 1;
            while (x + j < mWidth) {
                s32 chroma = (s32)((u8*)this + j + chromaRow * 8 + i * 32);
                u8 cb = field<u8>(chroma, 0x380);
                u8 luma = mLuma[0][lumaIndex];
                u8 cr = field<u8>(chroma, 0x3C0);
                lumaIndex++;
                output[sBlock8ByteOffsets[j] + v5] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                output[sBlock8ByteOffsets[j] + v5 + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                u8 sBlock8ByteOffsets2 = sBlock8ByteOffsets[j];
                j++;
                output[sBlock8ByteOffsets2 + v5 + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                if (j >= 8) break;
            }
            s32 nextRow = row + 1;
            row++;
            if (nextRow >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888BlockMcu422Clipped(s32 x, s32 y)
{
    s32 start = mStride * y + (x << 3);
    u8* output = &mOutput[start * 3];
    for (s32 i = 0; i < 2; i++) {
        s32 v2 = i * 3;
        s32 j = 0;
        s32 blockX = x + (i << 3);
        while (y + j < mHeight) {
            s32 lumaIndex = (j + (i << 3)) * 8;
            s32 rowOffset = sBlock8ByteOffsets[j * 8] + (v2 << 6);
            s32 k = 0;
            while (blockX + k < mWidth) {
                s32 chroma = (s32)((u8*)this + (k >> 1) + i * 4 + j * 8);
                u8 cb = field<u8>(chroma, 0x380);
                u8 luma = mLuma[0][lumaIndex];
                u8 cr = field<u8>(chroma, 0x3C0);
                lumaIndex++;
                output[sBlock8ByteOffsets[k] + rowOffset] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                output[sBlock8ByteOffsets[k] + rowOffset + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                u8 sBlock8ByteOffsets2 = sBlock8ByteOffsets[k];
                k++;
                output[sBlock8ByteOffsets2 + rowOffset + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888BlockMcu420Clipped(s32 x, s32 y)
{
    s32 v16;
    s32 blockRow = 0;
    s32 start = mStride * y + (x << 3);
    u8* output = &mOutput[start * 3];
    do {
        s32 blockY = y + (blockRow << 3);
        s32 v4 = blockRow << 3;
        for (s32 i = 0; i < 2; i++) {
            s32 row = 0;
            s32 lumaBlock = i + (blockRow << 1);
            s32 blockX = x + (i << 3);
            while (blockY + row < mHeight) {
                s32 tileStart = v4 * mStride + (i << 6);
                s32 rowOffset = sBlock8ByteOffsets[row * 8] + tileStart * 3;
                s32 lumaIndex = (row + (lumaBlock << 3)) * 8;
                s32 j = 0;
                s32 chromaRow = row >> 1;
                while (blockX + j < mWidth) {
                    s32 chroma = (s32)((u8*)this + (j >> 1) + i * 4 + chromaRow * 8 + blockRow * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 luma = mLuma[0][lumaIndex];
                    u8 cr = field<u8>(chroma, 0x3C0);
                    lumaIndex++;
                    output[sBlock8ByteOffsets[j] + rowOffset] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    output[sBlock8ByteOffsets[j] + rowOffset + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    u8 sBlock8ByteOffsets2 = sBlock8ByteOffsets[j];
                    j++;
                    output[sBlock8ByteOffsets2 + rowOffset + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    if (j >= 8) break;
                }
                s32 nextRow = row + 1;
                row++;
                if (nextRow >= 8) break;
            }
        }
        v16 = blockRow + 1;
        blockRow++;
    } while (v16 < 2);
}

void nn::jpeg::JpegDecoder::writeBgr888BlockMcu444Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y && lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 start = (asr(y, shrinkShift) & ~7) * mStride + ((asr(x, shrinkShift) & ~7) << 3);
        u8* output = &mOutput[start * 3];
        s32 row = 0;
        while (y + row < mHeight) {
            s32 pixelInTile = (asr(x, shrinkShift) & 7) + (asr(row, shrinkShift) + (asr(y, shrinkShift) & 7)) * 8;
            s32 lumaIndex = row << 3;
            s32 column = 0;
            while (x + column < mWidth) {
                u8 cb = mCb[lumaIndex];
                u8 luma = mLuma[0][lumaIndex];
                u8 cr = mCr[lumaIndex];
                column += lsl(1, shrinkShift);
                lumaIndex += lsl(1, shrinkShift);
                output[sBlock8ByteOffsets[pixelInTile]] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                output[sBlock8ByteOffsets[pixelInTile] + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                u8 sBlock8ByteOffsets2 = sBlock8ByteOffsets[pixelInTile];
                pixelInTile++;
                output[sBlock8ByteOffsets2 + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                if (column >= 8) break;
            }
            s32 nextRow = row + lsl(1, shrinkShift);
            row = nextRow;
            if (nextRow >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888BlockMcu440Shrunk(s32 x, s32 y)
{
    s32 v14;
    s32 v15;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 start = (asr(y, shrinkShift) & ~7) * mStride + ((asr(x, shrinkShift) & ~7) << 3);
        s32 i = 0;
        u8* output = &mOutput[start * 3];
        do {
            s32 row = 0;
            s32 blockY = y + (i << 3);
            s32 blockTop = blockY;
            while (blockY + row < mHeight) {
                s32 mcuRow = row + (i << 3);
                s32 lumaIndex = mcuRow << 3;
                s32 column = 0;
                s32 pixelInTile = (asr(x, shrinkShift) & 7) + ((asr(y, shrinkShift) & 7) + asr(mcuRow, shrinkShift)) * 8;
                s32 chromaRow = row >> 1;
                while (x + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + column + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 luma = mLuma[0][lumaIndex];
                    u8 cr = field<u8>(chroma, 0x3C0);
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    output[sBlock8ByteOffsets[pixelInTile]] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    output[sBlock8ByteOffsets[pixelInTile] + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    u8 sBlock8ByteOffsets2 = sBlock8ByteOffsets[pixelInTile];
                    pixelInTile++;
                    output[sBlock8ByteOffsets2 + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    if (column >= 8) break;
                }
                s32 nextRow = row + lsl(1, shrinkShift);
                row = nextRow;
                if (nextRow >= 8) break;
                blockY = blockTop;
            }
            v14 = lsr(8, shrinkShift);
            v15 = 0;
            if (v14 != v15) {
                i++;
                v14 = i;
                v15 = 2;
            }
        } while (v14 < v15);
    }
}
