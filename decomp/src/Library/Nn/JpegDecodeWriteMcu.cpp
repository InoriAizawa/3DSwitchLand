#include "Library/Nn/JpegDecodeWriteMcu.hpp"

#include "Library/Crt/CLocale.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Nn/CommandListCallback.hpp"
#include "Library/Nn/ExifTagId.hpp"
#include "Library/Nn/ExifType.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/JpegExif.hpp"
#include "Library/Nn/JpegWriteMcu.hpp"
#include "Library/Nn/JpegWriteMcuRgb565.hpp"
#include "Library/Nn/SndVoiceImpl.hpp"
#include "Library/PrintfFlag.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

extern u8 sBlock8Rgb565PixelOffsets[64];
extern u8 sBlock8Abgr8888ByteOffsets[64];
extern CLocale sLocale;

void* allocFromHeap(u32 size, sead::Heap* heap, s32 alignment)
{
    sead::Heap* current = heap;
    if (!current) {
        current = sead::Heap::getCurrent();
        if (!current) return current;
    }
    return (void*)vcall<s32>(current, 0x14, size, alignment);
}

s32 nn::srv::registerNotificationHandler(nn::srv::NotificationHandler* handler, u32 notificationId)
{
    handler->mNotificationId = notificationId;
    nn::srv::NotificationHandlerLink* link = handler ? &handler->mLink : (nn::srv::NotificationHandlerLink*)handler;
    nn::srv::NotificationHandlerLink* first = sSrvNotificationHandlers;
    if (first) {
        link->mNext = first;
        first->mPrev->mNext = link;
        link->mPrev = first->mPrev;
        first->mPrev = link;
    } else {
        nn::srv::NotificationHandlerLink* newLink = !handler ? NULL : &handler->mLink;
        handler->mLink.mNext = newLink;
        handler->mLink.mPrev = newLink;
        sSrvNotificationHandlers = !handler ? NULL : &handler->mLink;
    }
    return 0;
}

void nninitSystem()
{
    nn::os::initialize();
}

void nn::os::initialize()
{
    nn::os::initializeAddressArbiter();
    nn::os::initializeMemoryBlockAddressSpace();
    nn::os::initializeSharedMemoryAddressSpace();
    initializeMainThread();
}

CLocale* __rt_locale()
{
    return &sLocale;
}

s32 _printf_longlong_dec(PrintfState* state, s32 conversion, va_list args)
{
    const char* sign = "";
    s32 signLength = 0;
    u64 value = va_arg(args, u64);
    if (conversion != ('u' | 0x80)) {                                    // the highest bit says that the number has 64 bits
        if ((s64)value < 0) {
            value = -value;
            sign = "-";
            signLength = 1;
        } else if (state->mFlags & cPrintfFlag_Plus) {
            sign = "+";
            signLength = 1;
        } else if (state->mFlags & cPrintfFlag_Space) {
            sign = " ";
            signLength = 1;
        }
    }
    s32 count = 0;
    for (; value != 0; value /= 10) state->mBuffer[count++] = '0' + value % 10;
    return _printf_int_common(state, count, sign, signLength);
}

s32 _printf_int_dec(PrintfState* state, s32 conversion, void* args)
{
    u64 value;
    s64 q1;
    s32 prefixLength = 0;
    s32 argument = field<s32>(args, 0x0);
    const char* prefix = "";
    if (conversion == 0x75) {
        value = _printf_truncate_unsigned(argument, state);
    } else {
        value = _printf_truncate_signed(argument, state);
        if (value < 0) {
            value = -value;
            prefix = "-";
        } else {
            u32 flags = state->mFlags;
            if ((s32)(flags & 2) != 0) {
                prefix = "+";
            } else {
                if ((s32)(flags & 4) == 0) goto L19;
                prefix = " ";
            }
        }
        prefixLength = 1;
    }
L19:;
    s32 digitNum = 0;
    while (value != 0) {
        q1 = __rt_udiv10(value);
        value = (s32)q1;
        s32 digit = (s32)(q1 >> 32);
        state->mBuffer[digitNum] = digit + 0x30;
        digitNum++;
    }
    return _printf_int_common(state, digitNum, prefix, prefixLength);
}

