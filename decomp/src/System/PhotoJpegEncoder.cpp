#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/JpegSampling.hpp"
#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoJpegEncoder.hpp"
#include "Types.hpp"

PhotoJpegEncoder::PhotoJpegEncoder(void* image, JpegPixelFormat pixelFormat, s32 width, s32 height)
{
    mSampling = cJpegSampling_Yuv422;
    mQuality = 0x50;
    mHasThumbnail = true;
    mThumbnailSampling = cJpegSampling_Yuv422;
    mThumbnailWidth = 0xA0;
    mThumbnailHeight = 0x78;
    mIsFitThumbnail = true;
    field<s32>(this, 0x20) = 0;
    field<s32>(this, 0x24) = 0;
    mFirstUserData = NULL;
    mFirstUserDataSize = 0;
    mSoftware = NULL;
    mIsUniqueIdSet = false;
    nn::fnd::DateTime::getNow(&mDateTime);
    mMakerNote.init();
    mImage = image;
    mPixelFormat = pixelFormat;
    mOutput = NULL;
    mHeight = height;
    mWidth = width;
    mOutputCapacity = 0;
    mOutputSize = 0;
}

PhotoJpegEncoder::~PhotoJpegEncoder()
{
    if (mOutput) {
        PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
        nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
        vcall<void>(allocator, 0x4, (s32)mOutput);
    }
}
