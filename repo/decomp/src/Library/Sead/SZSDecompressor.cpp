#include "Library/Sead/SZSDecompressor.hpp"

#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Save/SaveDataHeader.hpp"
#include "Library/Sead/BinaryStreamFormat.hpp"
#include "Library/Sead/DirectResource.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileDeviceMgr.hpp"
#include "Library/Sead/FileHandle.hpp"
#include "Library/Sead/Resource.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Takes all of a file apart at once, when it lies in memory whole, and returns its size.
s32 sead::SZSDecompressor::decomp(u8* dst, u8* src)
{
    u8 r6;
    s32 v = field<s32>(src, 0x4);
    s32 restSize = ror(v, 8) ^ (u32)((v ^ ror(v, 16)) & ~0xFF0000) >> 8;
    s32 destSize = restSize;
    u8* source = &src[16];
    s32 mask = 0;
    for (;;) {
        s32 v5 = mask & 1;
        mask = (u32)mask >> 1;
        if (mask == 0) {
            r6 = *source;
            source = &source[1];
            mask = 128;
        }
        if ((r6 & mask) != 0) {
            u8 p2 = *source;
            source = &source[1];
            restSize--;
            *dst = p2;
            dst = &dst[1];
            if (restSize == 0) break;
        } else {
            u8 p3 = *source;
            u8 p4 = source[1];
            source = &source[2];
            s32 packed = p4 + (p3 << 8);
            s32 length = (s32)((u32)packed >> 0xC) + 2;
            if ((s32)((u32)packed >> 0xC) == 0) {
                u8 p5 = *source;
                source = &source[1];
                length = p5 + 0x12;
            }
            restSize -= length;
            do {
                length--;
                *dst = dst[(packed & 0xFFF) * -1 - 1];
                dst = &dst[1];
            } while (length != 0);
            if (restSize == 0) break;
        }
    }
    return destSize;
}

