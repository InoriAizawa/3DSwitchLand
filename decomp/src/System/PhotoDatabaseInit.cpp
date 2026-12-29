#include "System/PhotoDatabaseInit.hpp"

#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/JpegEncoder.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/JpegSampling.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDatabaseCreate.hpp"
#include "System/PhotoDatabaseLoad.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoFaceList.hpp"
#include "System/PhotoJpegEncoder.hpp"
#include "System/PhotoJpegReader.hpp"
#include "System/PhotoTime.hpp"
#include "System/PhotoWriteParamSave.hpp"
#include "Types.hpp"

void rp::finalizePhotoDatabase()
{
    rp::destroyPhotoKeyList();
    if (sIsPhotoDatabaseInitialized) {
        sPhotoDatabase->finalize();
        sIsPhotoDatabaseInitialized = false;
    }
    rp::finalizePhotoLibrary();
}

void rp::initPhotoDatabaseSdmc(nn::fnd::IAllocator* allocator)
{
    u8 sdmcError;
    u8 twlError;
    rp::initPhotoDatabase(allocator, allocator, false, true, 0x64000, &twlError, &sdmcError);
}

// Reads the size and how often it must be halved to fit the largest one wanted.
bool PhotoJpegReader::readHeader(bool isThumbnail)
{
    s32 maxWidth;
    s32 maxHeight;
    if (mIsImageOwner) {
        if (mImage) {
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            vcall<void>(allocator, 0x4, (s32)mImage);
            mImage = NULL;
        }
        mImageSize = 0;
    }
    mDecodedSize = 0;
    bool isRead = mDecoderBody.readHeader(mData, mDataSize, isThumbnail);
    if (isRead) {
        mShrinkShift = 0;
        s32 isShrink = !isThumbnail ? mIsShrinkEnabled : mIsThumbnailShrinkEnabled;
        if (isShrink != 0) {
            s32 width_ = mDecoderBody.getWidth();
            s32 height = mDecoderBody.getHeight();
            if (!isThumbnail) {
                maxWidth = mMaxWidth;
                maxHeight = mMaxHeight;
            } else {
                maxWidth = mThumbnailMaxWidth;
                maxHeight = mThumbnailMaxHeight;
            }
            s32 fullWidth = width_;
            s32 fullHeight = height;
            s32 shift = 0;
            while (width_ > maxWidth || height > maxHeight) {
                shift++;
                width_ = asr(lsl(1, shift) + fullWidth - 1, shift);
                height = asr(lsl(1, shift) + fullHeight - 1, shift);
            }
            mShrinkShift = shift;
        }
        isRead = true;
    }
    return isRead;
}

bool PhotoJpegReader::readHeader()
{
    if (mIsImageOwner) {
        if (mImage) {
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            vcall<void>(allocator, 0x4, (s32)mImage);
            mImage = NULL;
        }
        mImageSize = 0;
    }
    mDecodedSize = 0;
    bool isRead = mDecoderBody.readHeader(mData, mDataSize, false);
    if (isRead) {
        mShrinkShift = 0;
        if (mIsShrinkEnabled) {
            s32 width_ = mDecoderBody.getWidth();
            s32 height = mDecoderBody.getHeight();
            s32 fullWidth = width_;
            s32 fullHeight = height;
            s32 shift = 0;
            s32 maxWidth = mMaxWidth;
            s32 maxHeight = mMaxHeight;
            while (width_ > maxWidth || height > maxHeight) {
                shift++;
                width_ = asr(lsl(1, shift) + fullWidth - 1, shift);
                height = asr(lsl(1, shift) + fullHeight - 1, shift);
            }
            mShrinkShift = shift;
        }
        isRead = true;
    }
    return isRead;
}

