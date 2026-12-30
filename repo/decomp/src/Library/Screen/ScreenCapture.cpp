#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Screen/ScreenCapture.hpp"
#include "Library/Sead/DirectTextureCtr.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sequence/ProductSequence.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::ScreenCapture::ScreenCapture(sead::FrameBufferCtr* upperFrameBuffer, sead::FrameBufferCtr* lowerFrameBuffer, bool isDepth)
{
    sead::DirectTextureCtr* upperSubTexture;
    sead::DirectTextureCtr* lowerTexture;
    sead::DirectTextureCtr* upperMainTexture;
    mUpperMainBuffer = NULL;
    mUpperSubBuffer = NULL;
    mLowerBuffer = NULL;
    mUpperMainTexture = NULL;
    mUpperSubTexture = NULL;
    mLowerTexture = NULL;
    mUpperFrameBuffer = upperFrameBuffer;
    mLowerFrameBuffer = lowerFrameBuffer;
    mIsDepth = isDepth;
    void* p = operator new(0xC);
    if (p) {
        field<s32>(p, 0x0) = 0;
        field<s32>(p, 0x4) = 0;
        field<s32>(p, 0x8) = 0;
    }
    mUpperMainBuffer = (al::ScreenCaptureBuffer*)p;
    void* p2 = operator new(0xC);
    if (p2) {
        field<s32>(p2, 0x0) = 0;
        field<s32>(p2, 0x4) = 0;
        field<s32>(p2, 0x8) = 0;
    }
    mUpperSubBuffer = (al::ScreenCaptureBuffer*)p2;
    void* p3 = operator new(0xC);
    if (p3) {
        field<s32>(p3, 0x0) = 0;
        field<s32>(p3, 0x4) = 0;
        field<s32>(p3, 0x8) = 0;
    }
    mLowerBuffer = (al::ScreenCaptureBuffer*)p3;
    s32 colorWidth = upperFrameBuffer->mRenderBuffer.mColorWidth;
    al::ScreenCaptureBuffer* upperMainBuffer = mUpperMainBuffer;
    s32 mainWidth = 8;
    if (colorWidth > 8) {
        do {
            mainWidth <<= 1;
        } while (colorWidth > mainWidth);
    }
    upperMainBuffer->mWidth = mainWidth;
    s32 colorHeight = upperFrameBuffer->mRenderBuffer.mColorHeight;
    s32 mainHeight = 8;
    if (colorHeight > 8) {
        do {
            mainHeight <<= 1;
        } while (colorHeight > mainHeight);
    }
    upperMainBuffer->mHeight = mainHeight;
    upperMainBuffer->mBuffer = sead::allocFromCurrentHeap(mainWidth * mainHeight << 2, 128);
    upperMainTexture = new sead::DirectTextureCtr();
    field<s32>(upperMainTexture, 0xC) = nngxGetPhysicalAddr(upperMainBuffer->mBuffer);
    field<s32>(upperMainTexture, 0x4) = upperMainBuffer->mWidth;
    field<s32>(upperMainTexture, 0x8) = upperMainBuffer->mHeight;
    field<u8>(upperMainTexture, 0x10) = 0;
    mUpperMainTexture = upperMainTexture;
    s32 colorWidth2 = upperFrameBuffer->mRenderBuffer.mColorWidth;
    al::ScreenCaptureBuffer* upperSubBuffer = mUpperSubBuffer;
    s32 subWidth = 8;
    if (colorWidth2 > 8) {
        do {
            subWidth <<= 1;
        } while (colorWidth2 > subWidth);
    }
    upperSubBuffer->mWidth = subWidth;
    s32 colorHeight2 = upperFrameBuffer->mRenderBuffer.mColorHeight;
    s32 subHeight = 8;
    if (colorHeight2 > 8) {
        do {
            subHeight <<= 1;
        } while (colorHeight2 > subHeight);
    }
    upperSubBuffer->mHeight = subHeight;
    upperSubBuffer->mBuffer = sead::allocFromCurrentHeap(subWidth * subHeight << 2, 128);
    upperSubTexture = new sead::DirectTextureCtr();
    field<s32>(upperSubTexture, 0xC) = nngxGetPhysicalAddr(upperSubBuffer->mBuffer);
    field<s32>(upperSubTexture, 0x4) = upperSubBuffer->mWidth;
    field<s32>(upperSubTexture, 0x8) = upperSubBuffer->mHeight;
    field<u8>(upperSubTexture, 0x10) = 0;
    mUpperSubTexture = upperSubTexture;
    s32 colorWidth3 = lowerFrameBuffer->mRenderBuffer.mColorWidth;
    al::ScreenCaptureBuffer* lowerBuffer = mLowerBuffer;
    s32 lowerWidth = 8;
    if (colorWidth3 > 8) {
        do {
            lowerWidth <<= 1;
        } while (colorWidth3 > lowerWidth);
    }
    lowerBuffer->mWidth = lowerWidth;
    s32 colorHeight3 = lowerFrameBuffer->mRenderBuffer.mColorHeight;
    s32 lowerHeight = 8;
    if (colorHeight3 > 8) {
        do {
            lowerHeight <<= 1;
        } while (colorHeight3 > lowerHeight);
    }
    lowerBuffer->mHeight = lowerHeight;
    lowerBuffer->mBuffer = sead::allocFromCurrentHeap(lowerWidth * lowerHeight << 2, 128);
    lowerTexture = new sead::DirectTextureCtr();
    field<s32>(lowerTexture, 0xC) = nngxGetPhysicalAddr(lowerBuffer->mBuffer);
    field<s32>(lowerTexture, 0x4) = lowerBuffer->mWidth;
    field<s32>(lowerTexture, 0x8) = lowerBuffer->mHeight;
    field<u8>(lowerTexture, 0x10) = 0;
    mLowerTexture = lowerTexture;
}

void al::ScreenCapture::drawUpperMain(sead::Viewport* viewport)
{
    sead::Vector3f vector;
    s32* p = &mUpperFrameBuffer->mRenderBuffer.mColorWidth;
    sead::DirectTextureCtr* upperMainTexture = mUpperMainTexture;
    f32 x = (f32)*p;
    f32 x2 = (f32)p[1];
    s32 v = upperMainTexture->getWidth();
    sead::DirectTextureCtr* upperMainTexture2 = mUpperMainTexture;
    s32 height = upperMainTexture2->getHeight();
    sead::GraphicsCtr* sGraphics2 = sGraphics;
    sGraphics2->setCullingModeImpl_(1);
    sGraphics2->setDepthTestEnableImpl_(false);
    sGraphics2->setDepthWriteEnableImpl_(false);
    sGraphics2->setBlendEnableImpl_(false);
    sGraphics2->setAlphaTestEnableImpl_(false);
    sGraphics2->setStencilTestEnableImpl_(false);
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
    al::drawCapturedTexture(viewport, mUpperMainTexture, vector, x, x2, 0.0f, ((f32)height - x2) / (f32)height, x / (f32)v, x2 / (f32)height);
}
