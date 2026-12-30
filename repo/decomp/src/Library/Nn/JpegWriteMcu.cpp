#include "Library/Nn/JpegWriteMcu.hpp"

#include "Raw.hpp"
#include "Types.hpp"

void nn::jpeg::JpegDecoder::writeBgr888Mcu440Shrunk(s32 x, s32 y)
{
    s32 v14;
    s32 v15;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 i = 0;
        s32 start = asr(y, shrinkShift) * mStride + asr(x, shrinkShift);
        u8* output = &mOutput[start * 3];
        do {
            s32 row = 0;
            s32 blockY = y + (i << 3);
            s32 blockTop = blockY;
            while (blockY + row < mHeight) {
                s32 mcuRow = row + (i << 3);
                s32 chromaRow = row >> 1;
                s32 pixelIndex = asr(mcuRow, shrinkShift) * mStride;
                s32 lumaIndex = mcuRow << 3;
                s32 column = 0;
                while (x + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + column + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 cr = field<u8>(chroma, 0x3C0);
                    u8 luma = mLuma[0][lumaIndex];
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    s32 offset = pixelIndex * 3;
                    pixelIndex++;
                    output[offset] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    output[offset + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    output[offset + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    if (column >= 8) break;
                }
                row += lsl(1, shrinkShift);
                if (row >= 8) break;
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

void nn::jpeg::JpegDecoder::writeRgb888Mcu440Shrunk(s32 x, s32 y)
{
    s32 v15;
    s32 v16;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 i = 0;
        s32 start = asr(y, shrinkShift) * mStride + asr(x, shrinkShift);
        u8* output = &mOutput[start * 3];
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
                    lumaIndex += lsl(1, shrinkShift);
                    s32 offset = pixelIndex * 3;
                    pixelIndex++;
                    output[offset] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    output[offset + 1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                    output[offset + 2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    if (column >= 8) break;
                }
                s32 nextRow = row + lsl(1, shrinkShift);
                row = nextRow;
                if (nextRow >= 8) break;
                blockY = blockTop;
            }
            v15 = lsr(8, shrinkShift);
            v16 = 0;
            if (v15 != v16) {
                i++;
                v15 = i;
                v16 = 2;
            }
        } while (v15 < v16);
    }
}

void nn::jpeg::JpegDecoder::writeBgr888Mcu422Shrunk(s32 x, s32 y)
{
    s32 v11;
    s32 v12;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y) {
        s32 i = 0;
        s32 start = asr(y, shrinkShift) * mStride + asr(x, shrinkShift);
        u8* output = &mOutput[start * 3];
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
                    lumaIndex += lsl(1, shrinkShift);
                    s32 offset = pixelIndex * 3;
                    pixelIndex++;
                    output[offset] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    output[offset + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    output[offset + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    if (column >= 8) break;
                }
                row += lsl(1, shrinkShift);
                if (row >= 8) break;
            }
            v11 = lsr(8, shrinkShift);
            v12 = 0;
            if (v11 != v12) {
                i++;
                v11 = i;
                v12 = 2;
            }
        } while (v11 < v12);
    }
}

void nn::jpeg::JpegDecoder::writeRgb888Mcu422Shrunk(s32 x, s32 y)
{
    s32 v11;
    s32 v12;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y) {
        s32 i = 0;
        s32 start = asr(y, shrinkShift) * mStride + asr(x, shrinkShift);
        u8* output = &mOutput[start * 3];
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
                    lumaIndex += lsl(1, shrinkShift);
                    s32 offset = pixelIndex * 3;
                    pixelIndex++;
                    output[offset] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    output[offset + 1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                    output[offset + 2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    if (column >= 8) break;
                }
                row += lsl(1, shrinkShift);
                if (row >= 8) break;
            }
            v11 = lsr(8, shrinkShift);
            v12 = 0;
            if (v11 != v12) {
                i++;
                v11 = i;
                v12 = 2;
            }
        } while (v11 < v12);
    }
}

