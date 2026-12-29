#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/JpegSampling.hpp"
#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoFileUtil.hpp"
#include "System/PhotoWriteParam.hpp"
#include "Types.hpp"

PhotoWriteParam::PhotoWriteParam()
{
    mQuality = 0x50;
    mSampling = cJpegSampling_Yuv422;
    mImageLeft = NULL;
    mImageRight = NULL;
    mWidth = 0;
    mHeight = 0;
    mPixelFormat = (JpegPixelFormat)9;
    unk30 = 0.0f;
    mPath = NULL;
    PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
    nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
    const char16* path = (const char16*)vcall<s32>(allocator, 0x0, 0x58, 32);
    mPath = path;
    rp::copyPhotoPathSdmc(path, 0x2C, L"");
    mQuality = 0x50;
    mSampling = cJpegSampling_Yuv422;
}

PhotoWriteParam::~PhotoWriteParam()
{
    vcall<void>(rp::getPhotoAllocator()->mAllocator, 0x4, (s32)mPath);
    vcall<void>(rp::getPhotoAllocator()->mAllocator, 0x4, (s32)mMakerNote); // the parent's part
}
