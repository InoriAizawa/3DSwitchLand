#include "Library/Nn/JpegDecodeMcu.hpp"

#include "Library/Nn/JpegError.hpp"
#include "Library/Nn/JpegWriteMcu.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003F003F[];

void nn::jpeg::JpegDecoder::startBits()
{
    s8 freeBits = mFreeBits;
    u8* data = mData;
    u32 position = mPosition;
    s32 stride = mStride;
    mBits = lsl(lsr(ror(mLeftBits | (s32)0x80000000, freeBits), 0x1F - freeBits), 0x1F - freeBits);
    mBitPosition = &data[position];
    mRowSizes[0] = stride << 1;
    mRowSizes[1] = stride * 3;
    mRowSizes[2] = stride << 2;
}

void nn::jpeg::JpegDecoder::finishBits()
{
    u32 bits = mBits;
    u8* bitPosition = mBitPosition;
    u8* data = mData;
    s32 leftBitNum = clz(bits & -bits);
    mFreeBits = leftBitNum;
    mLeftBits = lsr(bits, 32 - leftBitNum);
    mPosition = (s32)&bitPosition[(s32)data * -1];
}

// Decodes one block of 64 coefficients: first the difference to the last DC value, then runs of zeros and values.
void nn::jpeg::JpegDecoder::decodeBlock(s32 tableId, s16* lastDc)
{
    s32 dcBitNum;
    s32 dcDifference;
    s32 dc;
    s16* coef;
    s16* coefEnd;
    s32 bitBuffer;
    u8* acEntry;
    u8 acCodeSize;
    u8 runSize;
    s16* runEnd;
    s32 acBitNum;
    s32 ac;
    s32 error;
    u8* dcEntry;
    u8 dcCodeSize;
    s32 v15;
    s32 v16;
    s32 dcNegativeOffset;
    s32 dcBits;
    s32 tableOffset = tableId == 0 ? 0x270 : 0x7D0;
    u8* dataLast = mDataLast;
    u8* bitPosition = mBitPosition;
    u32 bits = mBits;
    u8 lastByte = mLastByte;
    if ((s32)(bits << 8) == 0) {
        if (bitPosition >= dataLast) goto L101;
        lastByte = *bitPosition;
        bitPosition = &bitPosition[1];
        s32 v2 = bits & -bits;
        s32 v3 = bits & ~v2;
        if (lastByte == 0xFF) bitPosition = &bitPosition[1];
        bits = v3 | ror(lastByte | (s32)0x80000000, clz(v2) + 8);
    }
    dcEntry = &mHuffmanTables[tableOffset + (bits >> 0x18)];
    dcCodeSize = dcEntry[174];
    dcBitNum = dcEntry[430];
    if (dcCodeSize == 0) {
        while ((s32)(bits << 9) == 0) {
            if (bitPosition >= dataLast) goto L103;
            lastByte = *bitPosition;
            bitPosition = &bitPosition[1];
            s32 v4 = bits & -bits;
            s32 v5 = bits & ~v4;
            if (lastByte == 0xFF) bitPosition = &bitPosition[1];
            bits = v5 | ror(lastByte | (s32)0x80000000, clz(v4) + 8);
        }
        u8* dcTable = &mHuffmanTables[tableOffset];
        s32 dcCode = bits >> 0x17;
        u8* dcMaxCode = &dcTable[104];
        bitBuffer = bits << 9;
        if (dcCode > field<s32>(dcTable, 0x68)) {
            for (;;) {
                s32 v8 = (u32)bitBuffer >> 0x1F & 1;
                bitBuffer <<= 1;
                s32 v9 = bitBuffer;
                if (v9 == 0) {
                    if (bitPosition >= dataLast) goto L105;
                    lastByte = *bitPosition;
                    bitPosition = &bitPosition[1];
                    if (lastByte == 0xFF) bitPosition = &bitPosition[1];
                    bitBuffer = 0x1000000 | lastByte << 0x19;
                    v8 = lastByte >> 7 & 1;
                    v9 = bitBuffer;
                }
                s32 v10 = field<s32>(dcMaxCode, 0x4);
                dcMaxCode = &dcMaxCode[4];
                dcCode = dcCode * 2 + (v8 != 0);
                if (dcCode <= v10) break;
                if ((s32)&dcMaxCode[(s32)this * -1 + tableOffset * -1 - 1280] >= 0x88) goto L109;
            }
        }
        s32 dcMinCode = field<s32>(dcMaxCode, -0x44);
        u8* p6 = &mHuffmanTables[tableOffset];
        u8* p7 = &dcMaxCode[(s32)p6 * -1 - 68];
        if ((s32)p7 > 64) goto L10B;
        s32 dcSymbolIndex = (tableOffset == 0x270 ? dcCode + 0x14 : dcCode + 0x14C) - dcMinCode + field<s16>(p6, ((s32)p7 >> 1) + 0x8C);
        if ((u32)dcSymbolIndex >= 0x1800) goto L10B;
        dcBitNum = mHuffmanTables[dcSymbolIndex];
        dcDifference = dcBitNum;
        if (dcDifference == 0) goto L77;
    } else {
        bitBuffer = lsl(bits, dcCodeSize);
        s32 v14 = bitBuffer;
        if (v14 == 0) goto L10F;
        dcDifference = dcBitNum;
        if (dcDifference == 0) goto L77;
    }
    v15 = (u32)bitBuffer >> 0x1F & 1;
    bitBuffer <<= 1;
    v16 = bitBuffer;
    if (v16 == 0) {
        if (bitPosition >= dataLast) goto L107;
        lastByte = *bitPosition;
        bitPosition = &bitPosition[1];
        if (lastByte == 0xFF) bitPosition = &bitPosition[1];
        bitBuffer = 0x1000000 | lastByte << 0x19;
        v15 = lastByte >> 7 & 1;
        v16 = bitBuffer;
    }
    dcNegativeOffset = v15 == 0 ? lsl(1, dcBitNum) - 1 : 0;
    dcBits = 1 - ((v15 != 0) ^ 1);
    for (;;) {
        dcBitNum--;
        if (dcBitNum + 1 <= 1) break;
        s32 v39 = (u32)bitBuffer >> 0x1F & 1;
        bitBuffer <<= 1;
        s32 v40 = bitBuffer;
        if (v40 != 0) {
            dcBits = dcBits * 2 + (v39 != 0);
        } else {
            if (bitPosition >= dataLast) goto L107;
            lastByte = *bitPosition;
            bitPosition = &bitPosition[1];
            if (lastByte == 0xFF) bitPosition = &bitPosition[1];
            bitBuffer = 0x1000000 | lastByte << 0x19;
            dcBits = dcBits * 2 + ((lastByte >> 7 & 1) != 0);
        }
    }
    dcDifference = dcBits - dcNegativeOffset;
L77:;
    dc = *lastDc + dcDifference;
    *lastDc = dc;
    mCoefs[0] = dc;
    coef = &mCoefs[1];
    coefEnd = &coef[63];
    for (;;) {
        if (bitBuffer << 8 == 0) {
            if (bitPosition >= dataLast) goto L101;
            lastByte = *bitPosition;
            bitPosition = &bitPosition[1];
            s32 v21 = bitBuffer & -bitBuffer;
            s32 v22 = bitBuffer & ~v21;
            if (lastByte == 0xFF) bitPosition = &bitPosition[1];
            bitBuffer = v22 | ror(lastByte | (s32)0x80000000, clz(v21) + 8);
        }
        acEntry = &mHuffmanTables[tableOffset + ((u32)bitBuffer >> 0x18) + 688];
        acCodeSize = acEntry[174];
        runSize = acEntry[430];
        if (acCodeSize == 0) {
            while (bitBuffer << 9 == 0) {
                if (bitPosition >= dataLast) goto L103;
                lastByte = *bitPosition;
                bitPosition = &bitPosition[1];
                s32 v23 = bitBuffer & -bitBuffer;
                s32 v24 = bitBuffer & ~v23;
                if (lastByte == 0xFF) bitPosition = &bitPosition[1];
                bitBuffer = v24 | ror(lastByte | (s32)0x80000000, clz(v23) + 8);
            }
            u8* acTable = &mHuffmanTables[tableOffset + 688];
            s32 acCode = (u32)bitBuffer >> 0x17;
            u8* acMaxCode = &acTable[104];
            bitBuffer <<= 9;
            if (acCode > field<s32>(acTable, 0x68)) {
                for (;;) {
                    s32 v26 = (u32)bitBuffer >> 0x1F & 1;
                    bitBuffer <<= 1;
                    s32 v27 = bitBuffer;
                    if (v27 == 0) {
                        if (bitPosition >= dataLast) goto L105;
                        lastByte = *bitPosition;
                        bitPosition = &bitPosition[1];
                        if (lastByte == 0xFF) bitPosition = &bitPosition[1];
                        bitBuffer = 0x1000000 | lastByte << 0x19;
                        v26 = lastByte >> 7 & 1;
                        v27 = bitBuffer;
                    }
                    s32 v28 = field<s32>(acMaxCode, 0x4);
                    acMaxCode = &acMaxCode[4];
                    acCode = acCode * 2 + (v26 != 0);
                    if (acCode <= v28) break;
                    if ((s32)&acMaxCode[(s32)this * -1 + tableOffset * -1 - 1968] >= 0x88) goto L109;
                }
            }
            s32 acMinCode = field<s32>(acMaxCode, -0x44);
            u8* p13 = &mHuffmanTables[tableOffset + 688];
            u8* p14 = &acMaxCode[(s32)p13 * -1 - 68];
            if ((s32)p14 > 64) goto L10B;
            s32 acSymbolIndex = (tableOffset + 0x2B0 == 0x520 ? acCode + 0x38 : acCode + 0x170) - acMinCode + field<s16>(p13, ((s32)p14 >> 1) + 0x8C);
            if ((u32)acSymbolIndex >= 0x1800) goto L10B;
            runSize = mHuffmanTables[acSymbolIndex];
        } else {
            bitBuffer = lsl(bitBuffer, acCodeSize);
            if (bitBuffer == 0) goto L10F;
        }
        if (runSize == 0) break;
        runEnd = &coef[(runSize >> 4)];
        if (runEnd >= coefEnd) {
            error = -0x73;
            goto L111;
        }
        for (;;) {
            s16* p16 = coef;
            if (p16 >= runEnd) break;
            *coef = 0;
            coef = &coef[1];
        }
        acBitNum = runSize & 0xF;
        ac = acBitNum;
        if (acBitNum != 0) {
            s32 v33 = (u32)bitBuffer >> 0x1F & 1;
            bitBuffer <<= 1;
            s32 v34 = bitBuffer;
            if (v34 == 0) {
                if (bitPosition >= dataLast) goto L107;
                lastByte = *bitPosition;
                bitPosition = &bitPosition[1];
                if (lastByte == 0xFF) bitPosition = &bitPosition[1];
                bitBuffer = 0x1000000 | lastByte << 0x19;
                v33 = lastByte >> 7 & 1;
                v34 = bitBuffer;
            }
            s32 acNegativeOffset = v33 == 0 ? lsl(1, acBitNum) - 1 : 0;
            s32 acBits = 1 - ((v33 != 0) ^ 1);
            for (;;) {
                acBitNum--;
                if (acBitNum + 1 <= 1) break;
                s32 v37 = (u32)bitBuffer >> 0x1F & 1;
                bitBuffer <<= 1;
                s32 v38 = bitBuffer;
                if (v38 != 0) {
                    acBits = acBits * 2 + (v37 != 0);
                } else {
                    if (bitPosition >= dataLast) goto L107;
                    lastByte = *bitPosition;
                    bitPosition = &bitPosition[1];
                    if (lastByte == 0xFF) bitPosition = &bitPosition[1];
                    bitBuffer = 0x1000000 | lastByte << 0x19;
                    acBits = acBits * 2 + ((lastByte >> 7 & 1) != 0);
                }
            }
            ac = acBits - acNegativeOffset;
        }
        *coef = ac;
        coef = &coef[1];
        if (coef < coefEnd) continue;
    LFB:;
        mBitPosition = bitPosition;
        mBits = bitBuffer;
        mLastByte = lastByte;
        return;
    }
    if (((s32)coef & 2) != 0) {
        *coef = runSize;
        coef = &coef[1];
    }
    for (;;) {
        if (coef >= coefEnd) goto LFB;
        field<s32>(coef, 0x0) = runSize;
        coef = &coef[2];
    }
L103:;
    error = -0x5D;
    goto L111;
L105:;
    error = -0x5E;
    goto L111;
L10B:;
    error = -0x72;
    goto L111;
L109:;
    error = -0x71;
    goto L111;
L10F:;
    error = -0x78;
    goto L111;
L107:;
    error = -0x5F;
    goto L111;
L101:;
    error = -0x5C;
L111:;
    if (mError == cJpegError_None) mError = (JpegError)error;
}