void nn::jpeg::JpegDecoder::writeBgr888Mcu420Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    s32 start = asr(y, shrinkShift) * mStride + asr(x, shrinkShift);
    u8* output = &mOutput[start * 3];
    for (s32 i = 0; i < 2; i++) {
        s32 blockY = y + (i << 3);
        for (s32 j = 0; j < 2; j++) {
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
                    lumaIndex += lsl(1, shrinkShift);
                    s32 offset = pixelIndex * 3;
                    pixelIndex++;
                    output[offset] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    output[offset + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    output[offset + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    if (column >= 8) break;
                }
                s32 nextRow = row + lsl(1, shrinkShift);
                row = nextRow;
                if (nextRow >= 8) break;
            }
            if (lsr(8, shrinkShift) == 0) return;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb888Mcu420Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    s32 start = asr(y, shrinkShift) * mStride + asr(x, shrinkShift);
    u8* output = &mOutput[start * 3];
    for (s32 i = 0; i < 2; i++) {
        s32 blockY = y + (i << 3);
        for (s32 j = 0; j < 2; j++) {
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
                    lumaIndex += lsl(1, shrinkShift);
                    s32 offset = pixelIndex * 3;
                    pixelIndex++;
                    output[offset] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    output[offset + 1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                    output[offset + 2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    if (column >= 8) break;
                }
                s32 nextRow = row + lsl(1, shrinkShift);
                row = nextRow;
                if (nextRow >= 8) break;
            }
            if (lsr(8, shrinkShift) == 0) return;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888Mcu444Clipped(s32 x, s32 y)
{
    s32 i = 0;
    u8* output = &mOutput[y * mStride * 4 + x * 4];
    while (y + i < mHeight) {
        s32 lumaIndex = i << 3;
        s32 j = 0;
        s32 pixelIndex = mStride * i;
        while (x + j < mWidth) {
            u8 cb = mCb[lumaIndex];
            u8 luma = mLuma[0][lumaIndex];
            u8 cr = mCr[lumaIndex];
            output[pixelIndex * 4] = 0xFF;
            j++;
            lumaIndex++;
            u8* pixel = &output[pixelIndex * 4];
            pixelIndex++;
            pixel[1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
            pixel[2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
            pixel[3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
            if (j >= 8) break;
        }
        i++;
        if (i >= 8) break;
    }
}

void nn::jpeg::JpegDecoder::writeRgba8888Mcu444Clipped(s32 x, s32 y)
{
    s32 i = 0;
    u8* output = &mOutput[y * mStride * 4 + x * 4];
    while (y + i < mHeight) {
        s32 lumaIndex = i << 3;
        s32 j = 0;
        s32 pixelIndex = mStride * i;
        while (x + j < mWidth) {
            u8 luma = mLuma[0][lumaIndex];
            u8 cb = mCb[lumaIndex];
            u8 cr = mCr[lumaIndex];
            j++;
            lumaIndex++;
            output[pixelIndex * 4] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
            u8* pixel = &output[pixelIndex * 4];
            pixelIndex++;
            pixel[1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
            pixel[2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
            pixel[3] = 0xFF;
            if (j >= 8) break;
        }
        i++;
        if (i >= 8) break;
    }
}

void nn::jpeg::JpegDecoder::writeYuyvMcu444Clipped(s32 x, s32 y)
{
    s32 i = 0;
    u8* output = &mOutput[mStride * y * 2 + x * 2];
    while (y + i < mHeight) {
        s32 sampleIndex = i << 3;
        s32 j = 0;
        s32 pixelIndex = mStride * i;
        while (x + j < mWidth) {
            s32 sample = (s32)((u8*)this + sampleIndex);
            u8 luma = field<u8>(sample, 0x400);
            if ((pixelIndex & 1) != 0) {
                u8* pixel = &output[pixelIndex * 2];
                field<u16>(pixel, 0x0) = luma | field<u16>(pixel, 0x0);
            } else {
                u8 cr = field<u8>(sample, 0x3C0);
                u8* pixelPair = &output[pixelIndex * 2];
                field<u16>(pixelPair, 0x0) = luma | field<u8>(sample, 0x380) << 8;
                field<u16>(pixelPair, 0x2) = 0xFFFF & cr << 8;
            }
            j++;
            sampleIndex++;
            pixelIndex++;
            if (j >= 8) break;
        }
        i++;
        if (i >= 8) break;
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888Mcu440Clipped(s32 x, s32 y)
{
    u8* output = &mOutput[y * mStride * 4 + x * 4];
    for (s32 i = 0; i < 2; i++) {
        s32 j = 0;
        s32 blockY = y + (i << 3);
        s32 blockTop = blockY;
        while (blockY + j < mHeight) {
            s32 mcuRow = j + (i << 3);
            s32 k = 0;
            s32 lumaIndex = mcuRow << 3;
            s32 pixelIndex = mcuRow * mStride;
            s32 chromaRow = j >> 1;
            while (x + k < mWidth) {
                s32 chroma = (s32)((u8*)this + k + chromaRow * 8 + i * 32);
                u8 cb = field<u8>(chroma, 0x380);
                u8 luma = mLuma[0][lumaIndex];
                u8 cr = field<u8>(chroma, 0x3C0);
                output[pixelIndex * 4] = 0xFF;
                k++;
                lumaIndex++;
                u8* pixel = &output[pixelIndex * 4];
                pixelIndex++;
                pixel[1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                pixel[2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                pixel[3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
            blockY = blockTop;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgba8888Mcu440Clipped(s32 x, s32 y)
{
    u8* output = &mOutput[y * mStride * 4 + x * 4];
    for (s32 i = 0; i < 2; i++) {
        s32 j = 0;
        s32 blockY = y + (i << 3);
        s32 blockTop = blockY;
        while (blockY + j < mHeight) {
            s32 mcuRow = j + (i << 3);
            s32 k = 0;
            s32 lumaIndex = mcuRow << 3;
            s32 pixelIndex = mcuRow * mStride;
            s32 chromaRow = j >> 1;
            while (x + k < mWidth) {
                s32 chroma = (s32)((u8*)this + k + chromaRow * 8 + i * 32);
                u8 cb = field<u8>(chroma, 0x380);
                u8 cr = field<u8>(chroma, 0x3C0);
                u8 luma = mLuma[0][lumaIndex];
                k++;
                lumaIndex++;
                output[pixelIndex * 4] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                u8* pixel = &output[pixelIndex * 4];
                pixelIndex++;
                pixel[1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                pixel[2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                pixel[3] = 0xFF;
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
            blockY = blockTop;
        }
    }
}

void nn::jpeg::JpegDecoder::writeYuyvMcu440Clipped(s32 x, s32 y)
{
    u8* output = &mOutput[mStride * y * 2 + x * 2];
    for (s32 i = 0; i < 2; i++) {
        s32 j = 0;
        s32 blockY = y + (i << 3);
        while (blockY + j < mHeight) {
            s32 mcuRow = j + (i << 3);
            s32 k = 0;
            s32 lumaIndex = mcuRow << 3;
            s32 pixelIndex = mcuRow * mStride;
            s32 chromaRow = j >> 1;
            while (x + k < mWidth) {
                u8 luma = mLuma[0][lumaIndex];
                if ((pixelIndex & 1) != 0) {
                    u8* pixel = &output[pixelIndex * 2];
                    field<u16>(pixel, 0x0) = luma | field<u16>(pixel, 0x0);
                } else {
                    s32 chroma = (s32)((u8*)this + k + chromaRow * 8 + i * 32);
                    u8* pixelPair = &output[pixelIndex * 2];
                    s32 crByte = 0xFFFF & field<u8>(chroma, 0x3C0) << 8;
                    field<u16>(pixelPair, 0x0) = luma | field<u8>(chroma, 0x380) << 8;
                    field<u16>(pixelPair, 0x2) = crByte;
                }
                k++;
                lumaIndex++;
                pixelIndex++;
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888Mcu422Clipped(s32 x, s32 y)
{
    u8* output = &mOutput[y * mStride * 4 + x * 4];
    for (s32 i = 0; i < 2; i++) {
        s32 j = 0;
        s32 blockX = x + (i << 3);
        while (y + j < mHeight) {
            s32 lumaIndex = (j + (i << 3)) * 8;
            s32 k = 0;
            s32 pixelIndex = mStride * j + (i << 3);
            while (blockX + k < mWidth) {
                s32 chroma = (s32)((u8*)this + (k >> 1) + i * 4 + j * 8);
                u8 cb = field<u8>(chroma, 0x380);
                u8 cr = field<u8>(chroma, 0x3C0);
                u8 luma = mLuma[0][lumaIndex];
                output[pixelIndex * 4] = 0xFF;
                k++;
                lumaIndex++;
                u8* pixel = &output[pixelIndex * 4];
                pixelIndex++;
                pixel[1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                pixel[2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                pixel[3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgba8888Mcu422Clipped(s32 x, s32 y)
{
    u8* output = &mOutput[y * mStride * 4 + x * 4];
    for (s32 i = 0; i < 2; i++) {
        s32 j = 0;
        s32 blockX = x + (i << 3);
        while (y + j < mHeight) {
            s32 lumaIndex = (j + (i << 3)) * 8;
            s32 k = 0;
            s32 pixelIndex = mStride * j + (i << 3);
            while (blockX + k < mWidth) {
                s32 chroma = (s32)((u8*)this + (k >> 1) + i * 4 + j * 8);
                u8 cb = field<u8>(chroma, 0x380);
                u8 cr = field<u8>(chroma, 0x3C0);
                u8 luma = mLuma[0][lumaIndex];
                k++;
                lumaIndex++;
                output[pixelIndex * 4] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                u8* pixel = &output[pixelIndex * 4];
                pixelIndex++;
                pixel[1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                pixel[2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                pixel[3] = 0xFF;
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeYuyvMcu422Clipped(s32 x, s32 y)
{
    u8* output = &mOutput[mStride * y * 2 + x * 2];
    for (s32 i = 0; i < 2; i++) {
        s32 j = 0;
        s32 blockX = x + (i << 3);
        while (y + j < mHeight) {
            s32 lumaIndex = (j + (i << 3)) * 8;
            s32 k = 0;
            s32 pixelIndex = mStride * j + (i << 3);
            while (blockX + k < mWidth) {
                u8 luma = mLuma[0][lumaIndex];
                if ((pixelIndex & 1) != 0) {
                    u8* pixel = &output[pixelIndex * 2];
                    field<u16>(pixel, 0x0) = luma | field<u16>(pixel, 0x0);
                } else {
                    s32 chroma = (s32)((u8*)this + (k >> 1) + i * 4 + j * 8);
                    u8* pixelPair = &output[pixelIndex * 2];
                    s32 crByte = 0xFFFF & field<u8>(chroma, 0x3C0) << 8;
                    field<u16>(pixelPair, 0x0) = luma | field<u8>(chroma, 0x380) << 8;
                    field<u16>(pixelPair, 0x2) = crByte;
                }
                k++;
                lumaIndex++;
                pixelIndex++;
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888Mcu420Clipped(s32 x, s32 y)
{
    u8* output = &mOutput[y * mStride * 4 + x * 4];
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
                    u8 luma = mLuma[0][lumaIndex];
                    u8 cr = field<u8>(chroma, 0x3C0);
                    output[pixelIndex * 4] = 0xFF;
                    k++;
                    lumaIndex++;
                    u8* pixel = &output[pixelIndex * 4];
                    pixelIndex++;
                    pixel[1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    pixel[2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    pixel[3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    if (k >= 8) break;
                }
                s32 nextRow = row + 1;
                row++;
                if (nextRow >= 8) break;
            }
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgba8888Mcu420Clipped(s32 x, s32 y)
{
    u8* output = &mOutput[y * mStride * 4 + x * 4];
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
                    lumaIndex++;
                    output[pixelIndex * 4] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    u8* pixel = &output[pixelIndex * 4];
                    pixelIndex++;
                    pixel[1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                    pixel[2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    pixel[3] = 0xFF;
                    if (k >= 8) break;
                }
                s32 nextRow = row + 1;
                row++;
                if (nextRow >= 8) break;
            }
        }
    }
}

void nn::jpeg::JpegDecoder::writeYuyvMcu420Clipped(s32 x, s32 y)
{
    u8* output = &mOutput[mStride * y * 2 + x * 2];
    for (s32 i = 0; i < 2; i++) {
        s32 blockY = y + (i << 3);
        for (s32 j = 0; j < 2; j++) {
            s32 lumaBlock = j + (i << 1);
            s32 k = 0;
            s32 blockX = x + (j << 3);
            while (blockY + k < mHeight) {
                s32 chromaRow = k >> 1;
                s32 lumaIndex = (k + (lumaBlock << 3)) * 8;
                s32 m = 0;
                s32 pixelIndex = (k + (i << 3)) * mStride + (j << 3);
                while (blockX + m < mWidth) {
                    u8 luma = mLuma[0][lumaIndex];
                    if ((pixelIndex & 1) != 0) {
                        u8* pixel = &output[pixelIndex * 2];
                        field<u16>(pixel, 0x0) = luma | field<u16>(pixel, 0x0);
                    } else {
                        s32 chroma = (s32)((u8*)this + (m >> 1) + j * 4 + chromaRow * 8 + i * 32);
                        u8* pixelPair = &output[pixelIndex * 2];
                        s32 crByte = 0xFFFF & field<u8>(chroma, 0x3C0) << 8;
                        field<u16>(pixelPair, 0x0) = luma | field<u8>(chroma, 0x380) << 8;
                        field<u16>(pixelPair, 0x2) = crByte;
                    }
                    m++;
                    lumaIndex++;
                    pixelIndex++;
                    if (m >= 8) break;
                }
                k++;
                if (k >= 8) break;
            }
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888Mcu444Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y && lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 row = 0;
        u8* output = &mOutput[asr(y, shrinkShift) * mStride * 4 + asr(x, shrinkShift) * 4];
        while (y + row < mHeight) {
            s32 lumaIndex = row << 3;
            s32 column = 0;
            s32 pixelIndex = asr(row, shrinkShift) * mStride;
            while (x + column < mWidth) {
                u8 cb = mCb[lumaIndex];
                u8 luma = mLuma[0][lumaIndex];
                u8 cr = mCr[lumaIndex];
                output[pixelIndex * 4] = 0xFF;
                column += lsl(1, shrinkShift);
                lumaIndex += lsl(1, shrinkShift);
                u8* pixel = &output[pixelIndex * 4];
                pixelIndex++;
                pixel[1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                pixel[2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                pixel[3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                if (column >= 8) break;
            }
            row += lsl(1, shrinkShift);
            if (row >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgba8888Mcu444Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y && lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 row = 0;
        u8* output = &mOutput[asr(y, shrinkShift) * mStride * 4 + asr(x, shrinkShift) * 4];
        while (y + row < mHeight) {
            s32 lumaIndex = row << 3;
            s32 column = 0;
            s32 pixelIndex = asr(row, shrinkShift) * mStride;
            while (x + column < mWidth) {
                u8 luma = mLuma[0][lumaIndex];
                u8 cb = mCb[lumaIndex];
                u8 cr = mCr[lumaIndex];
                column += lsl(1, shrinkShift);
                lumaIndex += lsl(1, shrinkShift);
                output[pixelIndex * 4] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                u8* pixel = &output[pixelIndex * 4];
                pixelIndex++;
                pixel[1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                pixel[2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                pixel[3] = 0xFF;
                if (column >= 8) break;
            }
            row += lsl(1, shrinkShift);
            if (row >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeYuyvMcu444Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y && lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 row = 0;
        u8* output = &mOutput[asr(y, shrinkShift) * mStride * 2];
        while (y + row < mHeight) {
            s32 pixelIndex = asr(row, shrinkShift) * mStride + asr(x, mShrinkShift);
            s32 sampleIndex = row << 3;
            s32 column = 0;
            while (x + column < mWidth) {
                s32 sample = (s32)((u8*)this + sampleIndex);
                u8 luma = field<u8>(sample, 0x400);
                if ((pixelIndex & 1) != 0) {
                    u8* pixel = &output[pixelIndex * 2];
                    field<u16>(pixel, 0x0) = luma | field<u16>(pixel, 0x0);
                } else {
                    u8* pixelPair = &output[pixelIndex * 2];
                    s32 crByte = 0xFFFF & field<u8>(sample, 0x3C0) << 8;
                    field<u16>(pixelPair, 0x0) = luma | field<u8>(sample, 0x380) << 8;
                    field<u16>(pixelPair, 0x2) = crByte;
                }
                column += lsl(1, shrinkShift);
                sampleIndex += lsl(1, shrinkShift);
                pixelIndex++;
                if (column >= 8) break;
            }
            row += lsl(1, shrinkShift);
            if (row >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888Mcu440Shrunk(s32 x, s32 y)
{
    s32 v13;
    s32 v14;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 i = 0;
        u8* output = &mOutput[asr(y, shrinkShift) * mStride * 4 + asr(x, shrinkShift) * 4];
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
                    u8 luma = mLuma[0][lumaIndex];
                    u8 cr = field<u8>(chroma, 0x3C0);
                    output[pixelIndex * 4] = 0xFF;
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    u8* pixel = &output[pixelIndex * 4];
                    pixelIndex++;
                    pixel[1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    pixel[2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    pixel[3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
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

void nn::jpeg::JpegDecoder::writeRgba8888Mcu440Shrunk(s32 x, s32 y)
{
    s32 v13;
    s32 v14;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 i = 0;
        u8* output = &mOutput[asr(y, shrinkShift) * mStride * 4 + asr(x, shrinkShift) * 4];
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
                    lumaIndex += lsl(1, shrinkShift);
                    output[pixelIndex * 4] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    u8* pixel = &output[pixelIndex * 4];
                    pixelIndex++;
                    pixel[1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                    pixel[2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    pixel[3] = 0xFF;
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

void nn::jpeg::JpegDecoder::writeYuyvMcu440Shrunk(s32 x, s32 y)
{
    s32 v11;
    s32 v12;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 i = 0;
        u8* output = &mOutput[asr(y, shrinkShift) * mStride * 2];
        do {
            s32 row = 0;
            s32 blockY = y + (i << 3);
            s32 blockTop = blockY;
            while (blockY + row < mHeight) {
                s32 mcuRow = row + (i << 3);
                s32 lumaIndex = mcuRow << 3;
                s32 pixelIndex = asr(mcuRow, shrinkShift) * mStride + asr(x, mShrinkShift);
                s32 column = 0;
                s32 chromaRow = row >> 1;
                while (x + column < mWidth) {
                    u8 luma = mLuma[0][lumaIndex];
                    if ((pixelIndex & 1) != 0) {
                        u8* pixel = &output[pixelIndex * 2];
                        field<u16>(pixel, 0x0) = luma | field<u16>(pixel, 0x0);
                    } else {
                        s32 chroma = (s32)((u8*)this + column + chromaRow * 8 + i * 32);
                        u8* pixelPair = &output[pixelIndex * 2];
                        s32 crByte = 0xFFFF & field<u8>(chroma, 0x3C0) << 8;
                        field<u16>(pixelPair, 0x0) = luma | field<u8>(chroma, 0x380) << 8;
                        field<u16>(pixelPair, 0x2) = crByte;
                    }
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    pixelIndex++;
                    if (column >= 8) break;
                }
                row += lsl(1, shrinkShift);
                if (row >= 8) break;
                blockY = blockTop;
            }
            v11 = lsr(8, shrinkShift);
            v12 = 0;
            if (v11 != v12) {
                i++;
                v11 = i;
                v12 = 2;
            }
        } while (v11 < v12);
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888Mcu422Shrunk(s32 x, s32 y)
{
    s32 v9;
    s32 v10;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y) {
        s32 i = 0;
        u8* output = &mOutput[asr(y, shrinkShift) * mStride * 4 + asr(x, shrinkShift) * 4];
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
                    u8 luma = mLuma[0][lumaIndex];
                    u8 cr = field<u8>(chroma, 0x3C0);
                    output[pixelIndex * 4] = 0xFF;
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    u8* pixel = &output[pixelIndex * 4];
                    pixelIndex++;
                    pixel[1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    pixel[2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    pixel[3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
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

void nn::jpeg::JpegDecoder::writeRgba8888Mcu422Shrunk(s32 x, s32 y)
{
    s32 v9;
    s32 v10;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y) {
        s32 i = 0;
        u8* output = &mOutput[asr(y, shrinkShift) * mStride * 4 + asr(x, shrinkShift) * 4];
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
                    lumaIndex += lsl(1, shrinkShift);
                    output[pixelIndex * 4] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    u8* pixel = &output[pixelIndex * 4];
                    pixelIndex++;
                    pixel[1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                    pixel[2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    pixel[3] = 0xFF;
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

void nn::jpeg::JpegDecoder::writeYuyvMcu422Shrunk(s32 x, s32 y)
{
    s32 v8;
    s32 v9;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y) {
        s32 i = 0;
        u8* output = &mOutput[asr(y, shrinkShift) * mStride * 2];
        do {
            s32 row = 0;
            s32 blockX = x + (i << 3);
            while (y + row < mHeight) {
                s32 lumaIndex = (row + (i << 3)) * 8;
                s32 column = 0;
                s32 pixelIndex = asr(x, mShrinkShift) + (i * lsr(8, shrinkShift) + asr(row, shrinkShift) * mStride);
                while (blockX + column < mWidth) {
                    u8 luma = mLuma[0][lumaIndex];
                    if ((pixelIndex & 1) != 0) {
                        u8* pixel = &output[pixelIndex * 2];
                        field<u16>(pixel, 0x0) = luma | field<u16>(pixel, 0x0);
                    } else {
                        s32 chroma = (s32)((u8*)this + (column >> 1) + i * 4 + row * 8);
                        u8* pixelPair = &output[pixelIndex * 2];
                        s32 crByte = 0xFFFF & field<u8>(chroma, 0x3C0) << 8;
                        field<u16>(pixelPair, 0x0) = luma | field<u8>(chroma, 0x380) << 8;
                        field<u16>(pixelPair, 0x2) = crByte;
                    }
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    pixelIndex++;
                    if (column >= 8) break;
                }
                row += lsl(1, shrinkShift);
                if (row >= 8) break;
            }
            v8 = lsr(8, shrinkShift);
            v9 = 0;
            if (v8 != v9) {
                i++;
                v8 = i;
                v9 = 2;
            }
        } while (v8 < v9);
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888Mcu420Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    u8* output = &mOutput[asr(y, shrinkShift) * mStride * 4 + asr(x, shrinkShift) * 4];
    for (s32 i = 0; i < 2; i++) {
        s32 blockY = y + (i << 3);
        for (s32 j = 0; j < 2; j++) {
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
                    u8 luma = mLuma[0][lumaIndex];
                    u8 cr = field<u8>(chroma, 0x3C0);
                    output[pixelIndex * 4] = 0xFF;
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    u8* pixel = &output[pixelIndex * 4];
                    pixelIndex++;
                    pixel[1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    pixel[2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    pixel[3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    if (column >= 8) break;
                }
                s32 nextRow = row + lsl(1, shrinkShift);
                row = nextRow;
                if (nextRow >= 8) break;
            }
            if (lsr(8, shrinkShift) == 0) return;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgba8888Mcu420Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    u8* output = &mOutput[asr(y, shrinkShift) * mStride * 4 + asr(x, shrinkShift) * 4];
    for (s32 i = 0; i < 2; i++) {
        s32 blockY = y + (i << 3);
        for (s32 j = 0; j < 2; j++) {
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
                    lumaIndex += lsl(1, shrinkShift);
                    output[pixelIndex * 4] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    u8* pixel = &output[pixelIndex * 4];
                    pixelIndex++;
                    pixel[1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                    pixel[2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    pixel[3] = 0xFF;
                    if (column >= 8) break;
                }
                s32 nextRow = row + lsl(1, shrinkShift);
                row = nextRow;
                if (nextRow >= 8) break;
            }
            if (lsr(8, shrinkShift) == 0) return;
        }
    }
}

void nn::jpeg::JpegDecoder::writeYuyvMcu420Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    u8* output = &mOutput[asr(y, shrinkShift) * mStride * 2];
    for (s32 i = 0; i < 2; i++) {
        s32 blockY = y + (i << 3);
        for (s32 j = 0; j < 2; j++) {
            s32 lumaBlock = j + (i << 1);
            s32 row = 0;
            s32 blockX = x + (j << 3);
            while (blockY + row < mHeight) {
                s32 chromaRow = row >> 1;
                s32 lumaIndex = (row + (lumaBlock << 3)) * 8;
                s32 column = 0;
                s32 pixelIndex = j * lsr(8, shrinkShift) + asr(row + (i << 3), shrinkShift) * mStride + asr(x, mShrinkShift);
                while (blockX + column < mWidth) {
                    u8 luma = mLuma[0][lumaIndex];
                    if ((pixelIndex & 1) != 0) {
                        u8* pixel = &output[pixelIndex * 2];
                        field<u16>(pixel, 0x0) = luma | field<u16>(pixel, 0x0);
                    } else {
                        s32 chroma = (s32)((u8*)this + (column >> 1) + j * 4 + chromaRow * 8 + i * 32);
                        u8 cr = field<u8>(chroma, 0x3C0);
                        u8* pixelPair = &output[pixelIndex * 2];
                        field<u16>(pixelPair, 0x0) = luma | field<u8>(chroma, 0x380) << 8;
                        field<u16>(pixelPair, 0x2) = (-1) & cr << 8;
                    }
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    pixelIndex++;
                    if (column >= 8) break;
                }
                row += lsl(1, shrinkShift);
                if (row >= 8) break;
            }
            if (lsr(8, shrinkShift) == 0) return;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565Mcu444Clipped(s32 x, s32 y)
{
    s32 i = 0;
    u8* output = &mOutput[mStride * y * 2 + x * 2];
    while (y + i < mHeight) {
        s32 lumaIndex = i << 3;
        s32 j = 0;
        s32 pixelIndex = mStride * i;
        while (x + j < mWidth) {
            u8 luma = mLuma[0][lumaIndex];
            u8 cb = mCb[lumaIndex];
            u8 cr = mCr[lumaIndex];
            j++;
            u8* pixel = &output[pixelIndex * 2];
            lumaIndex++;
            pixelIndex++;
            field<u16>(pixel, 0x0) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
            if (j >= 8) break;
        }
        i++;
        if (i >= 8) break;
    }
}

void nn::jpeg::JpegDecoder::writeRgb565Mcu440Clipped(s32 x, s32 y)
{
    u8* output = &mOutput[mStride * y * 2 + x * 2];
    for (s32 i = 0; i < 2; i++) {
        s32 row = 0;
        s32 blockY = y + (i << 3);
        s32 blockTop = blockY;
        while (blockY + row < mHeight) {
            s32 mcuRow = row + (i << 3);
            s32 j = 0;
            s32 pixelIndex = mcuRow * mStride;
            s32 lumaIndex = mcuRow << 3;
            s32 chromaRow = row >> 1;
            while (x + j < mWidth) {
                s32 chroma = (s32)((u8*)this + j + chromaRow * 8 + i * 32);
                u8 cb = field<u8>(chroma, 0x380);
                u8 cr = field<u8>(chroma, 0x3C0);
                u8 luma = mLuma[0][lumaIndex];
                u8* pixel = &output[pixelIndex * 2];
                j++;
                lumaIndex++;
                pixelIndex++;
                field<u16>(pixel, 0x0) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
                if (j >= 8) break;
            }
            s32 nextRow = row + 1;
            row++;
            if (nextRow >= 8) break;
            blockY = blockTop;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565Mcu422Clipped(s32 x, s32 y)
{
    u8* output = &mOutput[mStride * y * 2 + x * 2];
    for (s32 i = 0; i < 2; i++) {
        s32 j = 0;
        s32 blockX = x + (i << 3);
        while (y + j < mHeight) {
            s32 lumaIndex = (j + (i << 3)) * 8;
            s32 k = 0;
            s32 pixelIndex = mStride * j + (i << 3);
            while (blockX + k < mWidth) {
                s32 chroma = (s32)((u8*)this + (k >> 1) + i * 4 + j * 8);
                u8 cb = field<u8>(chroma, 0x380);
                u8 cr = field<u8>(chroma, 0x3C0);
                u8 luma = mLuma[0][lumaIndex];
                u8* pixel = &output[pixelIndex * 2];
                k++;
                lumaIndex++;
                pixelIndex++;
                field<u16>(pixel, 0x0) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
        }
    }
}
