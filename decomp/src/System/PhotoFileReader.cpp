#include "System/PhotoFileReader.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/S_003D7C0C.hpp"
#include "Library/Nw/RomFileStream.hpp"
#include "Library/Rail/RailRiderIsReachedStart.hpp"
#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoError.hpp"
#include "Types.hpp"

bool PhotoFileReader::read(s32 archiveType, const char16* path)
{
    s32 readSize;
    nn::fs::FileInputStream fileInputStream;
    fileInputStream.mFile.mFile = 0;
    fileInputStream.mFile.mPositionLow = 0;
    fileInputStream.mFile.mPositionHigh = 0;
    fileInputStream.mFile.mSizeLow = 0;
    fileInputStream.mFile.mSizeHigh = 0;
    S_003D7C0C* s_003D7C0C = data_003D7C0C;
    field<s32>(&fileInputStream, 0x0) = (s32)s_003D7C0C;
    field<s32>(&fileInputStream, field<s32>(s_003D7C0C, -0x30)) = data_003D7C18;
    void* data = mData;
    if (data && !mGivenBuffer) {
        nn::fnd::IAllocator* allocator = mAllocator->mAllocator;
        vcall<void>(allocator, 0x4, (s32)data);
    }
    mData = NULL;
    mSize = 0;
    mError = cPhotoError_None;
    fileInputStream.mFile.mSizeLow = 0;
    fileInputStream.mFile.mSizeHigh = 0;
    fileInputStream.mFile.mPositionLow = 0;
    fileInputStream.mFile.mPositionHigh = 0;
    s32 openResult = fileInputStream.mFile.tryOpen(path, 1);
    mResult = openResult;
    if ((openResult >> 0x1F) + 1 == 0) {
        mError = cPhotoError_Failure;
    } else {
        s32 sizeResult = fileInputStream.mFile.tryGetSize(&mFileSize);
        mResult = sizeResult;
        if ((sizeResult >> 0x1F) + 1 == 0) {
            mError = cPhotoError_Failure;
            if ((fileInputStream.mFile.mFile & ~1) == 0) goto L80;
        } else {
            u32 sizeToRead = field<s32>(this, 0x20);
            s32 v7 = field<s32>(this, 0x24);
            u32 v8 = mMaxSize;
            if (-v7 - ((v8 >= sizeToRead) ^ 1) < 0) {
                if (mIsTruncateEnabled) {
                    sizeToRead = mMaxSize;
                } else {
                    mError = cPhotoError_TooLarge;
                }
            }
            PhotoError v9 = mError;
            if (v9 != cPhotoError_None) {
                if ((fileInputStream.mFile.mFile & ~1) == 0) goto L80;
            } else {
                void* data2 = mData;
                if (data2 && !mGivenBuffer) {
                    nn::fnd::IAllocator* allocator2 = mAllocator->mAllocator;
                    vcall<void>(allocator2, 0x4, (s32)data2);
                }
                mData = NULL;
                mSize = sizeToRead;
                void* givenBuffer = mGivenBuffer;
                if (givenBuffer) {
                    mData = givenBuffer;
                } else {
                    nn::fnd::IAllocator* allocator3 = mAllocator->mAllocator;
                    givenBuffer = (void*)vcall<s32>(allocator3, 0x0, sizeToRead, 32);
                    mData = givenBuffer;
                }
                s32 readResult = fileInputStream.mFile.tryRead(&readSize, givenBuffer, mSize);
                mResult = readResult;
                if ((readResult >> 0x1F) + 1 != 0) {
                    u32 v15 = mSize;
                    s32 v16 = readSize;
                    if ((s32)v15 == v16) {
                        if ((fileInputStream.mFile.mFile & ~1) == 0) goto L80;
                        goto L7C;
                    }
                }
                void* data3 = mData;
                void* p = data3;
                s32 v17 = 0;
                if ((u32)(s32)p != (u32)v17) {
                    p = mGivenBuffer;
                    v17 = 0;
                    if ((u32)(s32)p == (u32)v17) {
                        nn::fnd::IAllocator* allocator4 = mAllocator->mAllocator;
                        vcall<void>(allocator4, 0x4, (s32)data3);
                    }
                }
                mData = NULL;
                mSize = 0;
                mError = cPhotoError_Failure;
                if ((fileInputStream.mFile.mFile & ~1) == 0) goto L80;
            }
        }
    L7C:;
        nn::fs::closeFile((void*)(fileInputStream.mFile.mFile & ~1));
        fileInputStream.mFile.mFile = 0;
    }
L80:;
    s32 result = mResult;
    if ((result & (s32)0x80000000) < 0 && archiveType == 0) rp::handlePhotoResult(result);
    PhotoError error = mError;
    s32 isSuccess = 1 - error;
    s32 file = fileInputStream.mFile.mFile;
    if (1 < (u32)error) isSuccess = 0;
    if ((file & ~1) != 0) {
        nn::fs::closeFile((void*)(fileInputStream.mFile.mFile & ~1));
        fileInputStream.mFile.mFile = 0;
    }
    return isSuccess;
}

PhotoFileReader::~PhotoFileReader()
{
    void* data = mData;
    if (data && !mGivenBuffer) {
        nn::fnd::IAllocator* allocator = mAllocator->mAllocator;
        vcall<void>(allocator, 0x4, (s32)data);
    }
    mData = NULL;
    mSize = 0;
}