s32 _printf_fp(PrintfState* state, s32 conversion, void* args)
{
    return _printf_fp_dec_real(state, conversion, args_at(args));
}

void func_00293608()
{
    nn::svc::ExitProcess();
}

s32 nn::svc::ExitProcess()
{
    s32 v2;
    s32 v = ::svc<0x3, 0x0>(v2);
    return v;
}

void nn::jpeg::JpegDecoder::writeBgr888BlockMcu422Shrunk(s32 x, s32 y)
{
    s32 v10;
    s32 v11;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y) {
        s32 blockOffset = (asr(y, shrinkShift) & ~7) * mStride + ((asr(x, shrinkShift) & ~7) << 3);
        s32 i = 0;
        u8* out = &mOutput[blockOffset * 3];
        do {
            s32 row = 0;
            s32 blockX = x + (i << 3);
            while (y + row < mHeight) {
                s32 outIndex = i * lsr(8, shrinkShift) + ((asr(x, shrinkShift) & 7) + ((asr(y, shrinkShift) & 7) + asr(row, shrinkShift)) * 8);
                s32 lumaIndex = (row + (i << 3)) * 8;
                s32 column = 0;
                while (blockX + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + (column >> 1) + i * 4 + row * 8);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 luma = mLuma[0][lumaIndex];
                    u8 cr = field<u8>(chroma, 0x3C0);
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    out[sBlock8ByteOffsets[outIndex]] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    out[sBlock8ByteOffsets[outIndex] + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    u8 byteOffset = sBlock8ByteOffsets[outIndex];
                    outIndex++;
                    out[byteOffset + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    if (column >= 8) break;
                }
                row += lsl(1, shrinkShift);
                if (row >= 8) break;
            }
            v10 = lsr(8, shrinkShift);
            v11 = 0;
            if (v10 != v11) {
                i++;
                v10 = i;
                v11 = 2;
            }
        } while (v10 < v11);
    }
}

