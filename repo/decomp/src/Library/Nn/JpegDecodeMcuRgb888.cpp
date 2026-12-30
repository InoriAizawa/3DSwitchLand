#include "Library/Nn/JpegDecodeMcuRgb888.hpp"

#include "Library/Nn/EncodedTag.hpp"
#include "Library/Nn/ExifTagId.hpp"
#include "Library/Nn/ExifType.hpp"
#include "Library/Nn/IfdInfo.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/JpegWriteMcu.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 sEncodedTypeSizeShifts[11];

void nn::jpeg::JpegDecoder::writeRgb888Mcu420(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[1];
    u8* output = &mOutput[rowSize * y + x * 3];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 0x210088;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v8 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v8 < 0) luma = &luma[56];
        s32 v10 = luma[9] | luma[8] << 16 & (-0x10000);
        u8 p32 = *luma;
        luma = &luma[2];
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset >> 0xF;
        s32 red = (cbCr >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE;
        s32 blue = (s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE;
        s32 v14 = luma[-1] | p32 << 16 & (-0x10000);
        s32 v15 = (u16)blue | green << 16 & (-0x10000);
        s32 v16 = (u16)green | red << 16 & (-0x10000);
        s32 v17 = (u16)red | blue << 16 & (-0x10000);
        s32 v18 = qadd16(v15, v10);
        s32 v19 = qadd16(v16, v10);
        s32 v20 = qadd16(v17, v10);
        s32 v21 = usat16<8>(v18);
        s32 v22 = usat16<8>(v19);
        s32 v23 = usat16<8>(v20);
        s32 v24 = qadd16(v15, v14);
        s32 v25 = qadd16(v16, v14);
        s32 v26 = qadd16(v17, v14);
        s32 v27 = usat16<8>(v24);
        s32 v28 = usat16<8>(v25);
        s32 v29 = usat16<8>(v26);
        s32 v30 = v22 | v21 << 8;
        field<u16>(output, rowSize + 0x4) = v30;
        field<s32>(output, rowSize) = (v23 | v23 << 0x18) & (-0x10000) | (u16)(v30 >> 16);
        s32 v31 = v28 | v27 << 8;
        field<u16>(output, 0x4) = v31;
        field<s32>(output, 0x0) = (v29 | v29 << 0x18) & (-0x10000) | (u16)(v31 >> 16);
        output = &output[6];
        if (isRowEnd != 0) {
            s32 isBlockEnd = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-56];
            if (isBlockEnd != 0) luma = &luma[64];
            output = &output[rowSize * 2 - 48];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888BlockMcu444(s32 x, s32 y)
{
    u8* output = &mOutput[mRowSizes[1] * y + x * 24];
    u8* chroma = &mCb[0];
    s32 pixelOffsets = 0x234DC4;
    s32 counter = 128;
    for (;;) {
        u16 crPair = field<u16>(chroma, 0x40);
        u16 cbPair = field<u16>(chroma, 0x0);
        chroma = &chroma[2];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        counter += 0x40000000;
        s32 chromaPairs = cbPair | crPair << 16;
        s32 v10 = uxtb16(chromaPairs);
        s32 v11 = uxtb16((u32)chromaPairs >> 8);
        u16 v12 = field<u16>(chroma, 0x7E);
        s32 v13 = uxtb16(ror(v12 | v12 << 8, 16));
        s32 v14 = qadd16(((s16)v10 * (s16)greenFactors + (v10 >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000) | (u16)((v11 >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE), v13);
        s32 v15 = qadd16(((s16)v10 * (s16)redBlueFactors + blueOffset) * 4 & (-0x10000) | (u16)((s16)v11 * (s16)greenFactors + (v11 >> 16) * (greenFactors >> 16) + greenOffset >> 0xF), v13);
        s32 v16 = qadd16(((v10 >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000) | (u16)((s16)v11 * (s16)redBlueFactors + blueOffset >> 0xE), v13);
        u8 pixelOffset = field<u8>(pixelOffsets, 0x0);
        pixelOffsets++;
        s32 v18 = usat16<8>(v14);
        s32 v19 = usat16<8>(v15);
        s32 v20 = usat16<8>(v16);
        s32 v21 = v19 | v18 << 8;
        field<u16>(output, pixelOffset) = v21;
        field<s32>(output, pixelOffset - 0x4) = (v20 | v20 << 0x18) & (-0x10000) | (u16)(v21 >> 16);
        if ((u32)(counter) < (u32)0x40000000) {
            s32 v22 = counter & 1;
            counter = (u32)counter >> 1;
            if (counter == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888BlockMcu422(s32 x, s32 y)
{
    u8* output = &mOutput[mRowSizes[1] * y + x * 24];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 pixelOffsets = 0x234EB4;
    s32 counter = 0x210080;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v9 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v9 < 0) luma = &luma[56];
        u8 p32 = *luma;
        luma = &luma[2];
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset >> 0xF;
        s32 red = (cbCr >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE;
        s32 blue = (s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE;
        s32 v14 = luma[-1] | p32 << 16 & (-0x10000);
        u16 pixelOffset = field<u16>(pixelOffsets, 0x0);
        pixelOffsets += 2;
        s32 v16 = qadd16((u16)red | green << 16 & (-0x10000), v14);
        s32 v17 = qadd16((u16)green | blue << 16 & (-0x10000), v14);
        s32 v18 = qadd16((u16)blue | red << 16 & (-0x10000), v14);
        s32 v19 = usat16<8>(v16);
        s32 v20 = usat16<8>(v17);
        s32 v21 = usat16<8>(v18);
        s32 v22 = v20 | v19 << 8;
        field<u16>(output, pixelOffset) = v22;
        field<s32>(output, pixelOffset - 0x4) = (v21 | v21 << 0x18) & (-0x10000) | (u16)(v22 >> 16);
        if (isRowEnd != 0) {
            s32 v23 = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-64];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888BlockMcu440(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[1];
    u8* output = &mOutput[rowSize * y + x * 24];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    u8* lowerOutput = &output[rowSize * 8];
    s32 pixelOffsets = 0x23501C;
    s32 counter = 0x88;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 redBlueFactors = 0x59BB7169;
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        counter += 0x20000000;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        u8 p32 = *luma;
        luma = &luma[1];
        u8 p33 = luma[7];
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + 0x43FB00 >> 0xF;
        s32 v6 = (u16)p32 | p32 << 16 & (-0x10000);
        s32 v7 = (u16)p33 | p33 << 16 & (-0x10000);
        s32 v8 = (u16)((s16)cbCr * (s16)redBlueFactors + (s32)(s32)0xFFC76B80 >> 0xE) | (cbCr >> 16) * (redBlueFactors >> 16) + (s32)(s32)0xFFD34280 >> 0xE << 16 & (-0x10000);
        u8 pixelOffset = field<u8>(pixelOffsets, 0x0);
        pixelOffsets++;
        s32 v10 = qadd16((u16)green | green << 16 & (-0x10000), (u16)v6 | v7 & (-0x10000));
        s32 v11 = qadd16(v8, v7);
        s32 v12 = qadd16(v8, v6);
        s32 v13 = usat16<8>(v10);
        s32 v14 = usat16<8>(v11);
        s32 v15 = usat16<8>(v12);
        s32 v16 = v14 | (u32)v13 >> 8;
        field<u16>(output, pixelOffset) = v16;
        output[pixelOffset + 2] = (u32)v16 >> 16;
        s32 v17 = v15 | v13 << 8;
        field<u16>(output, pixelOffset - 0x6) = v17;
        output[pixelOffset - 4] = (u32)v17 >> 16;
        if ((u32)(counter) < (u32)0x20000000) {
            s32 isBlockEnd = counter & 1;
            counter = (u32)counter >> 1;
            s32 v19 = counter;
            luma = &luma[8];
            if (isBlockEnd != 0) {
                output = lowerOutput;
                pixelOffsets = 0x23501C;
            }
            if (v19 == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888BlockMcu420(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[1];
    u8* output = &mOutput[rowSize * y + x * 24];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    u8* lowerOutput = &output[rowSize * 8];
    s32 pixelOffsets = 0x235158;
    s32 counter = 0x210088;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v9 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v9 < 0) luma = &luma[56];
        s32 v11 = luma[9] | luma[8] << 16 & (-0x10000);
        u8 p32 = *luma;
        luma = &luma[2];
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset >> 0xF;
        s32 red = (cbCr >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE;
        s32 blue = (s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE;
        s32 v15 = luma[-1] | p32 << 16 & (-0x10000);
        s32 v16 = (u16)red | green << 16 & (-0x10000);
        s32 v17 = (u16)green | blue << 16 & (-0x10000);
        s32 v18 = (u16)blue | red << 16 & (-0x10000);
        s32 v19 = qadd16(v16, v15);
        s32 v20 = qadd16(v17, v15);
        s32 v21 = qadd16(v18, v15);
        u16 pixelOffset = field<u16>(pixelOffsets, 0x0);
        pixelOffsets += 2;
        s32 v23 = usat16<8>(v19);
        s32 v24 = usat16<8>(v20);
        s32 v25 = usat16<8>(v21);
        s32 v26 = qadd16(v16, v11);
        s32 v27 = qadd16(v17, v11);
        s32 v28 = qadd16(v18, v11);
        s32 v29 = usat16<8>(v26);
        s32 v30 = usat16<8>(v27);
        s32 v31 = usat16<8>(v28);
        s32 v32 = v24 | v23 << 8;
        field<s32>(output, pixelOffset) = (v25 | v25 << 0x18) & (-0x10000) | (u16)(v32 >> 16);
        s32 v33 = v30 | v29 << 8;
        field<s32>(output, pixelOffset + 0x4) = (u16)v32 | v33 & (-0x10000);
        field<s32>(output, pixelOffset + 0x8) = (u16)((u32)(v31 | v31 << 0x18) >> 16) | v33 << 16 & (-0x10000);
        if (isRowEnd != 0) {
            s32 isBlockEnd = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-56];
            if (isBlockEnd != 0) {
                output = lowerOutput;
                luma = &luma[64];
                pixelOffsets = 0x235158;
            }
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgba8888Mcu444(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[2];
    u8* output = &mOutput[rowSize * y + x * 4];
    u8* chroma = &mCb[0];
    s32 counter = 128;
    for (;;) {
        u16 crPair = field<u16>(chroma, 0x40);
        u16 cbPair = field<u16>(chroma, 0x0);
        chroma = &chroma[2];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 alpha = 0xFF0000;
        counter += 0x40000000;
        s32 chromaPairs = cbPair | crPair << 16;
        u8 p22 = chroma[126];
        s32 v11 = uxtb16(chromaPairs);
        s32 v12 = uxtb16((u32)chromaPairs >> 8);
        u8 p23 = chroma[127];
        s32 v13 = usat16<8>((u16)(p22 + ((s16)v11 * (s16)greenFactors + (v11 >> 16) * (greenFactors >> 16) + greenOffset >> 0xF)) | alpha & (-0x10000));
        s32 v14 = usat16<8>((u16)(p22 + ((v11 >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE)) | (p22 + ((s16)v11 * (s16)redBlueFactors + blueOffset >> 0xE)) * 0x10000 & (-0x10000));
        s32 v15 = usat16<8>((u16)(p23 + ((s16)v12 * (s16)greenFactors + (v12 >> 16) * (greenFactors >> 16) + greenOffset >> 0xF)) | alpha & (-0x10000));
        s32 v16 = usat16<8>((u16)(p23 + ((v12 >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE)) | (p23 + ((s16)v12 * (s16)redBlueFactors + blueOffset >> 0xE)) * 0x10000 & (-0x10000));
        field<s32>(output, 0x0) = v14 | v13 << 8;
        field<s32>(output, 0x4) = v16 | v15 << 8;
        output = &output[8];
        if ((u32)(counter) < (u32)0x40000000) {
            s32 v17 = counter & 1;
            counter = (u32)counter >> 1;
            if (counter == 0) break;
            output = &output[rowSize - 32];
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgba8888Mcu422(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[2];
    u8* output = &mOutput[rowSize * y + x * 4];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 0x210080;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 alpha = 0xFF0000;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v9 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v9 < 0) luma = &luma[56];
        u8 p32 = *luma;
        luma = &luma[2];
        u8 p33 = luma[-1];
        s32 v11 = alpha & (-0x10000) | (u16)((s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset >> 0xF);
        s32 v12 = (u16)((cbCr >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE) | ((s16)cbCr * (s16)redBlueFactors + blueOffset) * 4 & (-0x10000);
        s32 v13 = qadd16(v11, p32);
        s32 v14 = qadd16(v11, p33);
        s32 v15 = qadd16(v12, p32 | p32 << 16);
        s32 v16 = qadd16(v12, p33 | p33 << 16);
        s32 v17 = usat16<8>(v13);
        s32 v18 = usat16<8>(v14);
        s32 v19 = usat16<8>(v15);
        s32 v20 = usat16<8>(v16);
        field<s32>(output, 0x0) = v19 | v17 << 8;
        field<s32>(output, 0x4) = v20 | v18 << 8;
        output = &output[8];
        if (isRowEnd != 0) {
            s32 v21 = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-64];
            output = &output[rowSize - 64];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgba8888Mcu440(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[2];
    u8* output = &mOutput[rowSize * y + x * 4];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 128;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 redBlueFactors = 0x59BB7169;
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        counter += 0x20000000;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        u8 p32 = *luma;
        luma = &luma[1];
        u8 p33 = luma[7];
        s32 v5 = (u16)((cbCr >> 16) * (redBlueFactors >> 16) + (s32)(s32)0xFFD34280 >> 0xE) | ((s16)cbCr * (s16)redBlueFactors + (s32)(s32)0xFFC76B80) * 4 & (-0x10000);
        s32 v6 = 0xFF0000 & (-0x10000) | (u16)((s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + 0x43FB00 >> 0xF);
        s32 v7 = qadd16(v6, p32);
        s32 v8 = qadd16(v6, p33);
        s32 v9 = qadd16(v5, p32 | p32 << 16);
        s32 v10 = qadd16(v5, p33 | p33 << 16);
        s32 v11 = usat16<8>(v7);
        s32 v12 = usat16<8>(v8);
        s32 v13 = usat16<8>(v9);
        s32 v14 = usat16<8>(v10);
        field<s32>(output, rowSize) = v14 | v12 << 8;
        field<s32>(output, 0x0) = v13 | v11 << 8;
        output = &output[4];
        if ((u32)(counter) < (u32)0x20000000) {
            s32 v15 = counter & 1;
            counter = (u32)counter >> 1;
            luma = &luma[8];
            output = &output[rowSize * 2 - 32];
            if (counter == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgba8888Mcu420(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[2];
    u8* output = &mOutput[rowSize * y + x * 4];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 0x210088;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 alpha = 0xFF0000;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v9 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v9 < 0) luma = &luma[56];
        u8 p32 = luma[8];
        u8 p33 = luma[9];
        s32 v11 = alpha & (-0x10000) | (u16)((s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset >> 0xF);
        s32 v12 = (u16)((cbCr >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE) | ((s16)cbCr * (s16)redBlueFactors + blueOffset) * 4 & (-0x10000);
        s32 v13 = qadd16(v11, p32);
        s32 v14 = qadd16(v11, p33);
        s32 v15 = qadd16(v12, p32 | p32 << 16);
        s32 v16 = qadd16(v12, p33 | p33 << 16);
        s32 v17 = usat16<8>(v13);
        s32 v18 = usat16<8>(v14);
        s32 v19 = usat16<8>(v15);
        s32 v20 = usat16<8>(v16);
        u8 p34 = *luma;
        luma = &luma[2];
        u8 p35 = luma[-1];
        field<s32>(output, rowSize) = v19 | v17 << 8;
        field<s32>(output, rowSize + 0x4) = v20 | v18 << 8;
        s32 v21 = qadd16(v11, p34);
        s32 v22 = qadd16(v11, p35);
        s32 v23 = qadd16(v12, p34 | p34 << 16);
        s32 v24 = qadd16(v12, p35 | p35 << 16);
        s32 v25 = usat16<8>(v21);
        s32 v26 = usat16<8>(v22);
        s32 v27 = usat16<8>(v23);
        s32 v28 = usat16<8>(v24);
        field<s32>(output, 0x0) = v27 | v25 << 8;
        field<s32>(output, 0x4) = v28 | v26 << 8;
        output = &output[8];
        if (isRowEnd != 0) {
            s32 isBlockEnd = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-56];
            if (isBlockEnd != 0) luma = &luma[64];
            output = &output[rowSize * 2 - 64];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888BlockMcu444(s32 x, s32 y)
{
    u8* output = &mOutput[mRowSizes[2] * y + x * 32];
    u8* chroma = &mCb[0];
    s32 pixelOffsets = 0x2355E8;
    s32 counter = 128;
    for (;;) {
        u16 crPair = field<u16>(chroma, 0x40);
        u16 cbPair = field<u16>(chroma, 0x0);
        chroma = &chroma[2];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 alpha = 0xFF;
        counter += 0x40000000;
        s32 chromaPairs = cbPair | crPair << 16;
        s32 v11 = uxtb16(chromaPairs);
        s32 v12 = uxtb16((u32)chromaPairs >> 8);
        u8 p22 = chroma[126];
        u8 p23 = chroma[127];
        s32 v13 = p22 | p22 << 16;
        s32 v14 = p23 | p23 << 16;
        s32 v15 = qadd16((u16)((s16)v11 * (s16)redBlueFactors + blueOffset >> 0xE) | ((v11 >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000), v13);
        s32 v16 = qadd16((u16)alpha | ((s16)v11 * (s16)greenFactors + (v11 >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000), v13);
        s32 v17 = qadd16((u16)((s16)v12 * (s16)redBlueFactors + blueOffset >> 0xE) | ((v12 >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000), v14);
        s32 v18 = qadd16((u16)alpha | ((s16)v12 * (s16)greenFactors + (v12 >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000), v14);
        u8 pixelOffset = field<u8>(pixelOffsets, 0x0);
        pixelOffsets++;
        s32 v20 = usat16<8>(v15);
        s32 v21 = usat16<8>(v16);
        s32 v22 = usat16<8>(v17);
        s32 v23 = usat16<8>(v18);
        field<s32>(output, pixelOffset) = v21 | v20 << 8;
        field<s32>(output, pixelOffset + 0x4) = v23 | v22 << 8;
        if ((u32)(counter) < (u32)0x40000000) {
            s32 v24 = counter & 1;
            counter = (u32)counter >> 1;
            if (counter == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888BlockMcu422(s32 x, s32 y)
{
    u8* output = &mOutput[mRowSizes[2] * y + x * 32];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 pixelOffsets = 0x2356D4;
    s32 counter = 0x210080;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 alpha = 0xFF;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v9 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v9 < 0) luma = &luma[56];
        u8 p32 = *luma;
        luma = &luma[2];
        u8 p33 = luma[-1];
        s32 v11 = p32 | p32 << 16;
        s32 v12 = p33 | p33 << 16;
        s32 v13 = (u16)alpha | ((s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000);
        s32 v14 = (u16)((s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE) | ((cbCr >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000);
        s32 v15 = qadd16(v14, v11);
        s32 v16 = qadd16(v13, v11);
        s32 v17 = qadd16(v14, v12);
        s32 v18 = qadd16(v13, v12);
        u8 pixelOffset = field<u8>(pixelOffsets, 0x0);
        pixelOffsets++;
        s32 v20 = usat16<8>(v15);
        s32 v21 = usat16<8>(v16);
        s32 v22 = usat16<8>(v17);
        s32 v23 = usat16<8>(v18);
        u8* p4 = &output[pixelOffset * 4];
        field<s32>(p4, 0x0) = v21 | v20 << 8;
        field<s32>(p4, 0x4) = v23 | v22 << 8;
        if (isRowEnd != 0) {
            s32 v24 = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-64];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888BlockMcu440(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[2];
    u8* output = &mOutput[rowSize * y + x * 32];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    u8* lowerOutput = &output[rowSize * 8];
    s32 pixelOffsets = 0x2357EC;
    s32 counter = 0x88;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 redBlueFactors = 0x59BB7169;
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        counter += 0x20000000;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        u8 p32 = *luma;
        luma = &luma[1];
        u8 p33 = luma[7];
        s32 v5 = p32 | p32 << 16;
        s32 v6 = (u16)((s16)cbCr * (s16)redBlueFactors + (s32)(s32)0xFFC76B80 >> 0xE) | ((cbCr >> 16) * (redBlueFactors >> 16) + (s32)(s32)0xFFD34280) * 4 & (-0x10000);
        s32 v7 = (u16)0xFF | ((s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + 0x43FB00) * 2 & (-0x10000);
        s32 v8 = p33 | p33 << 16;
        s32 v9 = qadd16(v6, v5);
        s32 v10 = qadd16(v7, v5);
        s32 v11 = qadd16(v6, v8);
        s32 v12 = qadd16(v7, v8);
        u8 pixelOffset = field<u8>(pixelOffsets, 0x0);
        pixelOffsets++;
        s32 v14 = usat16<8>(v9);
        s32 v15 = usat16<8>(v10);
        s32 v16 = usat16<8>(v11);
        s32 v17 = usat16<8>(v12);
        field<s32>(output, pixelOffset) = v15 | v14 << 8;
        field<s32>(output, pixelOffset + 0x8) = v17 | v16 << 8;
        if ((u32)(counter) < (u32)0x20000000) {
            s32 isBlockEnd = counter & 1;
            counter = (u32)counter >> 1;
            s32 v19 = counter;
            luma = &luma[8];
            if (isBlockEnd != 0) {
                output = lowerOutput;
                pixelOffsets = 0x2357EC;
            }
            if (v19 == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888BlockMcu420(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[2];
    u8* output = &mOutput[rowSize * y + x * 32];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    u8* lowerOutput = &output[rowSize * 8];
    s32 pixelOffsets = 0x235928;
    s32 counter = 0x210088;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 alpha = 0xFF;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v9 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v9 < 0) luma = &luma[56];
        u8 p32 = *luma;
        luma = &luma[2];
        u8 p33 = luma[-1];
        s32 v11 = p32 | p32 << 16;
        s32 v12 = p33 | p33 << 16;
        s32 v13 = (u16)alpha | ((s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000);
        s32 v14 = (u16)((s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE) | ((cbCr >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000);
        s32 v15 = qadd16(v14, v11);
        s32 v16 = qadd16(v13, v11);
        s32 v17 = qadd16(v14, v12);
        s32 v18 = qadd16(v13, v12);
        u8 pixelOffset = field<u8>(pixelOffsets, 0x0);
        pixelOffsets++;
        s32 v20 = usat16<8>(v15);
        s32 v21 = usat16<8>(v16);
        s32 v22 = usat16<8>(v17);
        s32 v23 = usat16<8>(v18);
        u8 p34 = luma[6];
        u8* p5 = &output[pixelOffset * 4];
        u8 p35 = luma[7];
        field<s32>(p5, 0x0) = v21 | v20 << 8;
        field<s32>(p5, 0x4) = v23 | v22 << 8;
        s32 v24 = p34 | p34 << 16;
        s32 v25 = p35 | p35 << 16;
        s32 v26 = qadd16(v14, v24);
        s32 v27 = qadd16(v13, v24);
        s32 v28 = qadd16(v14, v25);
        s32 v29 = qadd16(v13, v25);
        s32 v30 = usat16<8>(v26);
        s32 v31 = usat16<8>(v27);
        s32 v32 = usat16<8>(v28);
        s32 v33 = usat16<8>(v29);
        field<s32>(p5, 0x8) = v31 | v30 << 8;
        field<s32>(p5, 0xC) = v33 | v32 << 8;
        if (isRowEnd != 0) {
            s32 isBlockEnd = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-56];
            if (isBlockEnd != 0) {
                output = lowerOutput;
                luma = &luma[64];
                pixelOffsets = 0x235928;
            }
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888Mcu444(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[1];
    u8* output = &mOutput[rowSize * y + x * 3];
    u8* chroma = &mCb[0];
    s32 counter = 128;
    for (;;) {
        u16 crPair = field<u16>(chroma, 0x40);
        u16 cbPair = field<u16>(chroma, 0x0);
        chroma = &chroma[2];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        counter += 0x40000000;
        s32 chromaPairs = cbPair | crPair << 16;
        u16 v10 = field<u16>(chroma, 0x7E);
        s32 v11 = uxtb16(chromaPairs);
        s32 v12 = uxtb16((u32)chromaPairs >> 8);
        s32 v13 = uxtb16(ror(v10 | v10 << 8, 16));
        s32 v14 = qadd16(((s16)v11 * (s16)greenFactors + (v11 >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000) | (u16)((v12 >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE), v13);
        s32 v15 = qadd16(((s16)v11 * (s16)redBlueFactors + blueOffset) * 4 & (-0x10000) | (u16)((s16)v12 * (s16)greenFactors + (v12 >> 16) * (greenFactors >> 16) + greenOffset >> 0xF), v13);
        s32 v16 = qadd16(((v11 >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000) | (u16)((s16)v12 * (s16)redBlueFactors + blueOffset >> 0xE), v13);
        s32 v17 = usat16<8>(v14);
        s32 v18 = usat16<8>(v15);
        s32 v19 = usat16<8>(v16);
        s32 v20 = v18 | v17 << 8;
        field<u16>(output, 0x4) = v20;
        field<s32>(output, 0x0) = (v19 | v19 << 0x18) & (-0x10000) | (u16)(v20 >> 16);
        output = &output[6];
        if ((u32)(counter) < (u32)0x40000000) {
            s32 v21 = counter & 1;
            counter = (u32)counter >> 1;
            if (counter == 0) break;
            output = &output[rowSize - 24];
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888Mcu422(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[1];
    u8* output = &mOutput[rowSize * y + x * 3];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 0x210080;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v8 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v8 < 0) luma = &luma[56];
        u8 p32 = *luma;
        luma = &luma[2];
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset >> 0xF;
        s32 red = (cbCr >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE;
        s32 blue = (s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE;
        s32 v13 = luma[-1] | p32 << 16 & (-0x10000);
        s32 v14 = qadd16((u16)red | green << 16 & (-0x10000), v13);
        s32 v15 = qadd16((u16)green | blue << 16 & (-0x10000), v13);
        s32 v16 = qadd16((u16)blue | red << 16 & (-0x10000), v13);
        s32 v17 = usat16<8>(v14);
        s32 v18 = usat16<8>(v15);
        s32 v19 = usat16<8>(v16);
        s32 v20 = v18 | v17 << 8;
        field<u16>(output, 0x4) = v20;
        field<s32>(output, 0x0) = (v19 | v19 << 0x18) & (-0x10000) | (u16)(v20 >> 16);
        output = &output[6];
        if (isRowEnd != 0) {
            s32 v21 = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-64];
            output = &output[rowSize - 48];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888Mcu440(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[1];
    u8* output = &mOutput[rowSize * y + x * 3];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 128;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 redBlueFactors = 0x59BB7169;
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        counter += 0x20000000;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        u8 p32 = *luma;
        luma = &luma[1];
        u8 p33 = luma[7];
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + 0x43FB00 >> 0xF;
        s32 v6 = (u16)p32 | p32 << 16 & (-0x10000);
        s32 v7 = (u16)p33 | p33 << 16 & (-0x10000);
        s32 v8 = (u16)((s16)cbCr * (s16)redBlueFactors + (s32)(s32)0xFFC76B80 >> 0xE) | (cbCr >> 16) * (redBlueFactors >> 16) + (s32)(s32)0xFFD34280 >> 0xE << 16 & (-0x10000);
        s32 v9 = qadd16((u16)green | green << 16 & (-0x10000), (u16)v6 | v7 & (-0x10000));
        s32 v10 = qadd16(v8, v7);
        s32 v11 = qadd16(v8, v6);
        s32 v12 = usat16<8>(v9);
        s32 v13 = usat16<8>(v10);
        s32 v14 = usat16<8>(v11);
        s32 v15 = v13 | (u32)v12 >> 8;
        field<u16>(output, rowSize) = v15;
        s32 v16 = v14 | v12 << 8;
        field<u16>(output, 0x0) = v16;
        output[rowSize + 2] = (u32)v15 >> 16;
        output[2] = (u32)v16 >> 16;
        output = &output[3];
        if ((u32)(counter) < (u32)0x20000000) {
            s32 v17 = counter & 1;
            counter = (u32)counter >> 1;
            luma = &luma[8];
            output = &output[rowSize * 2 - 24];
            if (counter == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888Mcu420(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[1];
    u8* output = &mOutput[rowSize * y + x * 3];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 0x210088;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v8 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v8 < 0) luma = &luma[56];
        s32 v10 = luma[9] | luma[8] << 16 & (-0x10000);
        u8 p32 = *luma;
        luma = &luma[2];
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset >> 0xF;
        s32 red = (cbCr >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE;
        s32 blue = (s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE;
        s32 v14 = luma[-1] | p32 << 16 & (-0x10000);
        s32 v15 = (u16)red | green << 16 & (-0x10000);
        s32 v16 = (u16)green | blue << 16 & (-0x10000);
        s32 v17 = (u16)blue | red << 16 & (-0x10000);
        s32 v18 = qadd16(v15, v10);
        s32 v19 = qadd16(v16, v10);
        s32 v20 = qadd16(v17, v10);
        s32 v21 = usat16<8>(v18);
        s32 v22 = usat16<8>(v19);
        s32 v23 = usat16<8>(v20);
        s32 v24 = qadd16(v15, v14);
        s32 v25 = qadd16(v16, v14);
        s32 v26 = qadd16(v17, v14);
        s32 v27 = usat16<8>(v24);
        s32 v28 = usat16<8>(v25);
        s32 v29 = usat16<8>(v26);
        s32 v30 = v22 | v21 << 8;
        field<u16>(output, rowSize + 0x4) = v30;
        field<s32>(output, rowSize) = (v23 | v23 << 0x18) & (-0x10000) | (u16)(v30 >> 16);
        s32 v31 = v28 | v27 << 8;
        field<u16>(output, 0x4) = v31;
        field<s32>(output, 0x0) = (v29 | v29 << 0x18) & (-0x10000) | (u16)(v31 >> 16);
        output = &output[6];
        if (isRowEnd != 0) {
            s32 isBlockEnd = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-56];
            if (isBlockEnd != 0) luma = &luma[64];
            output = &output[rowSize * 2 - 48];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888Mcu444(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[2];
    u8* output = &mOutput[rowSize * y + x * 4];
    u8* chroma = &mCb[0];
    s32 counter = 128;
    for (;;) {
        u16 crPair = field<u16>(chroma, 0x40);
        u16 cbPair = field<u16>(chroma, 0x0);
        chroma = &chroma[2];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 alpha = 0xFF;
        counter += 0x40000000;
        s32 chromaPairs = cbPair | crPair << 16;
        u8 p22 = chroma[126];
        s32 v11 = uxtb16(chromaPairs);
        s32 v12 = uxtb16((u32)chromaPairs >> 8);
        u8 p23 = chroma[127];
        s32 v13 = p22 | p22 << 16;
        s32 v14 = p23 | p23 << 16;
        s32 v15 = qadd16((u16)((s16)v11 * (s16)redBlueFactors + blueOffset >> 0xE) | ((v11 >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000), v13);
        s32 v16 = qadd16((u16)alpha | ((s16)v11 * (s16)greenFactors + (v11 >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000), v13);
        s32 v17 = qadd16((u16)((s16)v12 * (s16)redBlueFactors + blueOffset >> 0xE) | ((v12 >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000), v14);
        s32 v18 = qadd16((u16)alpha | ((s16)v12 * (s16)greenFactors + (v12 >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000), v14);
        s32 v19 = usat16<8>(v15);
        s32 v20 = usat16<8>(v16);
        s32 v21 = usat16<8>(v17);
        s32 v22 = usat16<8>(v18);
        field<s32>(output, 0x0) = v20 | v19 << 8;
        field<s32>(output, 0x4) = v22 | v21 << 8;
        output = &output[8];
        if ((u32)(counter) < (u32)0x40000000) {
            s32 v23 = counter & 1;
            counter = (u32)counter >> 1;
            if (counter == 0) break;
            output = &output[rowSize - 32];
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888Mcu422(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[2];
    u8* output = &mOutput[rowSize * y + x * 4];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 0x210080;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 alpha = 0xFF;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v9 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v9 < 0) luma = &luma[56];
        u8 p32 = *luma;
        luma = &luma[2];
        u8 p33 = luma[-1];
        s32 v11 = (u16)alpha | ((s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000);
        s32 v12 = (u16)((s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE) | ((cbCr >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000);
        s32 v13 = p32 | p32 << 16;
        s32 v14 = p33 | p33 << 16;
        s32 v15 = qadd16(v12, v13);
        s32 v16 = qadd16(v11, v13);
        s32 v17 = qadd16(v12, v14);
        s32 v18 = qadd16(v11, v14);
        s32 v19 = usat16<8>(v15);
        s32 v20 = usat16<8>(v16);
        s32 v21 = usat16<8>(v17);
        s32 v22 = usat16<8>(v18);
        field<s32>(output, 0x0) = v20 | v19 << 8;
        field<s32>(output, 0x4) = v22 | v21 << 8;
        output = &output[8];
        if (isRowEnd != 0) {
            s32 v23 = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-64];
            output = &output[rowSize - 64];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888Mcu440(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[2];
    u8* output = &mOutput[rowSize * y + x * 4];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 128;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 redBlueFactors = 0x59BB7169;
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        counter += 0x20000000;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        u8 p32 = *luma;
        luma = &luma[1];
        u8 p33 = luma[7];
        s32 v5 = p32 | p32 << 16;
        s32 v6 = (u16)((s16)cbCr * (s16)redBlueFactors + (s32)(s32)0xFFC76B80 >> 0xE) | ((cbCr >> 16) * (redBlueFactors >> 16) + (s32)(s32)0xFFD34280) * 4 & (-0x10000);
        s32 v7 = (u16)0xFF | ((s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + 0x43FB00) * 2 & (-0x10000);
        s32 v8 = p33 | p33 << 16;
        s32 v9 = qadd16(v6, v5);
        s32 v10 = qadd16(v7, v5);
        s32 v11 = qadd16(v6, v8);
        s32 v12 = qadd16(v7, v8);
        s32 v13 = usat16<8>(v9);
        s32 v14 = usat16<8>(v10);
        s32 v15 = usat16<8>(v11);
        s32 v16 = usat16<8>(v12);
        field<s32>(output, rowSize) = v16 | v15 << 8;
        field<s32>(output, 0x0) = v14 | v13 << 8;
        output = &output[4];
        if ((u32)(counter) < (u32)0x20000000) {
            s32 v17 = counter & 1;
            counter = (u32)counter >> 1;
            luma = &luma[8];
            output = &output[rowSize * 2 - 32];
            if (counter == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888Mcu420(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[2];
    u8* output = &mOutput[rowSize * y + x * 4];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 0x210088;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 greenOffset = 0x43FB00;
        s32 redBlueFactors = 0x59BB7169;
        s32 redOffset = (s32)(s32)0xFFD34280;
        s32 blueOffset = (s32)(s32)0xFFC76B80;
        s32 alpha = 0xFF;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v9 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v9 < 0) luma = &luma[56];
        u8 p32 = luma[8];
        u8 p33 = luma[9];
        s32 v11 = (u16)alpha | ((s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000);
        s32 v12 = (u16)((s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE) | ((cbCr >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000);
        s32 v13 = p32 | p32 << 16;
        s32 v14 = p33 | p33 << 16;
        s32 v15 = qadd16(v12, v13);
        s32 v16 = qadd16(v11, v13);
        s32 v17 = qadd16(v12, v14);
        s32 v18 = qadd16(v11, v14);
        s32 v19 = usat16<8>(v15);
        s32 v20 = usat16<8>(v16);
        s32 v21 = usat16<8>(v17);
        s32 v22 = usat16<8>(v18);
        u8 p34 = *luma;
        luma = &luma[2];
        u8 p35 = luma[-1];
        field<s32>(output, rowSize) = v20 | v19 << 8;
        field<s32>(output, rowSize + 0x4) = v22 | v21 << 8;
        s32 v23 = p34 | p34 << 16;
        s32 v24 = p35 | p35 << 16;
        s32 v25 = qadd16(v12, v23);
        s32 v26 = qadd16(v11, v23);
        s32 v27 = qadd16(v12, v24);
        s32 v28 = qadd16(v11, v24);
        s32 v29 = usat16<8>(v25);
        s32 v30 = usat16<8>(v26);
        s32 v31 = usat16<8>(v27);
        s32 v32 = usat16<8>(v28);
        field<s32>(output, 0x0) = v30 | v29 << 8;
        field<s32>(output, 0x4) = v32 | v31 << 8;
        output = &output[8];
        if (isRowEnd != 0) {
            s32 isBlockEnd = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-56];
            if (isBlockEnd != 0) luma = &luma[64];
            output = &output[rowSize * 2 - 64];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::readRational(nn::jpeg::Rational* value, nn::jpeg::Rational* source, bool isLittleEndian)
{
    s32 numerator = source->mNumerator;
    u8 v = field<u8>(source, 0x3);
    value->mNumerator = !isLittleEndian ? rev(numerator) & ~0xFF | v : numerator & 0xFFFFFF | v << 0x18;
    s32 denominator = source->mDenominator;
    value->mDenominator = isLittleEndian ? denominator & 0xFFFFFF | field<u8>(source, 0x7) << 0x18 : field<u8>(source, 0x7) | rev(denominator) & ~0xFF;
}

s32 nn::jpeg::writeIfds(u8* output, u8* tiffHeader, bool isLittleEndian, nn::jpeg::EncodedTag* tags, nn::jpeg::IfdInfo* ifds, u8* ifdEnds, s32 firstTag, s32 lastTag, nn::jpeg::ExifJpegEncoder* encoder)
{
    u16 v9;
    u8* p9;
    s32 i;
    s32 leftShortNum;
    s32 v12;
    u8* p10;
    s32 j;
    s32 leftLongNum;
    s32 ifdIndex = 0;
    s32 tagIndex = firstTag;
    u8* start = output;
    u8 ifdEnd = *ifdEnds;
    nn::jpeg::EncodedTag* encodedTag = &tags[tagIndex];
    encoder->mDsiSignature = NULL;
    while ((u32)tagIndex < (u32)lastTag) {
        nn::jpeg::IfdInfo* ifdInfo = &ifds[ifdIndex];
        u16 tagNum = ifdInfo->mTagNum;
        if (tagNum == 0) {
            if (ifdEnd <= 0x7FFFFFFF && (u32)tagIndex <= 0x7FFFFFFF) {
                s32 v3 = ifdEnd - tagIndex;
                if (v3 > 0) {
                    tagIndex += v3;
                    encodedTag = &encodedTag[v3];
                }
            } else {
                while (tagIndex != ifdEnd) {
                    tagIndex++;
                    encodedTag = (nn::jpeg::EncodedTag*)((u8*)encodedTag + 0xC);
                }
            }
        } else {
            s32 v4 = (u16)tagNum;
            u8* dataOutput = &output[tagNum * 12 + 6];
            if (!isLittleEndian) {
                *output = (u32)v4 >> 8;
            } else {
                *output = v4;
                v4 = (u32)v4 >> 8;
            }
            output[1] = v4;
            u8* entryOutput = &output[2];
            while (tagIndex != ifdEnd) {
                u32 size = encodedTag->mSize;
                if ((s32)size != 0) {
                    ExifTagId tag = encodedTag->mTag;
                    ExifType type = encodedTag->mType;
                    void* data = encodedTag->mData;
                    if (!isLittleEndian) {
                        *entryOutput = (u32)tag >> 8;
                    } else {
                        *entryOutput = tag;
                        tag = (ExifTagId)((u32)tag >> 8);
                    }
                    s32 v5 = (u16)type;
                    entryOutput[1] = tag;
                    u8* typeOutput = &entryOutput[2];
                    if (!isLittleEndian) {
                        *typeOutput = (u32)v5 >> 8;
                    } else {
                        *typeOutput = v5;
                        v5 = (u32)v5 >> 8;
                    }
                    typeOutput[1] = v5;
                    u8* countOutput = &entryOutput[4];
                    s32 valueNum = lsr(size, sEncodedTypeSizeShifts[type]);
                    if (!isLittleEndian) {
                        *countOutput = (u32)valueNum >> 0x18;
                        countOutput[1] = (u32)valueNum >> 16;
                        countOutput[2] = (u32)valueNum >> 8;
                    } else {
                        *countOutput = valueNum;
                        countOutput[1] = (u32)valueNum >> 8;
                        s32 v7 = (u32)valueNum >> 16;
                        valueNum = (u32)valueNum >> 0x18;
                        countOutput[2] = v7;
                    }
                    countOutput[3] = valueNum;
                    if (size > 4) {
                        u8* offsetOutput = &entryOutput[8];
                        u8* dataOffset = &dataOutput[(s32)tiffHeader * -1];
                        if (!isLittleEndian) {
                            *offsetOutput = (s32)dataOffset >> 0x18;
                            offsetOutput[1] = (s32)dataOffset >> 16;
                            offsetOutput[2] = (s32)dataOffset >> 8;
                        } else {
                            *offsetOutput = (s32)dataOffset;
                            offsetOutput[1] = (s32)dataOffset >> 8;
                            s32 v8 = (s32)dataOffset >> 16;
                            dataOffset = (u8*)((s32)dataOffset >> 0x18);
                            offsetOutput[2] = v8;
                        }
                        offsetOutput[3] = (s32)dataOffset;
                        u8* dataEnd = &dataOutput[size];
                        if (!encodedTag->mIsDataSeparate) {
                            if (!isLittleEndian) {
                                switch (type - 3) {
                                case 0:
                                    v9 = field<u16>(data, 0x0);
                                    *dataOutput = v9 >> 8;
                                    dataOutput[1] = v9;
                                    dataOutput = &dataOutput[2];
                                    p9 = &dataEnd[(s32)dataOutput * -1];
                                    if ((s32)&p9[1] <= 1) goto L119;
                                    i = 0;
                                    leftShortNum = (s32)(s32)&p9[((s32)&p9[1] >> 0x1F) + 1] >> 1;
                                    for (;;) {
                                        leftShortNum--;
                                        u16 shortValue = field<u16>(data, i * 2 + 0x2);
                                        i++;
                                        *dataOutput = shortValue >> 8;
                                        dataOutput[1] = shortValue;
                                        dataOutput = &dataOutput[2];
                                        if (leftShortNum == 0) goto L119;
                                    }
                                case 1: case 2: case 6: case 7:
                                    v12 = field<s32>(data, 0x0);
                                    *dataOutput = (u32)v12 >> 0x18;
                                    dataOutput[1] = (u32)v12 >> 16;
                                    dataOutput[2] = (u32)v12 >> 8;
                                    dataOutput[3] = v12;
                                    dataOutput = &dataOutput[4];
                                    p10 = &dataEnd[(s32)dataOutput * -1];
                                    if ((s32)&p10[3] <= 3) goto L119;
                                    j = 0;
                                    leftLongNum = (s32)(s32)&p10[((u32)((s32)&p10[3] >> 0x1F) >> 0x1E) + 3] >> 2;
                                    for (;;) {
                                        s32 longValue = field<s32>(data, j * 4 + 0x4);
                                        leftLongNum--;
                                        j++;
                                        *dataOutput = (u32)longValue >> 0x18;
                                        dataOutput[1] = (u32)longValue >> 16;
                                        dataOutput[2] = (u32)longValue >> 8;
                                        dataOutput[3] = longValue;
                                        dataOutput = &dataOutput[4];
                                        if (leftLongNum == 0) goto L119;
                                    }
                                case 3: case 4: case 5: default:
                                    break;
                                }
                            }
                            if (!encoder->mIsMpo && tagIndex == 0x16) encoder->mDsiSignature = dataOutput;
                            u8* p11 = dataOutput;
                            dataOutput = &dataOutput[1];
                            u8* p12 = &dataEnd[(s32)dataOutput * -1];
                            *p11 = field<u8>(data, 0x0);
                            if ((s32)p12 <= 0) {
                                if ((s32)(size & 1) == 0) goto L119;
                            } else {
                                s32 v15 = (s32)data;
                                u8* p13 = &dataOutput[-1];
                                if (((s32)p12 & 1) != 0) {
                                    u8 v16 = field<u8>(v15, 0x1);
                                    v15++;
                                    p13[1] = v16;
                                    p13 = &p13[1];
                                }
                                s32 v17 = (s32)p12 >> 1;
                                if (v17 == 0) {
                                    dataOutput = &p12[(s32)dataOutput];
                                    if ((s32)(size & 1) == 0) goto L119;
                                } else {
                                    do {
                                        v17--;
                                        p13[1] = field<u8>(v15, 0x1);
                                        u8 v18 = field<u8>(v15, 0x2);
                                        v15 += 2;
                                        p13[2] = v18;
                                        p13 = &p13[2];
                                    } while (v17 != 0);
                                    dataOutput = &p12[(s32)dataOutput];
                                    if ((s32)(size & 1) == 0) goto L119;
                                }
                            }
                            *dataOutput = 0;
                            dataOutput = &dataOutput[1];
                        }
                    } else {
                        if (!isLittleEndian) {
                            if (type == cExifType_Short) {
                                entryOutput[8] = field<u8>(data, 0x1);
                                entryOutput[9] = field<u8>(data, 0x0);
                                if ((s32)size != 4) {
                                    entryOutput[11] = 0;
                                    entryOutput[10] = 0;
                                    goto L119;
                                }
                                entryOutput[10] = field<u8>(data, 0x3);
                                entryOutput[11] = field<u8>(data, 0x2);
                                goto L119;
                            }
                            if (type == cExifType_Long || type == cExifType_SLong) {
                                s32 v19 = field<s32>(data, 0x0);
                                entryOutput[8] = (u32)v19 >> 0x18;
                                entryOutput[9] = (u32)v19 >> 16;
                                entryOutput[10] = (u32)v19 >> 8;
                                entryOutput[11] = v19;
                                goto L119;
                            }
                        }
                        entryOutput[11] = 0;
                        s32 v20 = (s32)size - 1;
                        entryOutput[10] = 0;
                        entryOutput[9] = 0;
                        u8* p14 = &entryOutput[v20];
                        p14[8] = field<u8>(data, v20);
                        if ((u32)v20 <= 0x7FFFFFFF) {
                            if (v20 > 0) {
                                s32 v21 = (s32)((u8*)data + v20);
                                u8* p15 = &p14[8];
                                if ((v20 & 1) != 0) {
                                    u8 v22 = field<u8>(v21, -0x1);
                                    v21--;
                                    p15[-1] = v22;
                                    p15 = &p15[-1];
                                }
                                u8 v23 = field<u8>(v21, -0x1);
                                s32 v24 = v20 >> 1;
                                if (v24 != 0) {
                                    do {
                                        u8 v25 = field<u8>(v21, -0x2);
                                        v21 -= 2;
                                        p15[-1] = v23;
                                        v23 = field<u8>(v21, -0x1);
                                        v24--;
                                        p15[-2] = v25;
                                        p15 = &p15[-2];
                                    } while (v24 != 0);
                                }
                            }
                        } else {
                            do {
                                v20--;
                                entryOutput[v20 + 8] = field<u8>(data, v20);
                            } while (v20 != 0);
                        }
                    }
                L119:;
                    entryOutput = &entryOutput[12];
                }
                tagIndex++;
                encodedTag = (nn::jpeg::EncodedTag*)((u8*)encodedTag + 0xC);
            }
            s32 nextOffset = ifdInfo->mNextOffset;
            if (!isLittleEndian) {
                *entryOutput = (u32)nextOffset >> 0x18;
                entryOutput[1] = (u32)nextOffset >> 16;
                entryOutput[2] = (u32)nextOffset >> 8;
            } else {
                *entryOutput = nextOffset;
                entryOutput[1] = (u32)nextOffset >> 8;
                s32 v26 = (u32)nextOffset >> 16;
                nextOffset = (u32)nextOffset >> 0x18;
                entryOutput[2] = v26;
            }
            entryOutput[3] = nextOffset;
            output = dataOutput;
        }
        ifdIndex++;
        ifdEnd = ifdEnds[ifdIndex];
    }
    return (s32)&output[(s32)start * -1];
}