bool PhotoJpegReader::decode(JpegPixelFormat pixelFormat)
{
    s32 decodedSize;
    s32 maxWidth;
    s32 maxHeight;
    if (mIsImageOwner) {
        if (mImage) {
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            vcall<void>(allocator, 0x4, (s32)mImage);
            mImage = NULL;
        }
        mImageSize = 0;
    }
    mDecodedSize = 0;
    mPixelFormat = pixelFormat;
    bool isRead = mDecoderBody.readHeader(mData, mDataSize, false);
    if (isRead) {
        s32 width_ = mDecoderBody.getWidth();
        s32 height = mDecoderBody.getHeight();
        s32 pictureHeight = height;
        s32 shrunkHeight = height;
        s32 pictureWidth = width_;
        mShrinkShift = 0;
        s32 isShrink = 0 == 0 ? mIsShrinkEnabled : mIsThumbnailShrinkEnabled;
        s32 shrunkWidth = width_;
        if (isShrink != 0) {
            if (0 == 0) {
                maxWidth = mMaxWidth;
                maxHeight = mMaxHeight;
            } else {
                maxWidth = mThumbnailMaxWidth;
                maxHeight = mThumbnailMaxHeight;
            }
            s32 fullWidth = shrunkWidth;
            s32 fullHeight = shrunkHeight;
            s32 shift = 0;
            while (shrunkWidth > maxWidth || shrunkHeight > maxHeight) {
                shift++;
                shrunkWidth = asr(lsl(1, shift) + fullWidth - 1, shift);
                shrunkHeight = asr(lsl(1, shift) + fullHeight - 1, shift);
            }
            mShrinkShift = shift;
            if (shift > 0) {
                s32 roundUp = lsl(1, shift) - 1;
                pictureHeight = asr(roundUp + height, shift);
                pictureWidth = asr(width_ + roundUp, shift);
            }
        }
        s32 minWidth = 0 == 0 ? mMinWidth : mThumbnailMinWidth;
        if (minWidth <= width_) {
            s32 widthLimit = 0 == 0 ? mMaxWidth : mThumbnailMaxWidth;
            if (widthLimit >= shrunkWidth) {
                s32 minHeight = 0 == 0 ? mMinHeight : mThumbnailMinHeight;
                if (minHeight <= height) {
                    s32 heightLimit = 0 == 0 ? mMaxHeight : mThumbnailMaxHeight;
                    if (heightLimit >= shrunkHeight) {
                        s32 shiftLimit = 0 == 0 ? mMaxShrinkShift : mThumbnailMaxShrinkShift;
                        if (shiftLimit >= mShrinkShift) {
                            s32 neededHeight = pictureHeight;
                            s32 neededWidth = pictureWidth;
                            if (!mIsImageOwner) {
                                s32 neededSize = nn::jpeg::calcPictureSize(neededWidth, neededHeight, pixelFormat);
                                s32 isFitting = mImageSize < (u32)neededSize ? 0 : 1;
                                if (isFitting == 0) goto LAD;
                            } else {
                                mImageSize = nn::jpeg::calcPictureSize(neededWidth, neededHeight, pixelFormat);
                                PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
                                nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
                                mImage = (void*)vcall<s32>(allocator2, 0x0, mImageSize, 32);
                            }
                            s32 stride = mStride;
                            if (mDecoderBody.mIsInitialized && (u32)stride <= 0x10000) mDecoderBody.mParam.mStride = stride;
                            s32 shrinkShift = mShrinkShift;
                            if (shrinkShift != 0) {
                                decodedSize = mDecoderBody.startJpegDecoderShrink(mImage, mImageSize, mData, mDataSize, lsl(pictureWidth, shrinkShift), lsl(pictureHeight, shrinkShift), pixelFormat, false, shrinkShift);
                            } else {
                                decodedSize = mDecoderBody.startJpegDecoder(mImage, mImageSize, mData, mDataSize, shrunkWidth, shrunkHeight, pixelFormat, false);
                            }
                            mDecodedSize = decodedSize;
                        }
                    }
                }
            }
        }
    }
LAD:;
    if ((s32)mDecodedSize == 0) {
        if (mIsImageOwner) {
            PhotoAllocator* photoAllocator3 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator3 = photoAllocator3->mAllocator;
            vcall<void>(allocator3, 0x4, (s32)mImage);
            mImage = NULL;
            mImageSize = 0;
            if ((s32)mDecodedSize != 0) return true;
        }
        return false;
    }
    return true;
}