void nn::jpeg::JpegDecoder::writeBgr888BlockMcu420Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    s32 blockOffset = (asr(y, shrinkShift) & ~7) * mStride + ((asr(x, shrinkShift) & ~7) << 3);
    u8* out = &mOutput[blockOffset * 3];
    for (s32 i = 0; i < 2; i++) {
        s32 blockY = y + (i << 3);
        for (s32 j = 0; j < 2; j++) {
            s32 row = 0;
            s32 block = j + (i << 1);
            s32 blockX = x + (j << 3);
            while (blockY + row < mHeight) {
                s32 outIndex = j * lsr(8, shrinkShift) + ((asr(x, shrinkShift) & 7) + (asr(row + (i << 3), shrinkShift) + (asr(y, shrinkShift) & 7)) * 8);
                s32 lumaIndex = (row + (block << 3)) * 8;
                s32 column = 0;
                s32 chromaRow = row >> 1;
                while (blockX + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + (column >> 1) + j * 4 + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 luma = mLuma[0][lumaIndex];
                    u8 cr = field<u8>(chroma, 0x3C0);
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    out[sBlock8ByteOffsets[outIndex]] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    out[sBlock8ByteOffsets[outIndex] + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    u8 byteOffset = sBlock8ByteOffsets[outIndex];
                    outIndex++;
                    out[byteOffset + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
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

void nn::jpeg::JpegDecoder::writeAbgr8888BlockMcu444Clipped(s32 x, s32 y)
{
    s32 row = 0;
    u8* out = &mOutput[mStride * y * 4 + x * 32];
    while (y + row < mHeight) {
        u8 rowOffset = sBlock8Abgr8888ByteOffsets[row * 8];
        s32 index = row << 3;
        s32 i = 0;
        while (x + i < mWidth) {
            u8 luma = mLuma[0][index];
            u8 cb = mCb[index];
            u8 cr = mCr[index];
            out[sBlock8Abgr8888ByteOffsets[i] + rowOffset] = 0xFF;
            index++;
            out[sBlock8Abgr8888ByteOffsets[i] + rowOffset + 1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
            out[sBlock8Abgr8888ByteOffsets[i] + rowOffset + 2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
            u8 columnOffset = sBlock8Abgr8888ByteOffsets[i];
            i++;
            out[columnOffset + rowOffset + 3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
            if (i >= 8) break;
        }
        s32 nextRow = row + 1;
        row++;
        if (nextRow >= 8) break;
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888BlockMcu440Clipped(s32 x, s32 y)
{
    u8* out = &mOutput[mStride * y * 4 + x * 32];
    for (s32 i = 0; i < 2; i++) {
        s32 row = 0;
        s32 blockY = y + (i << 3);
        s32 outRow = i << 3;
        while (blockY + row < mHeight) {
            s32 rowOffset = sBlock8Abgr8888ByteOffsets[row * 8] + (outRow * mStride << 2);
            s32 lumaIndex = (row + (i << 3)) * 8;
            s32 j = 0;
            s32 chromaRow = row >> 1;
            while (x + j < mWidth) {
                s32 chroma = (s32)((u8*)this + j + chromaRow * 8 + i * 32);
                u8 cb = field<u8>(chroma, 0x380);
                u8 luma = mLuma[0][lumaIndex];
                u8 cr = field<u8>(chroma, 0x3C0);
                out[sBlock8Abgr8888ByteOffsets[j] + rowOffset] = 0xFF;
                lumaIndex++;
                out[sBlock8Abgr8888ByteOffsets[j] + rowOffset + 1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                out[sBlock8Abgr8888ByteOffsets[j] + rowOffset + 2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                u8 columnOffset = sBlock8Abgr8888ByteOffsets[j];
                j++;
                out[columnOffset + rowOffset + 3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                if (j >= 8) break;
            }
            s32 nextRow = row + 1;
            row++;
            if (nextRow >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888BlockMcu422Clipped(s32 x, s32 y)
{
    u8* out = &mOutput[mStride * y * 4 + x * 32];
    for (s32 i = 0; i < 2; i++) {
        s32 j = 0;
        s32 blockX = x + (i << 3);
        while (y + j < mHeight) {
            s32 rowOffset = sBlock8Abgr8888ByteOffsets[j * 8] + (i << 8);
            s32 lumaIndex = (j + (i << 3)) * 8;
            s32 k = 0;
            while (blockX + k < mWidth) {
                s32 chroma = (s32)((u8*)this + (k >> 1) + i * 4 + j * 8);
                u8 cb = field<u8>(chroma, 0x380);
                u8 luma = mLuma[0][lumaIndex];
                u8 cr = field<u8>(chroma, 0x3C0);
                out[sBlock8Abgr8888ByteOffsets[k] + rowOffset] = 0xFF;
                lumaIndex++;
                out[sBlock8Abgr8888ByteOffsets[k] + rowOffset + 1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                out[sBlock8Abgr8888ByteOffsets[k] + rowOffset + 2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                u8 columnOffset = sBlock8Abgr8888ByteOffsets[k];
                k++;
                out[columnOffset + rowOffset + 3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888BlockMcu420Clipped(s32 x, s32 y)
{
    s32 nextBlockRow = 0;
    s32 blockRow = nextBlockRow;
    u8* out = &mOutput[mStride * y * 4 + x * 32];
    do {
        s32 blockY = y + (nextBlockRow << 3);
        s32 outRow = blockRow << 3;
        for (s32 i = 0; i < 2; i++) {
            s32 row = 0;
            s32 block = i + (blockRow << 1);
            s32 blockX = x + (i << 3);
            while (blockY + row < mHeight) {
                s32 lumaIndex = (row + (block << 3)) * 8;
                s32 rowOffset = sBlock8Abgr8888ByteOffsets[row * 8] + (outRow * mStride + (i << 6) << 2);
                s32 j = 0;
                s32 chromaRow = row >> 1;
                while (blockX + j < mWidth) {
                    s32 chroma = (s32)((u8*)this + (j >> 1) + i * 4 + chromaRow * 8 + blockRow * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 luma = mLuma[0][lumaIndex];
                    u8 cr = field<u8>(chroma, 0x3C0);
                    out[sBlock8Abgr8888ByteOffsets[j] + rowOffset] = 0xFF;
                    lumaIndex++;
                    out[sBlock8Abgr8888ByteOffsets[j] + rowOffset + 1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    out[sBlock8Abgr8888ByteOffsets[j] + rowOffset + 2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    u8 columnOffset = sBlock8Abgr8888ByteOffsets[j];
                    j++;
                    out[columnOffset + rowOffset + 3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    if (j >= 8) break;
                }
                s32 nextRow = row + 1;
                row++;
                if (nextRow >= 8) break;
            }
        }
        nextBlockRow = blockRow + 1;
        blockRow = nextBlockRow;
    } while (nextBlockRow < 2);
}

void nn::jpeg::JpegDecoder::writeAbgr8888BlockMcu444Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y && lsl(asr(x, shrinkShift), shrinkShift) == x) {
        u8* out = &mOutput[(asr(y, shrinkShift) & ~7) * mStride * 4 + (asr(x, shrinkShift) & ~7) * 32];
        s32 row = 0;
        while (y + row < mHeight) {
            s32 outIndex = (asr(x, shrinkShift) & 7) + (asr(row, shrinkShift) + (asr(y, shrinkShift) & 7)) * 8;
            s32 index = row << 3;
            s32 column = 0;
            while (x + column < mWidth) {
                u8 luma = mLuma[0][index];
                u8 cb = mCb[index];
                u8 cr = mCr[index];
                out[sBlock8Abgr8888ByteOffsets[outIndex]] = 0xFF;
                column += lsl(1, shrinkShift);
                index += lsl(1, shrinkShift);
                out[sBlock8Abgr8888ByteOffsets[outIndex] + 1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                out[sBlock8Abgr8888ByteOffsets[outIndex] + 2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                u8 byteOffset = sBlock8Abgr8888ByteOffsets[outIndex];
                outIndex++;
                out[byteOffset + 3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                if (column >= 8) break;
            }
            s32 nextRow = row + lsl(1, shrinkShift);
            row = nextRow;
            if (nextRow >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeAbgr8888BlockMcu440Shrunk(s32 x, s32 y)
{
    s32 v13;
    s32 v14;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(x, shrinkShift), shrinkShift) == x) {
        u8* out = &mOutput[(asr(y, shrinkShift) & ~7) * mStride * 4 + (asr(x, shrinkShift) & ~7) * 32];
        s32 i = 0;
        do {
            s32 row = 0;
            s32 blockY = y + (i << 3);
            s32 savedBlockY = blockY;
            while (blockY + row < mHeight) {
                s32 lumaRow = row + (i << 3);
                s32 lumaIndex = lumaRow << 3;
                s32 column = 0;
                s32 outIndex = (asr(x, shrinkShift) & 7) + ((asr(y, shrinkShift) & 7) + asr(lumaRow, shrinkShift)) * 8;
                s32 chromaRow = row >> 1;
                while (x + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + column + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 luma = mLuma[0][lumaIndex];
                    u8 cr = field<u8>(chroma, 0x3C0);
                    out[sBlock8Abgr8888ByteOffsets[outIndex]] = 0xFF;
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    out[sBlock8Abgr8888ByteOffsets[outIndex] + 1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    out[sBlock8Abgr8888ByteOffsets[outIndex] + 2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    u8 byteOffset = sBlock8Abgr8888ByteOffsets[outIndex];
                    outIndex++;
                    out[byteOffset + 3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    if (column >= 8) break;
                }
                s32 nextRow = row + lsl(1, shrinkShift);
                row = nextRow;
                if (nextRow >= 8) break;
                blockY = savedBlockY;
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

void nn::jpeg::JpegDecoder::writeAbgr8888BlockMcu422Shrunk(s32 x, s32 y)
{
    s32 v9;
    s32 v10;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y) {
        u8* out = &mOutput[(asr(y, shrinkShift) & ~7) * mStride * 4 + (asr(x, shrinkShift) & ~7) * 32];
        s32 i = 0;
        do {
            s32 row = 0;
            s32 blockX = x + (i << 3);
            while (y + row < mHeight) {
                s32 outIndex = i * lsr(8, shrinkShift) + ((asr(x, shrinkShift) & 7) + ((asr(y, shrinkShift) & 7) + asr(row, shrinkShift)) * 8);
                s32 lumaIndex = (row + (i << 3)) * 8;
                s32 column = 0;
                while (blockX + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + (column >> 1) + i * 4 + row * 8);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 luma = mLuma[0][lumaIndex];
                    u8 cr = field<u8>(chroma, 0x3C0);
                    out[sBlock8Abgr8888ByteOffsets[outIndex]] = 0xFF;
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    out[sBlock8Abgr8888ByteOffsets[outIndex] + 1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    out[sBlock8Abgr8888ByteOffsets[outIndex] + 2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    u8 byteOffset = sBlock8Abgr8888ByteOffsets[outIndex];
                    outIndex++;
                    out[byteOffset + 3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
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

void nn::jpeg::JpegDecoder::writeAbgr8888BlockMcu420Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    u8* out = &mOutput[(asr(y, shrinkShift) & ~7) * mStride * 4 + (asr(x, shrinkShift) & ~7) * 32];
    for (s32 i = 0; i < 2; i++) {
        s32 blockY = y + (i << 3);
        for (s32 j = 0; j < 2; j++) {
            s32 row = 0;
            s32 block = j + (i << 1);
            s32 blockX = x + (j << 3);
            while (blockY + row < mHeight) {
                s32 outIndex = j * lsr(8, shrinkShift) + ((asr(x, shrinkShift) & 7) + (asr(row + (i << 3), shrinkShift) + (asr(y, shrinkShift) & 7)) * 8);
                s32 lumaIndex = (row + (block << 3)) * 8;
                s32 column = 0;
                s32 chromaRow = row >> 1;
                while (blockX + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + (column >> 1) + j * 4 + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 luma = mLuma[0][lumaIndex];
                    u8 cr = field<u8>(chroma, 0x3C0);
                    out[sBlock8Abgr8888ByteOffsets[outIndex]] = 0xFF;
                    column += lsl(1, shrinkShift);
                    lumaIndex += lsl(1, shrinkShift);
                    out[sBlock8Abgr8888ByteOffsets[outIndex] + 1] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    out[sBlock8Abgr8888ByteOffsets[outIndex] + 2] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    u8 byteOffset = sBlock8Abgr8888ByteOffsets[outIndex];
                    outIndex++;
                    out[byteOffset + 3] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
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

void nn::jpeg::JpegDecoder::writeRgb565BlockMcu444Clipped(s32 x, s32 y)
{
    s32 i = 0;
    u8* out = &mOutput[mStride * y * 2 + x * 16];
    while (y + i < mHeight) {
        u8 rowOffset = sBlock8Rgb565PixelOffsets[i * 8];
        s32 index = i << 3;
        s32 j = 0;
        while (x + j < mWidth) {
            u8 cb = mCb[index];
            u8 luma = mLuma[0][index];
            u8 cr = mCr[index];
            index++;
            u8 columnOffset = sBlock8Rgb565PixelOffsets[j];
            j++;
            field<u16>(out, columnOffset * 2 + rowOffset * 2) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF) >> 2) << 5);
            if (j >= 8) break;
        }
        i++;
        if (i >= 8) break;
    }
}

void nn::jpeg::JpegDecoder::writeRgb565BlockMcu440Clipped(s32 x, s32 y)
{
    u8* out = &mOutput[mStride * y * 2 + x * 16];
    for (s32 i = 0; i < 2; i++) {
        s32 row = 0;
        s32 blockY = y + (i << 3);
        s32 outRow = i << 3;
        while (blockY + row < mHeight) {
            s32 rowOffset = outRow * mStride + sBlock8Rgb565PixelOffsets[row * 8];
            s32 lumaIndex = (row + (i << 3)) * 8;
            s32 j = 0;
            s32 chromaRow = row >> 1;
            while (x + j < mWidth) {
                s32 chroma = (s32)((u8*)this + j + chromaRow * 8 + i * 32);
                u8 cb = field<u8>(chroma, 0x380);
                u8 cr = field<u8>(chroma, 0x3C0);
                u8 luma = mLuma[0][lumaIndex];
                lumaIndex++;
                u8 columnOffset = sBlock8Rgb565PixelOffsets[j];
                j++;
                field<u16>(out, columnOffset * 2 + rowOffset * 2) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
                if (j >= 8) break;
            }
            s32 nextRow = row + 1;
            row++;
            if (nextRow >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565BlockMcu422Clipped(s32 x, s32 y)
{
    u8* out = &mOutput[mStride * y * 2 + x * 16];
    for (s32 i = 0; i < 2; i++) {
        s32 j = 0;
        s32 blockX = x + (i << 3);
        while (y + j < mHeight) {
            s32 lumaIndex = (j + (i << 3)) * 8;
            s32 k = 0;
            s32 rowOffset = sBlock8Rgb565PixelOffsets[j * 8] + (i << 6);
            while (blockX + k < mWidth) {
                s32 chroma = (s32)((u8*)this + (k >> 1) + i * 4 + j * 8);
                u8 cb = field<u8>(chroma, 0x380);
                u8 cr = field<u8>(chroma, 0x3C0);
                u8 luma = mLuma[0][lumaIndex];
                lumaIndex++;
                u8 columnOffset = sBlock8Rgb565PixelOffsets[k];
                k++;
                field<u16>(out, columnOffset * 2 + rowOffset * 2) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565BlockMcu420Clipped(s32 x, s32 y)
{
    u8* out = &mOutput[mStride * y * 2 + x * 16];
    for (s32 i = 0; i < 2; i++) {
        s32 blockY = y + (i << 3);
        s32 outRow = i << 3;
        for (s32 j = 0; j < 2; j++) {
            s32 row = 0;
            s32 block = j + (i << 1);
            s32 blockX = x + (j << 3);
            while (blockY + row < mHeight) {
                s32 chromaRow = row >> 1;
                s32 lumaIndex = (row + (block << 3)) * 8;
                s32 k = 0;
                s32 rowOffset = outRow * mStride + sBlock8Rgb565PixelOffsets[row * 8] + (j << 6);
                while (blockX + k < mWidth) {
                    s32 chroma = (s32)((u8*)this + (k >> 1) + j * 4 + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 cr = field<u8>(chroma, 0x3C0);
                    u8 luma = mLuma[0][lumaIndex];
                    lumaIndex++;
                    u8 columnOffset = sBlock8Rgb565PixelOffsets[k];
                    k++;
                    field<u16>(out, columnOffset * 2 + rowOffset * 2) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
                    if (k >= 8) break;
                }
                s32 nextRow = row + 1;
                row++;
                if (nextRow >= 8) break;
            }
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565BlockMcu444Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y && lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 row = 0;
        u8* out = &mOutput[(asr(y, shrinkShift) & ~7) * mStride * 2 + (asr(x, shrinkShift) & ~7) * 16];
        while (y + row < mHeight) {
            s32 index = row << 3;
            s32 outIndex = (asr(x, shrinkShift) & 7) + ((asr(y, shrinkShift) & 7) + asr(row, shrinkShift)) * 8;
            s32 column = 0;
            while (x + column < mWidth) {
                u8 luma = mLuma[0][index];
                u8 cb = mCb[index];
                u8 cr = mCr[index];
                column += lsl(1, shrinkShift);
                index += lsl(1, shrinkShift);
                u8 pixelOffset = sBlock8Rgb565PixelOffsets[outIndex];
                outIndex++;
                field<u16>(out, pixelOffset * 2) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
                if (column >= 8) break;
            }
            row += lsl(1, shrinkShift);
            if (row >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb565BlockMcu440Shrunk(s32 x, s32 y)
{
    s32 v13;
    s32 v14;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 i = 0;
        u8* out = &mOutput[(asr(y, shrinkShift) & ~7) * mStride * 2 + (asr(x, shrinkShift) & ~7) * 16];
        do {
            s32 row = 0;
            s32 blockY = y + (i << 3);
            s32 savedBlockY = blockY;
            while (blockY + row < mHeight) {
                s32 lumaRow = row + (i << 3);
                s32 lumaIndex = lumaRow << 3;
                s32 column = 0;
                s32 outIndex = (asr(x, shrinkShift) & 7) + ((asr(y, shrinkShift) & 7) + asr(lumaRow, shrinkShift)) * 8;
                s32 chromaRow = row >> 1;
                while (x + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + column + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 cr = field<u8>(chroma, 0x3C0);
                    u8 luma = mLuma[0][lumaIndex];
                    column += lsl(1, shrinkShift);
                    u8 pixelOffset = sBlock8Rgb565PixelOffsets[outIndex];
                    lumaIndex += lsl(1, shrinkShift);
                    outIndex++;
                    field<u16>(out, pixelOffset * 2) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
                    if (column >= 8) break;
                }
                s32 nextRow = row + lsl(1, shrinkShift);
                row = nextRow;
                if (nextRow >= 8) break;
                blockY = savedBlockY;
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

void nn::jpeg::JpegDecoder::writeRgb565BlockMcu422Shrunk(s32 x, s32 y)
{
    s32 v9;
    s32 v10;
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y) {
        s32 i = 0;
        u8* out = &mOutput[(asr(y, shrinkShift) & ~7) * mStride * 2 + (asr(x, shrinkShift) & ~7) * 16];
        do {
            s32 row = 0;
            s32 blockX = x + (i << 3);
            while (y + row < mHeight) {
                s32 outIndex = i * lsr(8, shrinkShift) + ((asr(x, shrinkShift) & 7) + ((asr(y, shrinkShift) & 7) + asr(row, shrinkShift)) * 8);
                s32 lumaIndex = (row + (i << 3)) * 8;
                s32 column = 0;
                while (blockX + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + (column >> 1) + i * 4 + row * 8);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 cr = field<u8>(chroma, 0x3C0);
                    u8 luma = mLuma[0][lumaIndex];
                    column += lsl(1, shrinkShift);
                    u8 pixelOffset = sBlock8Rgb565PixelOffsets[outIndex];
                    lumaIndex += lsl(1, shrinkShift);
                    outIndex++;
                    field<u16>(out, pixelOffset * 2) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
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

void nn::jpeg::JpegDecoder::writeRgb565BlockMcu420Shrunk(s32 x, s32 y)
{
    s32 i = 0;
    u8 shrinkShift = mShrinkShift;
    u8* out = &mOutput[(asr(y, shrinkShift) & ~7) * mStride * 2 + (asr(x, shrinkShift) & ~7) * 16];
L1B:;
    for (;;) {
        s32 j = 0;
        s32 blockY = y + (i << 3);
        for (;;) {
            s32 row = 0;
            s32 block = j + (i << 1);
            s32 blockX = x + (j << 3);
            while (blockY + row < mHeight) {
                s32 outIndex = j * lsr(8, shrinkShift) + ((asr(x, shrinkShift) & 7) + (asr(row + (i << 3), shrinkShift) + (asr(y, shrinkShift) & 7)) * 8);
                s32 chromaRow = row >> 1;
                s32 lumaIndex = (row + (block << 3)) * 8;
                s32 column = 0;
                while (blockX + column < mWidth) {
                    s32 chroma = (s32)((u8*)this + (column >> 1) + j * 4 + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 cr = field<u8>(chroma, 0x3C0);
                    u8 luma = mLuma[0][lumaIndex];
                    column += lsl(1, shrinkShift);
                    u8 pixelOffset = sBlock8Rgb565PixelOffsets[outIndex];
                    lumaIndex += lsl(1, shrinkShift);
                    outIndex++;
                    field<u16>(out, pixelOffset * 2) = usat<5>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE) >> 3) | (usat<5>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE) >> 3) << 0xB | usat<6>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF) >> 2) << 5);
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
                if (i < 2) goto L1B;
                break;
            }
        }
        break;
    }
}

void nn::jpeg::ExifJpegEncoder::clearMpIndexTags()
{
    mBaseViewpointNum = 1;
    mMpfTags[0].mTag = cExifTagId_MpfVersion;
    mMpfTags[0].mType = cExifType_Undefined;
    mMpfTags[0].mSize = 4;
    mMpfTags[0].mData = (void*)sMpfVersion;
    mMpfTags[1].mTag = cExifTagId_NumberOfImages;
    mMpfTags[1].mType = cExifType_Long;
    mMpfTags[1].mSize = 4;
    mMpfTags[1].mData = &mNumberOfImages;
}

void nn::jpeg::ExifJpegEncoder::clearMpAttributeTags()
{
    __aeabi_memclr(&mMpfTags[5], 0xB4);
    mIndividualImageNum = (s32)mWrittenPictureNum + 1;
}
