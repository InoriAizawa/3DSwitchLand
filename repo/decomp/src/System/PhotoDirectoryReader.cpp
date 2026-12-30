#include "System/PhotoDirectoryReader.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/JpegMpEntry.hpp"
#include "Library/Nn/JpegMpType.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/JpegSampling.hpp"
#include "Library/Nn/RomFsArchiveBase.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoFaceList.hpp"
#include "System/PhotoMpoEncoder.hpp"
#include "System/PhotoMpoReader.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoTime.hpp"
#include "Types.hpp"

void PhotoFace::clear()
{
    __aeabi_memclr(this, 0x12);
}

void func_00302840(s32* a0)
{
    *a0 = 0;
}

void PhotoDirectoryReader::openDirectory(PhotoAllocator* allocator, s32 archiveType, const char16* path, s32 maxReadNum)
{
    mMaxReadNum = maxReadNum;
    mAllocator = allocator;
    mArchiveType = archiveType;
    nn::fnd::IAllocator* allocator2 = allocator->mAllocator;
    s32 entries = vcall<s32>(allocator2, 0x0, 0x8A00, 4);
    if (entries != 0) {
        for (s32 i = 0; (u32)i < 64; i++) {
        }
    }
    mEntries = (nn::fs::DirectoryEntry*)entries;
    s32 openResult = mDirectory.tryOpen(path);
    s32 isOpened = (openResult >> 0x1F) + 1;
    if (isOpened == 0) {
        mIsOpened = isOpened;
        if (archiveType == 0) goto L1E;
    } else {
        mIsOpened = isOpened;
        if (isOpened == 0) goto L1E;
    }
    return;
L1E:;
    rp::handlePhotoResult(openResult);
}

PhotoDirectoryReader::PhotoDirectoryReader()
{
    mAllocator = NULL;
    mIsOpened = false;
    mArchiveType = 2;
    mDirectory.mDirectory = 0;
    field<s32>(this, 0x8) = (s32)data_003D7E50;
    mEntries = NULL;
    mEntryNum = 0;
    mEntryIndex = 0;
    mMaxReadNum = 0;
    mReadNum = 0;
}

void PhotoInfo::clearParam(s32 index)
{
    u32 usedAndFlags = mUsedAndFlags;
    mUsedAndFlags = usedAndFlags & ~0x1E00 | 0x1E00 & ((usedAndFlags & 0x1E00) >> 9 & ~lsl(1, index)) << 9;
    mParams[index] = 0;
}

s32 rp::getPhotoFileType(const char16* extension)
{
    s32 fileType;
    s32 i = 0;
    for (;;) {
        fileType = (u8)i;
        const char16* sPhotoExtensions2 = sPhotoExtensions[fileType];
        if (*sPhotoExtensions2 == 0x2E) sPhotoExtensions2 = &sPhotoExtensions2[1];
        if (wcscmp(extension, sPhotoExtensions2) == 0) break;
        i++;
        if (i >= 4) return 0;
    }
    return fileType;
}

void PhotoInfo::setDirectoryName(const char16* name)
{
    rp::copyPhotoNameUpper(&mDirectoryName[0], 8, name);
}

bool rp::isValidPhotoFileIndex(s32 index)
{
    return index > 0x270E ? 0 : 1;
}

bool rp::isValidPhotoDirectoryIndex(s32 index)
{
    return index >= 0x384 ? 0 : 1;
}

// 100 photos go into a directory.
void DcfNumber::next()
{
    s32 fileIndex = (u16)(mFileIndex + 1);
    mFileIndex = fileIndex;
    if ((u32)fileIndex > 0x63) {
        mFileIndex = 0;
        s32 directoryIndex = (u16)(mDirectoryIndex + 1);
        mDirectoryIndex = directoryIndex;
        if ((u32)directoryIndex >= 0x384) mDirectoryIndex = 0;
    }
}

void DcfNumber::nextDirectory()
{
    mFileIndex = 0;
    s32 directoryIndex = (u16)(mDirectoryIndex + 1);
    mDirectoryIndex = directoryIndex;
    if ((u32)directoryIndex >= 0x384) mDirectoryIndex = 0;
}