// Takes the next piece of a file apart; says how many bytes are still missing, or a negative number for a file that is broken.
s32 sead::SZSDecompressor::streamDecomp(sead::SZSDecompContext* context, u8* src, u32 length)
{
    s32 j;
    u8* dest;
    s32 destCount4;
    s32 v2;
    s32 destCount;
    if (context->mHeaderSize != 0) {
        u8* p = src;
        u32 v = length;
        s32 i = 0;
        for (;;) {
            v2 = (u8)(context->mHeaderSize - 1);
            context->mHeaderSize = v2;
            if (v2 == 0xF) {
                if (*p == 0x59) goto L1C;
            } else if (v2 == 0xE) {
                if (*p == 0x61) goto L1C;
            } else if (v2 == 0xD) {
                if (*p == 0x7A) goto L1C;
            } else {
                if (v2 != 0xC) {
                    if ((u32)v2 < 8) goto L1C;
                    context->mDestCount = context->mDestCount | lsl(*p, (v2 << 3) - 64);
                    goto L1C;
                }
                if (*p == 0x30) goto L1C;
            }
            i = -1;
            goto L27;
        L1C:;
            v = (s32)v - 1;
            p = &p[1];
            i++;
            if ((s32)v != 0) {
                if (v2 != 0) continue;
                break;
            }
            if (context->mHeaderSize == 0) break;
        L27:;
            u32 v3 = length;
            length -= i;
            src = &src[i];
            if ((s32)v3 != i) goto L2A;
            if (context->mHeaderSize != 0) goto L53;
            destCount = context->mDestCount;
            return destCount;
        }
        s32 forceDestCount = context->mForceDestCount;
        if (forceDestCount <= 0 || context->mDestCount <= forceDestCount) goto L27;
        context->mDestCount = forceDestCount;
        goto L27;
    }
L2A:;
    if (context->mDestCount > 0) {
        for (;;) {
            u8 step = context->mStep;
            if (step == 2) {
                u8 src2 = *src;
                src = &src[1];
                s32 destCount2 = context->mDestCount;
                length = (s32)length - 1;
                j = src2 + 0x12;
                if ((u32)destCount2 < (u32)j) {
                    if (context->mForceDestCount == 0) break;
                    j = (u16)destCount2;
                }
                context->mDestCount = destCount2 - j;
                if ((u32)j > 0x7FFFFFFF) {
                    for (;;) {
                        u8* dest2 = context->mDest;
                        j--;
                        *dest2 = dest2[context->mLzOffset * -1];
                        context->mDest = &context->mDest[1];
                        if (j == 0) goto LC0;
                    }
                }
                dest = context->mDest;
                if (j <= 1) j = 1;
                if (j <= 0) goto LC0;
                u8* copyDest = &dest[-1];
                u8* copySource = &dest[context->mLzOffset * -1 - 1];
                if ((j & 1) != 0) {
                    u8 p32 = copySource[1];
                    copySource = &copySource[1];
                    copyDest[1] = p32;
                    copyDest = &copyDest[1];
                }
                s32 v4 = j >> 1;
                if (v4 != 0) {
                    do {
                        v4--;
                        copyDest[1] = copySource[1];
                        u8 p33 = copySource[2];
                        copySource = &copySource[2];
                        copyDest[2] = p33;
                        copyDest = &copyDest[2];
                    } while (v4 != 0);
                }
            } else {
                if (step != 1) {
                    if (context->mFlagMask == 0) {
                        u8 src4 = *src;
                        src = &src[1];
                        length = (s32)length - 1;
                        context->mFlags = src4;
                        context->mFlagMask = 128;
                        if ((s32)length == 0) goto LDF;
                    }
                    if ((context->mFlags & context->mFlagMask) == 0) {
                        u8 src5 = *src;
                        src = &src[1];
                        context->mPackHigh = src5;
                        context->mStep = 1;
                    } else {
                        u8* dest4 = context->mDest;
                        u8 src6 = *src;
                        src = &src[1];
                        context->mDest = &dest4[1];
                        *dest4 = src6;
                        context->mDestCount--;
                    }
                    length = (s32)length - 1;
                    context->mFlagMask = context->mFlagMask >> 1;
                    goto LDB;
                }
                u8 src3 = *src;
                src = &src[1];
                length = (s32)length - 1;
                s32 packed = src3 | context->mPackHigh << 8;
                s32 lzOffset = (packed & ~0xF000) + 1;
                context->mLzOffset = lzOffset;
                if ((s32)((u32)packed >> 0xC) == 0) {
                    context->mStep = 2;
                    goto LDB;
                }
                s32 destCount3 = context->mDestCount;
                j = (s32)((u32)packed >> 0xC) + 2;
                if ((u32)j > (u32)destCount3) {
                    if (context->mForceDestCount == 0) break;
                    j = (u16)destCount3;
                }
                context->mDestCount = destCount3 - j;
                if ((u32)j > 0x7FFFFFFF) {
                    for (;;) {
                        u8* dest3 = context->mDest;
                        j--;
                        *dest3 = dest3[context->mLzOffset * -1];
                        context->mDest = &context->mDest[1];
                        if (j == 0) goto LC0;
                    }
                }
                dest = context->mDest;
                if (j <= 1) j = 1;
                if (j <= 0) goto LC0;
                u8* p4 = &dest[-1];
                u8* p5 = &dest[lzOffset * -1 - 1];
                if ((j & 1) != 0) {
                    u8 p52 = p5[1];
                    p5 = &p5[1];
                    p4[1] = p52;
                    p4 = &p4[1];
                }
                s32 v7 = j >> 1;
                if (v7 != 0) {
                    do {
                        v7--;
                        p4[1] = p5[1];
                        u8 p53 = p5[2];
                        p5 = &p5[2];
                        p4[2] = p53;
                        p4 = &p4[2];
                    } while (v7 != 0);
                }
            }
            context->mDest = &dest[j];
        LC0:;
            context->mStep = 0;
        LDB:;
            if ((s32)length == 0 || context->mDestCount <= 0) goto LDF;
        }
        return -2;
    }
LDF:;
    destCount4 = context->mDestCount;
    if (destCount4 != 0 || context->mForceDestCount != 0 || length <= 32) return destCount4;
L53:;
    destCount = -1;
    return destCount;
}

u32 sead::FileHandle::read(u8* buffer, u32 size)
{
    u32 bc;
    s32 v;
    sead::FileDevice* device = mDevice;
    if (!device) {
        v = 0;
    } else {
        bc = 0;
        device->tryRead(&bc, this, buffer, size);
        v = bc;
    }
    return v;
}