void nn::jpeg::JpegDecoder::transformBlock(u8* output, s32 quantTableStart)
{
    s32 v130;
    s32 v131;
    s32 v135;
    s32 position;
    u8* end;
    s32 v = field<s32>(this, 0x228);
    s32 v2 = field<s32>(this, 0x210);
    s32 v3 = field<s32>(this, 0x204);
    s32 v4 = field<s32>(this, 0x244);
    s32 v5 = field<s32>(this, 0x214);
    s32 v6 = field<s32>(this, 0x200);
    s32 v7 = field<s32>(this, 0x22C);
    s32 v8 = field<s32>(this, 0x208);
    s32 v9 = field<s32>(this, 0x248);
    s32 v10 = field<s32>(this, 0x224);
    field<s32>(this, 0x280) = (u16)v | v2 & (-0x10000);
    field<s32>(this, 0x284) = (u16)v3 | v4 & (-0x10000);
    field<s32>(this, 0x288) = (u16)v6 | v5 << 16 & (-0x10000);
    field<s32>(this, 0x28C) = v & (-0x10000) | (u16)(v3 >> 16);
    s32 v11 = field<s32>(this, 0x260);
    s32 v12 = field<s32>(this, 0x218);
    s32 v13 = ror(field<s32>(this, 0x240), 16);
    s32 v14 = ror(field<s32>(this, 0x20C), 16);
    field<s32>(this, 0x290) = (u16)v7 | v5 & (-0x10000);
    field<s32>(this, 0x294) = (u16)v8 | v9 << 16 & (-0x10000);
    field<s32>(this, 0x298) = v10 & (-0x10000) | (u16)(v6 >> 16);
    field<s32>(this, 0x29C) = (u16)v2 | v4 << 16 & (-0x10000);
    s32 v15 = field<s32>(this, 0x230);
    s32 v16 = field<s32>(this, 0x24C);
    s32 v17 = field<s32>(this, 0x220);
    s32 v18 = field<s32>(this, 0x25C);
    field<s32>(this, 0x2A0) = (u16)v13 | v10 << 16 & (-0x10000);
    field<s32>(this, 0x2A4) = (u16)v14 | v11 << 16 & (-0x10000);
    field<s32>(this, 0x2A8) = v7 & (-0x10000) | (u16)(v8 >> 16);
    field<s32>(this, 0x2AC) = (u16)v12 | v9 & (-0x10000);
    s32 v19 = field<s32>(this, 0x23C);
    s32 v20 = field<s32>(this, 0x270);
    s32 v21 = field<s32>(this, 0x21C);
    s32 v22 = ror(field<s32>(this, 0x264), 16);
    field<s32>(this, 0x2B0) = (u16)v16 | v15 << 16 & (-0x10000);
    field<s32>(this, 0x2B4) = v11 & (-0x10000) | (u16)(v12 >> 16);
    field<s32>(this, 0x2B8) = v13 & (-0x10000) | (u16)(v14 >> 16);
    field<s32>(this, 0x2BC) = v18 & (-0x10000) | (u16)(v17 >> 16);
    s32 v23 = field<s32>(this, 0x250);
    s32 v24 = field<s32>(this, 0x234);
    s32 v25 = field<s32>(this, 0x274);
    s32 v26 = field<s32>(this, 0x258);
    field<s32>(this, 0x2C0) = (u16)v18 | v19 & (-0x10000);
    field<s32>(this, 0x2C4) = (u16)v17 | v20 & (-0x10000);
    field<s32>(this, 0x2C8) = (u16)v21 | v16 & (-0x10000);
    field<s32>(this, 0x2CC) = v22 & (-0x10000) | (u16)(v15 >> 16);
    s32 v27 = field<s32>(this, 0x238);
    s32 v28 = ror(field<s32>(this, 0x26C), 16);
    s32 v29 = ror(field<s32>(this, 0x27C), 16);
    s32 v30 = ror(field<s32>(this, 0x268), 16);
    field<s32>(this, 0x2D0) = (u16)v22 | v23 << 16 & (-0x10000);
    field<s32>(this, 0x2D4) = (u16)v24 | v25 << 16 & (-0x10000);
    field<s32>(this, 0x2D8) = v26 & (-0x10000) | (u16)(v21 >> 16);
    field<s32>(this, 0x2DC) = (u16)v19 | v20 << 16 & (-0x10000);
    s32 v31 = field<s32>(this, 0x278);
    s32 v32 = field<s32>(this, 0x254);
    field<s32>(this, 0x2E0) = (u16)v28 | v26 << 16 & (-0x10000);
    field<s32>(this, 0x2E4) = v29 & (-0x10000) | (u16)(v27 >> 16);
    field<s32>(this, 0x2E8) = v30 & (-0x10000) | (u16)(v24 >> 16);
    field<s32>(this, 0x2EC) = v25 & (-0x10000) | (u16)(v23 >> 16);
    field<s32>(this, 0x2F0) = (u16)v31 | v30 << 16 & (-0x10000);
    field<s32>(this, 0x2F4) = (u16)v32 | v29 << 16 & (-0x10000);
    field<s32>(this, 0x2F8) = (u16)v27 | v28 & (-0x10000);
    field<s32>(this, 0x2FC) = v31 & (-0x10000) | (u16)(v32 >> 16);
    s32 workRow = (s32)((u8*)this + 0x300);
    s32 coefRow = workRow - 128;
    s16* quantTable = &mQuantTables[0][quantTableStart];
    s32 factors = 0x1D9FD63;
    for (;;) {
        s32 v36 = field<s32>(coefRow, 0x0);
        s32 v37 = field<s32>(coefRow, 0x4);
        s32 v38 = field<s32>(coefRow, 0x8);
        s32 v39 = field<s32>(coefRow, 0xC);
        coefRow += 16;
        s32 v40 = field<s32>(quantTable, 0x0);
        s32 v41 = field<s32>(quantTable, 0x4);
        s32 v42 = field<s32>(quantTable, 0x8);
        s32 v43 = field<s32>(quantTable, 0xC);
        quantTable = &quantTable[8];
        if ((s32)(v36 | v37 | v39 | (u32)v38 >> 16) == 0) {
            s32 v44 = (s16)v38 * (s16)v42;
            s32 v45 = (u16)v44 | v44 << 16 & (-0x10000);
            field<s32>(workRow, 0x0) = v45;
            field<s32>(workRow, 0x4) = v45;
            field<s32>(workRow, 0x8) = v45;
            field<s32>(workRow, 0xC) = v45;
            workRow += 16;
            position = workRow;
            end = &mCb[0];
            if ((u32)position >= (u32)(s32)end) break;
        } else {
            s32 v47 = (s16)v36 * (s16)v40 + (v36 >> 16) * (v40 >> 16);
            s32 v48 = (s16)v36 * (s16)v40 - (v36 >> 16) * (v40 >> 16);
            s32 v49 = (s16)v39 * (s16)v43 + (v39 >> 16) * (v43 >> 16);
            s32 v50 = (s16)v38 * (s16)v42 - (v38 >> 16) * (v42 >> 16);
            s32 v51 = (s16)v38 * (s16)v42 + (v38 >> 16) * (v42 >> 16);
            s32 v52 = (s16)v37 * (s16)v41 - (v37 >> 16) * (v41 >> 16);
            s32 v53 = (s16)v37 * (s16)v41 + (v37 >> 16) * (v41 >> 16);
            s32 v54 = ((s16)((s16)v39 * (s16)v43 - (v39 >> 16) * (v43 >> 16)) * (s16)0x115016A >> 8) - v49;
            s32 v55 = (s16)(v48 + v52) * (factors >> 16);
            s32 v56 = ((s16)v48 * (s16)factors >> 8) - (v53 + v47) + (v55 >> 8);
            s32 v57 = ((s16)(v53 - v47) * (s16)0x115016A >> 8) - v56;
            s32 v58 = (u16)(v51 + v49) | (v50 + v54) * 0x10000 & (-0x10000);
            s32 v59 = (u16)(v53 + v47) | v56 << 16 & (-0x10000);
            s32 v60 = ssub16(v58, v59);
            s32 v61 = sadd16(v58, v59);
            s32 v62 = (u16)(v57 + ((s16)v52 * (0x115016A >> 16) >> 8) - (v55 >> 8)) | (v50 - v54) * 0x10000 & (-0x10000);
            s32 v63 = (u16)v57 | (v51 - v49) * 0x10000 & (-0x10000);
            s32 v64 = ssax(v63, v62);
            s32 v65 = ssax(v62, v63);
            field<s32>(workRow, 0x0) = v61;
            field<s32>(workRow, 0x4) = v64;
            field<s32>(workRow, 0x8) = v65;
            field<s32>(workRow, 0xC) = ror(v60, 16);
            workRow += 16;
            position = workRow;
            end = &mCb[0];
            if ((u32)position >= (u32)(s32)end) break;
        }
    }
    s32 workColumnEnd = workRow - 0x70;
    s32 v67 = workColumnEnd;
    s32 workColumn = workRow - 128;
    u8* outputRow = output;
    for (;;) {
        s32 v69 = field<s32>(workColumn, 0x10);
        s32 v70 = field<s32>(workColumn, 0x20);
        s32 v71 = field<s32>(workColumn, 0x30);
        s32 v72 = field<s32>(workColumn, 0x40);
        s32 v73 = field<s32>(workColumn, 0x50);
        s32 v74 = field<s32>(workColumn, 0x60);
        s32 v75 = field<s32>(workColumn, 0x70);
        s32 otherCoefs = v69 | v70 | v71 | v72 | v73 | v74 | v75;
        if (otherCoefs == 0) {
            s32 v77 = field<s32>(workColumn, 0x0);
            workColumn += 4;
            s32 v78 = ssat16<14>(v77);
            s32 v79 = 0xFF00FF & (u32)v78 >> 6;
            s32 v80 = v79 ^ (0xFF00FF ^ ror(0xFF00FF, 1)) ^ v79 << 8;
            position = workColumn;
            end = (u8*)workColumnEnd;
            s32 v81 = v80 & (-0x10000) | (u16)(v80 >> 16);
            s32 v82 = (u16)v80 | v80 << 16 & (-0x10000);
            field<s32>(outputRow, 0x0) = v82;
            field<s32>(outputRow, 0x4) = v82;
            field<s32>(outputRow, 0x8) = v81;
            field<s32>(outputRow, 0xC) = v81;
            outputRow = &outputRow[16];
            if ((u32)position >= (u32)(s32)end) break;
        } else {
            s32 v83 = (u32)otherCoefs >> 16 & 1;
            s32 v84 = otherCoefs << 16;
            if (v84 != 0) {
                v83 = (u32)otherCoefs >> 0xF & 1;
                v84 = (u32)otherCoefs >> 16;
            }
            s32 v85 = field<s32>(workColumn, 0x0);
            workColumn += 4;
            if (v84 != 0) {
                s32 v86 = qadd16(v73, v71);
                s32 v87 = qadd16(v69, v75);
                s32 v88 = qsub16(v73, v71);
                s32 v89 = qsub16(v69, v75);
                s32 v90 = qadd16(v87, v86);
                s32 v91 = qsub16(v87, v86);
                s32 v92 = qsub16(v70, v74);
                s32 v93 = qadd16(v70, v74);
                s32 v94 = qadd16(v85, v72);
                s32 v95 = qsub16(v85, v72);
                s32 v96 = qadd16(v88, v89);
                s32 v97 = qsub16((u16)((s16)v92 * (s16)0x115016A >> 8) | (v92 >> 16) * (s16)0x115016A << 8 & (-0x10000), v93);
                s32 v98 = (u16)((s16)v96 * (factors >> 16) >> 8) | (v96 >> 16) * (factors >> 16) << 8 & (-0x10000);
                s32 v99 = (u16)((s16)v88 * (s16)factors >> 8) | (v88 >> 16) * (s16)factors << 8 & (-0x10000);
                factors = 0x1D9FD63;
                s32 v100 = qadd16(v99, v98);
                s32 v101 = qsub16((u16)((s16)v89 * (0x115016A >> 16) >> 8) | (v89 >> 16) * (0x115016A >> 16) << 8 & (-0x10000), v98);
                s32 v102 = qsub16(v100, v90);
                s32 v103 = qadd16(v94, v93);
                s32 v104 = qsub16(v94, v93);
                s32 v105 = qsub16((u16)((s16)v91 * (s16)0x115016A >> 8) | (v91 >> 16) * (s16)0x115016A << 8 & (-0x10000), v102);
                s32 v106 = qadd16(v95, v97);
                s32 v107 = qsub16(v95, v97);
                s32 v108 = qadd16(v101, v105);
                s32 v109 = qadd16(v103, v90);
                s32 v110 = qsub16(v103, v90);
                s32 v111 = qadd16(v106, v102);
                s32 v112 = qsub16(v106, v102);
                s32 v113 = qadd16(v107, v105);
                s32 v114 = qsub16(v107, v105);
                s32 v115 = qadd16(v104, v108);
                s32 v116 = qsub16(v104, v108);
                s32 v117 = ssat16<14>(v109);
                s32 v118 = ssat16<14>(v110);
                s32 v119 = ssat16<14>(v111);
                s32 v120 = ssat16<14>(v112);
                s32 v121 = ssat16<14>(v113);
                s32 v122 = ssat16<14>(v114);
                s32 v123 = ssat16<14>(v115);
                s32 v124 = ssat16<14>(v116);
                s32 v125 = 0xFF00FF ^ ror(0xFF00FF, 1);
                s32 v126 = 0xFF00FF & (u32)v117 >> 6 | (0xFF00FF & (u32)v119 >> 6) << 8;
                s32 v127 = 0xFF00FF & (u32)v121 >> 6 | (0xFF00FF & (u32)v124 >> 6) << 8;
                s32 v128 = 0xFF00FF & (u32)v123 >> 6 | (0xFF00FF & (u32)v122 >> 6) << 8;
                s32 v129 = 0xFF00FF & (u32)v120 >> 6 | (0xFF00FF & (u32)v118 >> 6) << 8;
                workColumnEnd = v67;
                position = workColumn;
                end = (u8*)workColumnEnd;
                field<s32>(outputRow, 0x0) = ((u16)v126 | v127 << 16 & (-0x10000)) ^ v125;
                field<s32>(outputRow, 0x4) = ((u16)v128 | v129 << 16 & (-0x10000)) ^ v125;
                field<s32>(outputRow, 0x8) = (v127 & (-0x10000) | (u16)(v126 >> 16)) ^ v125;
                field<s32>(outputRow, 0xC) = (v129 & (-0x10000) | (u16)(v128 >> 16)) ^ v125;
                outputRow = &outputRow[16];
                if ((u32)position >= (u32)(s32)end) break;
            } else {
                if (otherCoefs << 16 == 0) {
                    v130 = v70 & (-0x10000) | (u16)(v74 >> 16);
                    v131 = v85 & (-0x10000) | (u16)(v72 >> 16);
                    v85 <<= 16;
                } else {
                    v130 = (u16)v74 | v70 << 16 & (-0x10000);
                    v131 = (u16)v72 | v85 << 16 & (-0x10000);
                }
                s32 v132 = qsax(v130, v130);
                s32 v133 = qsax(v131, v131);
                s32 v134 = usat<8>(v85 + 0x20000000 >> 0x16);
                if (otherCoefs << 16 == 0) v73 = v73 & (-0x10000) | (u16)(v71 >> 16);
                if (otherCoefs << 16 != 0) {
                    v73 = (u16)v71 | v73 << 16 & (-0x10000);
                    v135 = (u16)v75 | v69 << 16 & (-0x10000);
                } else {
                    v135 = v69 & (-0x10000) | (u16)(v75 >> 16);
                }
                s32 v136 = v134 | v134 << 8;
                s32 v137 = v136 | v136 << 16;
                s32 v138 = qsub16(ssat<16>((v132 >> 16) * (s16)0x115016A >> 8), v132);
                if (otherCoefs << 16 == 0) {
                    field<s32>(outputRow, 0x0) = v137;
                    field<s32>(outputRow, 0x4) = v137;
                    outputRow = &outputRow[8];
                }
                s32 v139 = (u16)v138 | v132 << 16 & (-0x10000);
                s32 v140 = qsax(v73, v73);
                s32 v141 = qsax(v135, v135);
                s32 v142 = qasx(v133, v139);
                s32 v143 = qsax(v133, v139);
                s32 v144 = qadd16(v141, v140);
                s32 v145 = qsub16(v141, v140);
                s32 v146 = (v144 >> 16) * (factors >> 16);
                s32 v147 = qsub16(((v140 >> 16) * (s16)factors >> 8) + (v146 >> 8), v144);
                s32 v148 = qsub16((s16)v145 * (s16)0x115016A >> 8, v147);
                s32 v149 = qadd16(((v141 >> 16) * (0x115016A >> 16) >> 8) - (v146 >> 8), v148);
                s32 v150 = (u16)v144 | v148 << 16 & (-0x10000);
                s32 v151 = qadd16(v143, v150);
                s32 v152 = (u16)v147 | v149 << 16 & (-0x10000);
                s32 v153 = qsub16(v143, v150);
                s32 v154 = qasx(v142, v152);
                s32 v155 = qsax(v142, v152);
                s32 v156 = ssat16<14>(v151);
                s32 v157 = ssat16<14>(v153);
                s32 v158 = ssat16<14>(v154);
                s32 v159 = ssat16<14>(v155);
                s32 v160 = 0xFF00FF ^ ror(0xFF00FF, 1);
                field<s32>(outputRow, 0x0) = (0xFF00FF & (u32)v156 >> 6 | ror(0xFF00FF & (u32)v158 >> 6, 8)) ^ v160;
                field<s32>(outputRow, 0x4) = (0xFF00FF & (u32)v159 >> 6 | ror(0xFF00FF & (u32)v157 >> 6, 8)) ^ v160;
                outputRow = &outputRow[8];
                if (otherCoefs << 16 != 0) {
                    field<s32>(outputRow, 0x0) = v137;
                    field<s32>(outputRow, 0x4) = v137;
                    outputRow = &outputRow[8];
                }
                position = workColumn;
                end = (u8*)workColumnEnd;
                if ((u32)position >= (u32)(s32)end) break;
            }
        }
    }
}