// Copies the picture without the segment that lists the file's pictures.
bool PhotoMpoReader::copyPicture(s32 index, void* outData, u32 maxSize, s32* outSize)
{
    s32 mpfPlace[4];
    s32 entry[5];
    nn::jpeg::MpIndex mpIndex;
    if (mDecoderBody.readMpIndex(&mpIndex, mData, mDataSize) && mpIndex.mHasImageNum && (u32)mpIndex.mImageNum >= 2 && nn::jpeg::readMpEntry((nn::jpeg::MpEntry*)entry, &mpIndex, index)) {
        s32 offset = field<s32>(entry, 0x8);
        s32 size = field<s32>(entry, 0x4);
        void* data = mData;
        if ((u32)(offset + size) <= mDataSize && mDecoderBody.findMpfSegment((nn::jpeg::MpfSegmentPlace*)mpfPlace, (u8*)data + offset, size)) {
            s32 pictureSize = field<s32>(mpfPlace, 0x4) + field<s32>(mpfPlace, 0xC);
            *outSize = pictureSize;
            if ((u32)pictureSize <= maxSize) {
                memcpy(outData, (void*)field<s32>(mpfPlace, 0x0), field<s32>(mpfPlace, 0x4));
                memcpy((u8*)outData + field<s32>(mpfPlace, 0x4), (void*)field<s32>(mpfPlace, 0x8), field<s32>(mpfPlace, 0xC));
                return true;
            }
        }
    }
    return false;
}

bool PhotoMpoReader::copyFirstPicture(void* outData, u32 maxSize, s32* outSize)
{
    nn::jpeg::MpIndex mpIndex;
    if (!mDecoderBody.readMpIndex(&mpIndex, mData, mDataSize) || !mpIndex.mHasImageNum || (u32)mpIndex.mImageNum < 2) return false;
    return copyPicture(0, outData, maxSize, outSize);
}

// The larger one of the two pictures, without the segment that lists them.
s32 PhotoMpoReader::calcPictureSizeMax()
{
    s32 entry[5];
    s32 secondPlace[4];
    s32 firstPlace[4];
    nn::jpeg::MpIndex mpIndex;
    if (mDecoderBody.readMpIndex(&mpIndex, mData, mDataSize) && mpIndex.mHasImageNum && (u32)mpIndex.mImageNum >= 2 && nn::jpeg::readMpEntry((nn::jpeg::MpEntry*)entry, &mpIndex, 0)) {
        s32 v3 = field<s32>(entry, 0x8);
        s32 v4 = field<s32>(entry, 0x4);
        void* data = mData;
        if ((u32)(v3 + v4) <= mDataSize && mDecoderBody.findMpfSegment((nn::jpeg::MpfSegmentPlace*)firstPlace, (u8*)data + v3, v4) && nn::jpeg::readMpEntry((nn::jpeg::MpEntry*)entry, &mpIndex, 1)) {
            void* data2 = mData;
            s32 v7 = field<s32>(entry, 0x8);
            s32 v8 = field<s32>(entry, 0x4);
            if ((u32)(v7 + v8) <= mDataSize && mDecoderBody.findMpfSegment((nn::jpeg::MpfSegmentPlace*)secondPlace, (u8*)data2 + v7, v8)) {
                s32 maxSize = field<s32>(firstPlace, 0x4) + field<s32>(firstPlace, 0xC);
                s32 secondSize = field<s32>(secondPlace, 0x4) + field<s32>(secondPlace, 0xC);
                if ((u32)maxSize <= (u32)secondSize) maxSize = secondSize;
                return maxSize;
            }
        }
    }
    return 0;
}