sead::FileDevice* sead::FileDeviceMgr::tryOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag, s32 divSize)
{
    sead::FixedSafeString<256> string;
    sead::FileDevice* fileDevice = findDeviceFromPath(path, &string);
    if (fileDevice) fileDevice = fileDevice->tryOpen(handle, string, openFlag, divSize);
    return fileDevice;
}

u8* sead::SZSDecompressor::tryDecompFromDevice(const sead::ResourceLoadArg& loadArg, sead::Resource* resource, u32* outSize, u32* outAllocSize, bool* outAllocated)
{
    sead::SZSDecompContext sZSDecompContext2;
    s32 fileHandle[14];
    sead::SZSDecompContext sZSDecompContext;
    s32 decompResult;
    s32 loadDataAlignment;
    sead::FileDevice* device2;
    sead::FileHandle* fileHandle2;
    sead::FileDevice* fileDevice;
    sead::Heap* loadDataHeap = loadArg.mLoadDataHeap;
    sead::Heap* heap = loadDataHeap;
    if (!loadDataHeap) heap = sead::Heap::getCurrent();
    new (((sead::FileHandle*)fileHandle)) sead::IDisposer();
    ((sead::FileHandle*)fileHandle)->mDevice = NULL;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[0] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[1] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[2] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[3] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[4] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[5] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[6] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[7] = 0;
    field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
    ((sead::FileHandle*)fileHandle)->mDivSize = 0;
    sead::FileDevice* device = loadArg.mDevice;
    if (!device) {
        fileDevice = sFileDeviceMgr->tryOpen(((sead::FileHandle*)fileHandle), loadArg.mPath, 0, loadArg.mDivSize);
    } else {
        fileDevice = device->tryOpen(((sead::FileHandle*)fileHandle), loadArg.mPath, 0, loadArg.mDivSize);
    }
    if (!fileDevice) {
        device2 = ((sead::FileHandle*)fileHandle)->mDevice;
        fileHandle2 = ((sead::FileHandle*)fileHandle);
        field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
        if (!device2) goto L117;
    } else {
        u8* workBuffer = mWorkBuffer;
        if (!workBuffer) {
            workBuffer = (u8*)allocFromHeap(mWorkSize, heap, -0x20);
            if (!workBuffer) {
                device2 = ((sead::FileHandle*)fileHandle)->mDevice;
                fileHandle2 = ((sead::FileHandle*)fileHandle);
                field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
                if (!device2) goto L117;
                goto L3A;
            }
        }
        u32 firstReadSize = ((sead::FileHandle*)fileHandle)->read(workBuffer, mWorkSize);
        u32 readSize = firstReadSize;
        if (firstReadSize >= 16) {
            void** endianTable = &cEndianConvertU8[sHostEndian];
            u32 decompSize = ((s32 (*)(s32))endianTable[4])(field<s32>(workBuffer, 0x4));
            u32 loadDataBufferSize = loadArg.mLoadDataBufferSize;
            if (decompSize > loadDataBufferSize && (s32)loadDataBufferSize != 0) decompSize = loadDataBufferSize;
            u8* loadDataBuffer = loadArg.mLoadDataBuffer;
            s32 isAllocated = 0;
            s32 allocSize = (s32)decompSize + 0x1F & ~0x1F;
            if (!loadDataBuffer) {
                sead::DirectResource* directResource = sead::DynamicCast<sead::DirectResource>(resource);
                if (!directResource) {
                    loadDataAlignment = -((loadArg.mInstanceAlignment >= 0 ? 1 : -1) << 5);
                } else {
                    loadDataAlignment = loadArg.mLoadDataAlignment;
                    if (loadDataAlignment == 0) {
                        s32 direction = loadArg.mInstanceAlignment >= 0 ? 1 : -1;
                        s32 minAlignment = directResource->getLoadDataAlignment();
                        if (minAlignment <= 32) minAlignment = 32;
                        loadDataAlignment = direction * minAlignment;
                    } else if (loadDataAlignment <= 32) {
                        loadDataAlignment = 32;
                    }
                }
                loadDataBuffer = (u8*)allocFromHeap(allocSize, heap, loadDataAlignment);
                if (!loadDataBuffer) {
                    if (!mWorkBuffer) deleteArray(workBuffer);
                    device2 = ((sead::FileHandle*)fileHandle)->mDevice;
                    fileHandle2 = ((sead::FileHandle*)fileHandle);
                    field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
                    if (!device2) goto L117;
                    goto L3A;
                }
                isAllocated = 1;
            }
            u32 workSize = mWorkSize;
            if (workSize <= readSize) {
                sZSDecompContext.mFlagMask = 0;
                sZSDecompContext.mFlags = 0;
                sZSDecompContext.mHeaderSize = 16;
                sZSDecompContext.mPackHigh = 0;
                sZSDecompContext.mDestCount = 0;
                sZSDecompContext.mDest = loadDataBuffer;
                sZSDecompContext.mStep = 0;
                sZSDecompContext.mLzOffset = 0;
                sZSDecompContext.mForceDestCount = decompSize;
                for (;;) {
                    s32 streamResult = sead::SZSDecompressor::streamDecomp(&sZSDecompContext, workBuffer, readSize);
                    if (streamResult == 0) goto L123;
                    if (streamResult < 0) break;
                    readSize = ((sead::FileHandle*)fileHandle)->read(workBuffer, mWorkSize);
                    if ((s32)readSize == 0) goto L123;
                }
                if (isAllocated != 0) deleteArray(loadDataBuffer);
                if (!mWorkBuffer) deleteArray(workBuffer);
                device2 = ((sead::FileHandle*)fileHandle)->mDevice;
                fileHandle2 = ((sead::FileHandle*)fileHandle);
                field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
                if (device2) goto L3A;
                goto L117;
            }
            sZSDecompContext2.mFlagMask = 0;
            sZSDecompContext2.mHeaderSize = 16;
            sZSDecompContext2.mFlags = 0;
            sZSDecompContext2.mPackHigh = 0;
            sZSDecompContext2.mDestCount = 0;
            sZSDecompContext2.mDest = loadDataBuffer;
            sZSDecompContext2.mStep = 0;
            sZSDecompContext2.mLzOffset = 0;
            sZSDecompContext2.mForceDestCount = allocSize;
            if (field<s32>(workBuffer, 0x0) == 0x307A6159) {
                s32 fullSize = ((s32 (*)(s32))endianTable[4])(field<s32>(workBuffer, 0x4));
                if ((u32)fullSize > (u32)allocSize) {
                    decompResult = sead::SZSDecompressor::streamDecomp(&sZSDecompContext2, workBuffer, workSize);
                    s32 v27 = decompResult;
                    if (v27 == 0) {
                        decompResult = ((s32 (*)(s32))endianTable[4])(field<s32>(workBuffer, 0x4));
                        if (allocSize < decompResult) decompResult = allocSize;
                    } else if (v27 >= 0) {
                        goto LE5;
                    }
                } else {
                    decompResult = sead::SZSDecompressor::decomp(loadDataBuffer, workBuffer);
                }
                if (decompResult >= 0) goto L123;
            }
        LE5:;
            if (isAllocated != 0) deleteArray(loadDataBuffer);
            if (!mWorkBuffer) deleteArray(workBuffer);
            device2 = ((sead::FileHandle*)fileHandle)->mDevice;
            fileHandle2 = ((sead::FileHandle*)fileHandle);
            field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
            if (!device2) goto L117;
            goto L3A;
        L123:;
            if (!mWorkBuffer) deleteArray(workBuffer);
            if (outSize) *outSize = decompSize;
            if (outAllocSize) *outAllocSize = allocSize;
            if (outAllocated) *outAllocated = isAllocated;
            sead::FileDevice* device3 = ((sead::FileHandle*)fileHandle)->mDevice;
            field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
            if (device3) device3->tryClose(((sead::FileHandle*)fileHandle));
            (((sead::IDisposer*)((sead::FileHandle*)fileHandle)))->sead::IDisposer::~IDisposer();
            return loadDataBuffer;
        }
        if (!mWorkBuffer) deleteArray(workBuffer);
        device2 = ((sead::FileHandle*)fileHandle)->mDevice;
        fileHandle2 = ((sead::FileHandle*)fileHandle);
        field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
        if (!device2) goto L117;
    }
L3A:;
    device2->tryClose(fileHandle2);
L117:;
    (((sead::IDisposer*)fileHandle2))->sead::IDisposer::~IDisposer();
    return NULL;
}
