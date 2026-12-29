#include "Library/Nn/JpegMpoDecoderTag.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoMpoReader.hpp"
#include "Types.hpp"

PhotoMpoReader::~PhotoMpoReader()
{
    if (mIsImageOwner) {
        if (mImageLeft) {
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            vcall<void>(allocator, 0x4, (s32)mImageLeft);
        }
        if (mImageRight) {
            PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)mImageRight);
        }
    }
    mDecoderBody.mIsInitialized = false;
    PhotoAllocator* photoAllocator3 = rp::getPhotoAllocator();
    nn::fnd::IAllocator* allocator3 = photoAllocator3->mAllocator;
    vcall<void>(allocator3, 0x4, (s32)mWorkBuffer);
    mDecoderBody.mIsInitialized = false;
}

PhotoMpoReader::PhotoMpoReader(void* data, u32 dataSize)
{
    mDecoder = &mDecoderBody;
    mDecoderBody.mIsInitialized = false;
    mWorkBuffer = NULL;
    mData = data;
    mDataSize = dataSize;
    mMinWidth = 0xA0;
    mMinHeight = 0x78;
    mMaxWidth = 0x400;
    mThumbnailMinWidth = 0;
    mMaxHeight = 0x300;
    mThumbnailMinHeight = 0;
    mThumbnailMaxWidth = 0x140;
    mThumbnailMaxHeight = 0xF0;
    mStride = 0;
    mMaxShrinkShift = 2;
    mThumbnailMaxShrinkShift = 2;
    mIsShrinkEnabled = true;
    mIsThumbnailShrinkEnabled = true;
    mIsImageOwner = true;
    mImageLeft = NULL;
    mImageRight = NULL;
    mImageSize = 0;
    mDecodedSize = 0;
    mPixelFormat = (JpegPixelFormat)9;
    mShrinkShift = 0;
    s32 v = nn::jpeg::JpegMpoDecoder::getWorkBufferSize();
    PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
    nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
    void* p = (void*)vcall<s32>(allocator, 0x0, v, 32);
    mWorkBuffer = p;
    mDecoderBody.initialize(p, v);
}