bool PhotoMpoEncoder::encode()
{
    PhotoTime photoTime;
    s32 b14c[5];
    nn::fnd::DateTime dateTime;
    nn::jpeg::JpegMpoEncoder jpegMpoEncoder;
    s32 blockHeight;
    s32 thumbnailWidth;
    s32 thumbnailHeight;
    s32 pictureSize;
    s32 nextQuality;
    s32 qualityStep;
    bool isInitialized;
    const char* software;
    void* firstUserData;
    if (mOutput) {
        PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
        nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
        vcall<void>(allocator, 0x4, (s32)mOutput);
        mOutput = NULL;
    }
    mOutputCapacity = 0x64000;
    mOutputSize = 0;
    PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
    nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
    mOutput = (void*)vcall<s32>(allocator2, 0x0, mOutputCapacity, 32);
    s32 quality = mQuality;
L1C:;
    for (;;) {
        s32 isRetry = 0;
        jpegMpoEncoder.mIsInitialized = false;
        s32 workSize = nn::jpeg::JpegMpoEncoder::getWorkBufferSize(2);
        PhotoAllocator* photoAllocator3 = rp::getPhotoAllocator();
        nn::fnd::IAllocator* allocator3 = photoAllocator3->mAllocator;
        void* workBuffer = (void*)vcall<s32>(allocator3, 0x0, workSize, 32);
        jpegMpoEncoder.initialize(workBuffer, workSize, 2);
        s32 i = 0;
        for (;;) {
            dateTime = mDateTime;
            photoTime.setByDateTime(&dateTime);
            photoTime.format((const char*)b14c);
            isInitialized = jpegMpoEncoder.mIsInitialized;
            if (isInitialized) {
                memcpy((void*)jpegMpoEncoder.mParam.mDateTime, b14c, 0x14);
                jpegMpoEncoder.mParam.mDateTime[19] = 0;
                jpegMpoEncoder.mParam.mHasDateTime = true;
            }
            software = mSoftware;
            if (software && isInitialized) jpegMpoEncoder.mParam.mSoftware = software;
            jpegMpoEncoder.setUserData(&mMakerNote, 64, 1);
            firstUserData = mFirstUserData;
            if (firstUserData) {
                u32 firstUserDataSize = mFirstUserDataSize;
                if ((s32)firstUserDataSize != 0) jpegMpoEncoder.setFirstUserData(firstUserData, firstUserDataSize);
            }
            if (mHasThumbnail) {
                if (!mIsFitThumbnail) {
                    thumbnailHeight = mThumbnailHeight;
                    thumbnailWidth = mThumbnailWidth;
                } else {
                    thumbnailHeight = mHeight;
                    thumbnailWidth = mWidth;
                    JpegSampling thumbnailSampling = mThumbnailSampling;
                    while (thumbnailWidth > 0xA0 || thumbnailHeight > 0x78) {
                        thumbnailWidth >>= 1;
                        thumbnailHeight >>= 1;
                    }
                    s32 blockWidth = thumbnailSampling == cJpegSampling_Yuv444 ? 8 : (thumbnailSampling == cJpegSampling_Yuv420 || thumbnailSampling == cJpegSampling_Yuv422 ? 16 : 0);
                    if (thumbnailSampling != cJpegSampling_Yuv444) {
                        if (thumbnailSampling == cJpegSampling_Yuv420) {
                            blockHeight = 16;
                            goto L77;
                        }
                        if (thumbnailSampling != cJpegSampling_Yuv422) {
                            blockHeight = 0;
                            goto L77;
                        }
                    }
                    blockHeight = 8;
                L77:;
                    s32 restWidth = thumbnailWidth % blockWidth;
                    if (restWidth != 0) {
                        if (restWidth > (s32)((s32)(blockWidth + ((u32)blockWidth >> 0x1F)) >> 1)) {
                            thumbnailWidth -= restWidth;
                        } else {
                            thumbnailWidth = thumbnailWidth + (blockWidth - restWidth);
                            while (thumbnailWidth > 0xA0) {
                                thumbnailWidth -= blockWidth;
                            }
                        }
                    }
                    s32 restHeight = thumbnailHeight % blockHeight;
                    if (restHeight != 0) {
                        if (restHeight > (s32)((s32)(blockHeight + ((u32)blockHeight >> 0x1F)) >> 1)) {
                            thumbnailHeight -= restHeight;
                        } else {
                            thumbnailHeight = thumbnailHeight + (blockHeight - restHeight);
                            while (thumbnailHeight > 0x78) {
                                thumbnailHeight -= blockHeight;
                            }
                        }
                    }
                }
                JpegSampling thumbnailSampling2 = mThumbnailSampling;
                if (jpegMpoEncoder.mIsInitialized) {
                    jpegMpoEncoder.mParam.mThumbnailHeight = thumbnailHeight;
                    jpegMpoEncoder.mParam.mThumbnailWidth = thumbnailWidth;
                    jpegMpoEncoder.mParam.mThumbnailSampling = thumbnailSampling2;
                }
            }
            if (i != 0) {
                JpegPixelFormat pixelFormat = mPixelFormat;
                field<s32>(b14c, 0x4) = 0x20002;
                field<s32>(b14c, 0x8) = 0;
                field<s32>(b14c, 0x0) = 1;
                JpegSampling sampling = mSampling;
                photoTime.mSecondsLow = quality;
                photoTime.mSecondsHigh = sampling;
                pictureSize = jpegMpoEncoder.addMpoPicture(mImageRight, mWidth, mHeight, photoTime.mSecondsLow, (JpegSampling)photoTime.mSecondsHigh, pixelFormat, field<s32>(b14c, 0x0), (JpegMpType)field<s32>(b14c, 0x4), field<s32>(b14c, 0x8));
            } else {
                field<s32>(b14c, 0xC) = 2;
                field<s32>(b14c, 0x10) = 0x20002;
                JpegSampling sampling2 = mSampling;
                field<s32>(b14c, 0x4) = mPixelFormat;
                field<s32>(b14c, 0x8) = 1;
                field<s32>(b14c, 0x0) = sampling2;
                copy<2>(&photoTime, &mWidth);
                pictureSize = jpegMpoEncoder.startMpoEncoder(mOutput, mOutputCapacity, mImageLeft, photoTime.mSecondsLow, photoTime.mSecondsHigh, quality, (JpegSampling)field<s32>(b14c, 0x0), (JpegPixelFormat)field<s32>(b14c, 0x4), field<s32>(b14c, 0x8), field<s32>(b14c, 0xC), (JpegMpType)field<s32>(b14c, 0x10), false, false);
            }
            mOutputSize = pictureSize;
            if (pictureSize == 0) break;
            i++;
            if ((u32)i < 2) continue;
        LEA:;
            jpegMpoEncoder.mIsInitialized = false;
            PhotoAllocator* photoAllocator5 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator5 = photoAllocator5->mAllocator;
            vcall<void>(allocator5, 0x4, (s32)workBuffer);
            jpegMpoEncoder.mIsInitialized = false;
            if (isRetry != 0) goto L1C;
            goto LF5;
        }
        s32 error = jpegMpoEncoder.getError();
        if (error == -9) {
            s32 v25 = quality;
            if (v25 <= 1) {
                nextQuality = -1;
            } else {
                if (i == 0) {
                    qualityStep = (s32)(v25 + ((u32)v25 >> 0x1F)) >> 1;
                    if (qualityStep >= 0xA) goto LD5;
                }
                qualityStep = 0xA;
            LD5:;
                nextQuality = v25 - qualityStep;
                if (nextQuality < 1) nextQuality = 1;
            }
            quality = nextQuality;
            if (nextQuality >= 0) {
                isRetry = 1;
                goto LEA;
            }
        }
        PhotoAllocator* photoAllocator4 = rp::getPhotoAllocator();
        nn::fnd::IAllocator* allocator4 = photoAllocator4->mAllocator;
        vcall<void>(allocator4, 0x4, (s32)mOutput);
        mOutput = NULL;
        mOutputCapacity = 0;
        goto LEA;
    }
LF5:;
    u32 outputSize = mOutputSize;
    if ((s32)outputSize != 0) outputSize = 1;
    return outputSize;
}