// A file that does not fit is encoded again with a quality 10 lower.
bool PhotoJpegEncoder::encode(bool isTwl)
{
    s32 b168[3];
    s32 dateTimeText[5];
    nn::fnd::DateTime dateTime;
    s32 dsiData[3];
    s32 encoder[65];
    s32 thumbnailHeight;
    s32 thumbnailWidth;
    s32 blockHeight;
    s32 isRetry;
    if (mOutput) {
        PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
        nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
        vcall<void>(allocator, 0x4, (s32)mOutput);
        mOutput = NULL;
    }
    mOutputCapacity = 0;
    mOutputSize = 0;
    mOutputCapacity = isTwl ? 0x31FFF : 0x32000;
    PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
    nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
    mOutput = (void*)vcall<s32>(allocator2, 0x0, mOutputCapacity, 32);
    s32 quality = mQuality;
    field<s32>(encoder, 0x100) = (s32)&mMakerNote;
    do {
        isRetry = 0;
        field<u8>(encoder, 0x4) = 0;
        s32 workBufferSize_ = nn::jpeg::JpegMpoEncoder::getWorkBufferSize(isRetry);
        PhotoAllocator* photoAllocator3 = rp::getPhotoAllocator();
        nn::fnd::IAllocator* allocator3 = photoAllocator3->mAllocator;
        void* workBuffer = (void*)vcall<s32>(allocator3, 0x0, workBufferSize_, 32);
        field<s32>(dsiData, 0x8) = (s32)workBuffer;
        ((nn::jpeg::JpegMpoEncoder*)encoder)->initialize(workBuffer, workBufferSize_, 0);
        dateTime = mDateTime;
        ((PhotoTime*)b168)->setByDateTime(&dateTime);
        ((PhotoTime*)b168)->format((const char*)dateTimeText);
        s8 v13 = field<s8>(encoder, 0x4);
        if (v13 != 0) {
            memcpy((void*)((s32)encoder + 0x4C), dateTimeText, 0x14);
            field<u8>(encoder, 0x5F) = 0;
            field<u8>(encoder, 0x82) = 1;
        }
        if (!isTwl) {
            const char* software = mSoftware;
            void* p2 = (void*)field<s32>(encoder, 0x100);
            if (software && v13 != 0) field<s32>(encoder, 0x44) = (s32)software;
            ((nn::jpeg::JpegMpoEncoder*)encoder)->setUserData(p2, 64, 1);
            void* firstUserData = mFirstUserData;
            if (firstUserData) {
                u32 firstUserDataSize = mFirstUserDataSize;
                if ((s32)firstUserDataSize != 0) ((nn::jpeg::JpegMpoEncoder*)encoder)->setFirstUserData(firstUserData, firstUserDataSize);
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
                            goto L82;
                        }
                        if (thumbnailSampling != cJpegSampling_Yuv422) {
                            blockHeight = 0;
                            goto L82;
                        }
                    }
                    blockHeight = 8;
                L82:;
                    s32 widthRest = thumbnailWidth % blockWidth;
                    if (widthRest != 0) {
                        if (widthRest > (s32)((s32)(blockWidth + ((u32)blockWidth >> 0x1F)) >> 1)) {
                            thumbnailWidth -= widthRest;
                        } else {
                            thumbnailWidth = thumbnailWidth + (blockWidth - widthRest);
                            while (thumbnailWidth > 0xA0) {
                                thumbnailWidth -= blockWidth;
                            }
                        }
                    }
                    s32 heightRest = thumbnailHeight % blockHeight;
                    if (heightRest != 0) {
                        if (heightRest > (s32)((s32)(blockHeight + ((u32)blockHeight >> 0x1F)) >> 1)) {
                            thumbnailHeight -= heightRest;
                        } else {
                            thumbnailHeight = thumbnailHeight + (blockHeight - heightRest);
                            while (thumbnailHeight > 0x78) {
                                thumbnailHeight -= blockHeight;
                            }
                        }
                    }
                }
                JpegSampling thumbnailSampling2 = mThumbnailSampling;
                if (field<u8>(encoder, 0x4) != 0) {
                    field<s32>(encoder, 0x14) = thumbnailHeight;
                    field<s32>(encoder, 0x10) = thumbnailWidth;
                    field<u8>(encoder, 0x83) = thumbnailSampling2;
                }
            }
        } else {
            field<s32>(dsiData, 0x0) = 0;
            field<s32>(dsiData, 0x4) = 0;
            if (v13 != 0) field<s32>(encoder, 0x40) = (s32)dsiData;
        }
        JpegPixelFormat pixelFormat = mPixelFormat;
        s32 hasThumbnail = !isTwl ? mHasThumbnail : 1;
        field<s32>(dateTimeText, 0x0) = mSampling;
        field<s32>(dateTimeText, 0x4) = pixelFormat;
        field<s32>(dateTimeText, 0x8) = hasThumbnail;
        field<s32>(b168, 0x8) = quality;
        copy<2>(b168, &mWidth);
        s32 encodedSize = ((nn::jpeg::JpegMpoEncoder*)encoder)->startJpegEncoder(mOutput, mOutputCapacity, mImage, field<s32>(b168, 0x0), field<s32>(b168, 0x4), field<s32>(b168, 0x8), (JpegSampling)field<s32>(dateTimeText, 0x0), (JpegPixelFormat)field<s32>(dateTimeText, 0x4), field<s32>(dateTimeText, 0x8));
        mOutputSize = encodedSize;
        if (encodedSize == 0) {
            s32 error = ((nn::jpeg::JpegMpoEncoder*)encoder)->getError();
            if (error == -9) {
                if (quality <= 1) {
                    quality = -1;
                } else {
                    quality -= 0xA;
                    if (quality < 1) quality = 1;
                }
                if (quality >= 0) {
                    isRetry = 1;
                    goto LD5;
                }
            }
            PhotoAllocator* photoAllocator4 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator4 = photoAllocator4->mAllocator;
            vcall<void>(allocator4, 0x4, (s32)mOutput);
            mOutput = NULL;
            mOutputCapacity = 0;
        }
    LD5:;
        field<u8>(encoder, 0x4) = 0;
        PhotoAllocator* photoAllocator5 = rp::getPhotoAllocator();
        nn::fnd::IAllocator* allocator5 = photoAllocator5->mAllocator;
        vcall<void>(allocator5, 0x4, field<s32>(dsiData, 0x8));
        field<u8>(encoder, 0x4) = 0;
    } while (isRetry != 0);
    u32 outputSize = mOutputSize;
    if ((s32)outputSize != 0) outputSize = 1;
    return outputSize;
}