// The counter holds a marker bit for the rows in its low bits; adding to its top bits overflows at the end of a row.
void nn::jpeg::JpegDecoder::writeYuyvMcu444(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[0];
    u8* output = &mOutput[rowSize * y + x * 2];
    u8* chroma = &mCb[0];
    s32 counter = 128;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[2];
        counter += 0x40000000;
        field<s32>(output, 0x0) = chroma[126] | ((u16)cb | cr << 16 & (-0x10000)) << 8 | chroma[127] << 16;
        output = &output[4];
        if ((u32)(counter) < (u32)0x40000000) {
            s32 v2 = counter & 1;
            counter = (u32)counter >> 1;
            if (counter == 0) break;
            output = &output[rowSize - 16];
        }
    }
}

void nn::jpeg::JpegDecoder::writeYuyvMcu422(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[0];
    u8* output = &mOutput[rowSize * y + x * 2];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 0x810080;
    for (;;) {
        u8 cr = chroma[64];
        u8 p32 = *luma;
        luma = &luma[2];
        u8 cb = *chroma;
        chroma = &chroma[1];
        u8 p33 = luma[-1];
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v3 = counter;
        if (v3 < 0) luma = &luma[56];
        field<s32>(output, 0x0) = p32 | cr << 0x18 | cb << 8 | p33 << 16;
        output = &output[4];
        if (isRowEnd != 0) {
            s32 v4 = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x810000;
            luma = &luma[-64];
            output = &output[rowSize - 32];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeYuyvMcu440(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[0];
    u8* output = &mOutput[rowSize * y + x * 2];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 128;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[2];
        u16 v2 = field<u16>(luma, 0x8);
        u16 v3 = field<u16>(luma, 0x0);
        luma = &luma[2];
        counter += 0x40000000;
        s32 v4 = cr << 0x18 | cb << 8;
        s32 v5 = add16(v4, uxtb16(v2 | v2 << 8));
        field<s32>(output, rowSize) = v5;
        s32 v6 = add16(v4, uxtb16(v3 | v3 << 8));
        field<s32>(output, 0x0) = v6;
        output = &output[4];
        if ((u32)(counter) < (u32)0x40000000) {
            s32 v7 = counter & 1;
            counter = (u32)counter >> 1;
            luma = &luma[8];
            output = &output[rowSize * 2 - 16];
            if (counter == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeYuyvMcu420(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[0];
    u8* output = &mOutput[rowSize * y + x * 2];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 0x210088;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v3 = counter;
        if (v3 < 0) luma = &luma[56];
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        u8 p32 = luma[9];
        u8 p33 = luma[1];
        u8 p34 = luma[8];
        u8 p35 = *luma;
        luma = &luma[2];
        field<s32>(output, rowSize) = p34 | (cbCr | p32 << 8) << 8;
        field<s32>(output, 0x0) = p35 | (cbCr | p33 << 8) << 8;
        output = &output[4];
        if (isRowEnd != 0) {
            s32 isBlockEnd = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-56];
            if (isBlockEnd != 0) luma = &luma[64];
            output = &output[rowSize * 2 - 32];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565Mcu444(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[0];
    u8* output = &mOutput[rowSize * y + x * 2];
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
        s32 channelMask = (s32)data_003F003F;
        counter += 0x40000000;
        s32 chromaPairs = cbPair | crPair << 16;
        u16 v11 = field<u16>(chroma, 0x7E);
        s32 v12 = uxtb16(chromaPairs);
        s32 v13 = uxtb16((u32)chromaPairs >> 8);
        s32 v14 = uxtb16(v11 | v11 << 8);
        s32 v15 = qadd16((u16)((s16)v12 * (s16)greenFactors + (v12 >> 16) * (greenFactors >> 16) + greenOffset >> 0xF) | ((s16)v13 * (s16)greenFactors + (v13 >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000), v14);
        s32 v16 = qadd16((u16)((v12 >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE) | ((v13 >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000), v14);
        s32 v17 = qadd16((u16)((s16)v12 * (s16)redBlueFactors + blueOffset >> 0xE) | ((s16)v13 * (s16)redBlueFactors + blueOffset) * 4 & (-0x10000), v14);
        s32 v18 = usat16<8>(v15);
        s32 v19 = usat16<8>(v16);
        s32 v20 = usat16<8>(v17);
        field<s32>(output, 0x0) = channelMask & (u32)v20 >> 3 | (channelMask & (u32)v18 >> 2) << 5 | (channelMask & (u32)v19 >> 3) << 0xB;
        output = &output[4];
        if ((u32)(counter) < (u32)0x40000000) {
            s32 v21 = counter & 1;
            counter = (u32)counter >> 1;
            if (counter == 0) break;
            output = &output[rowSize - 16];
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565Mcu422(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[0];
    u8* output = &mOutput[rowSize * y + x * 2];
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
        s32 channelMask = (s32)data_003F003F;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v9 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v9 < 0) luma = &luma[56];
        u8 p32 = luma[1];
        u8 p33 = *luma;
        luma = &luma[2];
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset >> 0xF;
        s32 red = (cbCr >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE;
        s32 blue = (s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE;
        s32 v14 = (u16)p33 | p32 << 16 & (-0x10000);
        s32 v15 = qadd16((u16)green | green << 16 & (-0x10000), v14);
        s32 v16 = qadd16((u16)red | red << 16 & (-0x10000), v14);
        s32 v17 = qadd16((u16)blue | blue << 16 & (-0x10000), v14);
        s32 v18 = usat16<8>(v15);
        s32 v19 = usat16<8>(v16);
        s32 v20 = usat16<8>(v17);
        field<s32>(output, 0x0) = channelMask & (u32)v20 >> 3 | (channelMask & (u32)v18 >> 2) << 5 | (channelMask & (u32)v19 >> 3) << 0xB;
        output = &output[4];
        if (isRowEnd != 0) {
            s32 v21 = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-64];
            output = &output[rowSize - 32];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565Mcu440(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[0];
    u8* output = &mOutput[rowSize * y + x * 2];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 counter = 128;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 redBlueFactors = 0x59BB7169;
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 channelMask = (s32)data_003F003F;
        counter += 0x20000000;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        u8 p32 = *luma;
        luma = &luma[1];
        s32 red = (cbCr >> 16) * (redBlueFactors >> 16) + (s32)(s32)0xFFD34280 >> 0xE;
        s32 blue = (s16)cbCr * (s16)redBlueFactors + (s32)(s32)0xFFC76B80 >> 0xE;
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + 0x43FB00 >> 0xF;
        s32 v9 = luma[7] | p32 << 16 & (-0x10000);
        s32 v10 = qadd16((u16)red | red << 16 & (-0x10000), v9);
        s32 v11 = qadd16((u16)blue | blue << 16 & (-0x10000), v9);
        s32 v12 = qadd16((u16)green | green << 16 & (-0x10000), v9);
        s32 v13 = usat16<8>(v10);
        s32 v14 = usat16<8>(v11);
        s32 v15 = usat16<8>(v12);
        s32 v16 = channelMask & (u32)v14 >> 3 | (channelMask & (u32)v13 >> 3) << 0xB | (channelMask & (u32)v15 >> 2) << 5;
        field<u16>(output, rowSize) = v16;
        field<u16>(output, 0x0) = (u32)v16 >> 16;
        output = &output[2];
        if ((u32)(counter) < (u32)0x20000000) {
            s32 v17 = counter & 1;
            counter = (u32)counter >> 1;
            luma = &luma[8];
            output = &output[rowSize * 2 - 16];
            if (counter == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565Mcu420(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[0];
    u8* output = &mOutput[rowSize * y + x * 2];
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
        s32 channelMask = (s32)data_003F003F;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v9 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v9 < 0) luma = &luma[56];
        s32 v11 = luma[8] | luma[9] << 16 & (-0x10000);
        u8 p32 = luma[1];
        u8 p33 = *luma;
        luma = &luma[2];
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset >> 0xF;
        s32 red = (cbCr >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE;
        s32 blue = (s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE;
        s32 v15 = (u16)green | green << 16 & (-0x10000);
        s32 v16 = (u16)red | red << 16 & (-0x10000);
        s32 v17 = (u16)blue | blue << 16 & (-0x10000);
        s32 v18 = (u16)p33 | p32 << 16 & (-0x10000);
        s32 v19 = qadd16(v16, v11);
        s32 v20 = qadd16(v15, v11);
        s32 v21 = usat16<8>(v19);
        s32 v22 = usat16<8>(v20);
        s32 v23 = qadd16(v16, v18);
        s32 v24 = qadd16(v15, v18);
        s32 v25 = qadd16(v17, v11);
        s32 v26 = qadd16(v17, v18);
        s32 v27 = usat16<8>(v23);
        s32 v28 = usat16<8>(v24);
        s32 v29 = usat16<8>(v25);
        s32 v30 = usat16<8>(v26);
        field<s32>(output, rowSize) = channelMask & (u32)v29 >> 3 | (channelMask & (u32)v22 >> 2 | (channelMask & (u32)v21 >> 3) << 6) << 5;
        field<s32>(output, 0x0) = channelMask & (u32)v30 >> 3 | (channelMask & (u32)v28 >> 2 | (channelMask & (u32)v27 >> 3) << 6) << 5;
        output = &output[4];
        if (isRowEnd != 0) {
            s32 isBlockEnd = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-56];
            if (isBlockEnd != 0) luma = &luma[64];
            output = &output[rowSize * 2 - 32];
            if (rowsLeft == 0) break;
        }
    }
}

// Writes in blocks of 8 by 8 pixels, the way textures are stored; the table gives the place of each pixel in a block.
void nn::jpeg::JpegDecoder::writeRgb565BlockMcu444(s32 x, s32 y)
{
    u8* output = &mOutput[mRowSizes[0] * y + x * 16];
    u8* chroma = &mCb[0];
    s32 pixelOffsets = 0x2345E4;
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
        s32 channelMask = (s32)data_003F003F;
        counter += 0x40000000;
        s32 chromaPairs = cbPair | crPair << 16;
        s32 v11 = uxtb16(chromaPairs);
        s32 v12 = uxtb16((u32)chromaPairs >> 8);
        u16 v13 = field<u16>(chroma, 0x7E);
        s32 v14 = uxtb16(v13 | v13 << 8);
        s32 v15 = qadd16((u16)((s16)v11 * (s16)greenFactors + (v11 >> 16) * (greenFactors >> 16) + greenOffset >> 0xF) | ((s16)v12 * (s16)greenFactors + (v12 >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000), v14);
        s32 v16 = qadd16((u16)((v11 >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE) | ((v12 >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000), v14);
        s32 v17 = qadd16((u16)((s16)v11 * (s16)redBlueFactors + blueOffset >> 0xE) | ((s16)v12 * (s16)redBlueFactors + blueOffset) * 4 & (-0x10000), v14);
        u8 pixelOffset = field<u8>(pixelOffsets, 0x0);
        pixelOffsets++;
        s32 v19 = usat16<8>(v15);
        s32 v20 = usat16<8>(v16);
        s32 v21 = usat16<8>(v17);
        field<s32>(output, pixelOffset) = channelMask & (u32)v21 >> 3 | (channelMask & (u32)v19 >> 2) << 5 | (channelMask & (u32)v20 >> 3) << 0xB;
        if ((u32)(counter) < (u32)0x40000000) {
            s32 v22 = counter & 1;
            counter = (u32)counter >> 1;
            if (counter == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565BlockMcu422(s32 x, s32 y)
{
    u8* output = &mOutput[mRowSizes[0] * y + x * 16];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    s32 pixelOffsets = 0x2346D8;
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
        s32 channelMask = (s32)data_003F003F;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v9 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v9 < 0) luma = &luma[56];
        u8 p32 = luma[1];
        u8 p33 = *luma;
        luma = &luma[2];
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset >> 0xF;
        s32 red = (cbCr >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE;
        s32 blue = (s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE;
        s32 v14 = (u16)p33 | p32 << 16 & (-0x10000);
        u8 pixelOffset = field<u8>(pixelOffsets, 0x0);
        pixelOffsets++;
        s32 v16 = qadd16((u16)green | green << 16 & (-0x10000), v14);
        s32 v17 = qadd16((u16)red | red << 16 & (-0x10000), v14);
        s32 v18 = qadd16((u16)blue | blue << 16 & (-0x10000), v14);
        s32 v19 = usat16<8>(v16);
        s32 v20 = usat16<8>(v17);
        s32 v21 = usat16<8>(v18);
        field<s32>(output, pixelOffset) = channelMask & (u32)v21 >> 3 | (channelMask & (u32)v19 >> 2) << 5 | (channelMask & (u32)v20 >> 3) << 0xB;
        if (isRowEnd != 0) {
            s32 v22 = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-64];
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565BlockMcu440(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[0];
    u8* output = &mOutput[rowSize * y + x * 16];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    u8* lowerOutput = &output[rowSize * 8];
    s32 pixelOffsets = 0x2347FC;
    s32 counter = 0x88;
    for (;;) {
        u8 cr = chroma[64];
        u8 cb = *chroma;
        chroma = &chroma[1];
        s32 redBlueFactors = 0x59BB7169;
        s32 greenFactors = (s32)(s32)0xA497D3F3;
        s32 channelMask = (s32)data_003F003F;
        counter += 0x20000000;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        u8 p32 = luma[8];
        u8 p33 = *luma;
        luma = &luma[1];
        s32 red = (cbCr >> 16) * (redBlueFactors >> 16) + (s32)(s32)0xFFD34280 >> 0xE;
        s32 blue = (s16)cbCr * (s16)redBlueFactors + (s32)(s32)0xFFC76B80 >> 0xE;
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + 0x43FB00 >> 0xF;
        s32 v9 = (u16)p33 | p32 << 16 & (-0x10000);
        s32 v10 = qadd16((u16)red | red << 16 & (-0x10000), v9);
        s32 v11 = qadd16((u16)blue | blue << 16 & (-0x10000), v9);
        s32 v12 = qadd16((u16)green | green << 16 & (-0x10000), v9);
        u8 pixelOffset = field<u8>(pixelOffsets, 0x0);
        pixelOffsets++;
        s32 v14 = usat16<8>(v10);
        s32 v15 = usat16<8>(v11);
        s32 v16 = usat16<8>(v12);
        s32 v17 = channelMask & (u32)v15 >> 3 | (channelMask & (u32)v14 >> 3) << 0xB | (channelMask & (u32)v16 >> 2) << 5;
        field<u16>(output, pixelOffset) = v17;
        field<u16>(output, pixelOffset + 0x4) = (u32)v17 >> 16;
        if ((u32)(counter) < (u32)0x20000000) {
            s32 isBlockEnd = counter & 1;
            counter = (u32)counter >> 1;
            s32 v19 = counter;
            luma = &luma[8];
            if (isBlockEnd != 0) {
                output = lowerOutput;
                pixelOffsets = 0x2347FC;
            }
            if (v19 == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565BlockMcu420(s32 x, s32 y)
{
    s32 rowSize = mRowSizes[0];
    u8* output = &mOutput[rowSize * y + x * 16];
    u8* chroma = &mCb[0];
    u8* luma = mLuma[0];
    u8* lowerOutput = &output[rowSize * 8];
    s32 pixelOffsets = 0x23493C;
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
        s32 channelMask = (s32)data_003F003F;
        s32 isRowEnd = (u32)counter >> 0x1E & 1;
        counter <<= 2;
        s32 v9 = counter;
        s32 cbCr = (u16)cb | cr << 16 & (-0x10000);
        if (v9 < 0) luma = &luma[56];
        s32 v11 = luma[8] | luma[9] << 16 & (-0x10000);
        u8 p32 = luma[1];
        u8 p33 = *luma;
        luma = &luma[2];
        s32 green = (s16)cbCr * (s16)greenFactors + (cbCr >> 16) * (greenFactors >> 16) + greenOffset >> 0xF;
        s32 red = (cbCr >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE;
        s32 blue = (s16)cbCr * (s16)redBlueFactors + blueOffset >> 0xE;
        s32 v15 = (u16)green | green << 16 & (-0x10000);
        s32 v16 = (u16)red | red << 16 & (-0x10000);
        s32 v17 = (u16)blue | blue << 16 & (-0x10000);
        s32 v18 = (u16)p33 | p32 << 16 & (-0x10000);
        s32 v19 = qadd16(v15, v11);
        s32 v20 = qadd16(v16, v11);
        s32 v21 = usat16<8>(v19);
        s32 v22 = usat16<8>(v20);
        s32 v23 = qadd16(v15, v18);
        s32 v24 = qadd16(v16, v18);
        s32 v25 = qadd16(v17, v11);
        s32 v26 = qadd16(v17, v18);
        s32 v27 = usat16<8>(v23);
        s32 v28 = usat16<8>(v24);
        s32 v29 = usat16<8>(v25);
        s32 v30 = usat16<8>(v26);
        u8 pixelOffset = field<u8>(pixelOffsets, 0x0);
        pixelOffsets++;
        field<s32>(output, pixelOffset) = channelMask & (u32)v30 >> 3 | (channelMask & (u32)v27 >> 2 | (channelMask & (u32)v28 >> 3) << 6) << 5;
        field<s32>(output, pixelOffset + 0x4) = channelMask & (u32)v29 >> 3 | (channelMask & (u32)v21 >> 2 | (channelMask & (u32)v22 >> 3) << 6) << 5;
        if (isRowEnd != 0) {
            s32 isBlockEnd = (u32)counter >> 16 & 1;
            s32 rowsLeft = (u32)counter >> 0x11;
            counter = (u32)counter >> 0x11 | 0x210000;
            luma = &luma[-56];
            if (isBlockEnd != 0) {
                output = lowerOutput;
                luma = &luma[64];
                pixelOffsets = 0x23493C;
            }
            if (rowsLeft == 0) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb888Mcu444(s32 x, s32 y)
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
        s32 v14 = qadd16(((s16)v11 * (s16)greenFactors + (v11 >> 16) * (greenFactors >> 16) + greenOffset) * 2 & (-0x10000) | (u16)((s16)v12 * (s16)redBlueFactors + blueOffset >> 0xE), v13);
        s32 v15 = qadd16(((v11 >> 16) * (redBlueFactors >> 16) + redOffset) * 4 & (-0x10000) | (u16)((s16)v12 * (s16)greenFactors + (v12 >> 16) * (greenFactors >> 16) + greenOffset >> 0xF), v13);
        s32 v16 = qadd16(((s16)v11 * (s16)redBlueFactors + blueOffset) * 4 & (-0x10000) | (u16)((v12 >> 16) * (redBlueFactors >> 16) + redOffset >> 0xE), v13);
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

void nn::jpeg::JpegDecoder::writeRgb888Mcu422(s32 x, s32 y)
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
        s32 v14 = qadd16((u16)blue | green << 16 & (-0x10000), v13);
        s32 v15 = qadd16((u16)green | red << 16 & (-0x10000), v13);
        s32 v16 = qadd16((u16)red | blue << 16 & (-0x10000), v13);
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

void nn::jpeg::JpegDecoder::writeRgb888Mcu440(s32 x, s32 y)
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
        s32 v8 = (u16)((cbCr >> 16) * (redBlueFactors >> 16) + (s32)(s32)0xFFD34280 >> 0xE) | (s16)cbCr * (s16)redBlueFactors + (s32)(s32)0xFFC76B80 >> 0xE << 16 & (-0x10000);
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
