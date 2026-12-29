#include "Library/Nw/RenderTargetParts.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/FrameBufferObjectSend.hpp"
#include "Library/Nw/RenderTarget.hpp"
#include "Library/Nw/RenderTargetDescription.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::FrameBufferObject::setFrameBuffer(s32 frameBuffer)
{
    mFrameBuffer = frameBuffer;
    if (frameBuffer == 0) return;
    nw::gfx::getFrameBufferAddresses(frameBuffer, &mColorBuffer, &mDepthBuffer);
}

nw::gfx::RenderTarget::RenderTarget(nw::os::IAllocator* allocator, nn::gr::RenderBuffer* renderBuffer, s32 height, s32 width)
{
    s32 colorFormatValue = 0x8058;
    mAllocator = allocator;
    s32 depthFormatValue = 0x88F0;
    mDescription.mWidth = 0x190;
    mDescription.mHeight = 0xF0;
    mDescription.mColorFormat = colorFormatValue;
    mDescription.mDepthFormat = depthFormatValue;
    field<s32>(this, 0x1C) = 0;
    field<s32>(this, 0x20) = 0;
    mDescription.mColorMemoryArea = 0x20000;
    mDescription.mDepthMemoryArea = 0x30000;
    field<u8>(this, 0x24) = 0;
    mFrameBufferObject.mFrameBuffer = 0;
    mFrameBufferObject.mIsBlock32 = false;
    mFrameBufferObject.mColorBuffer = NULL;
    mFrameBufferObject.mDepthBuffer = NULL;
    mFrameBufferObject.setFrameBuffer(0);
    (f32&)mFrameBufferObject.mColorBuffer = flt(renderBuffer->mColorAddress);
    (f32&)mFrameBufferObject.mDepthBuffer = flt(renderBuffer->mDepthAddress);
    u8 colorFormat = renderBuffer->mColorFormat;
    if (colorFormat != 0) colorFormatValue = colorFormat == 2 ? colorFormatValue - 1 : (colorFormat == 3 ? 0x8D62 : (colorFormat == 4 ? 0x8056 : 0));
    mFrameBufferObject.mColorFormat = colorFormatValue;
    (f32&)mFrameBufferObject.mWidth = flt(renderBuffer->mColorWidth);
    mDescription.mWidth = width;
    mFrameBufferObject.mHeight = renderBuffer->mColorHeight;
    mDescription.mHeight = height;
    u8 depthFormat = renderBuffer->mDepthFormat;
    if (depthFormat == 0) {
        depthFormatValue = 0x81A5;
    } else if (depthFormat == 2) {
        depthFormatValue = 0x81A6;
    } else if (depthFormat != 3) {
        depthFormatValue = 0;
    }
    mFrameBufferObject.mDepthFormat = depthFormatValue;
}

nw::gfx::RenderTarget::~RenderTarget()
{

}

nw::gfx::RenderTargetDescription* nw::gfx::RenderTarget::getDescription()
{
    return &mDescription;
}

nw::gfx::FrameBufferObject* nw::gfx::RenderTarget::getFrameBufferObject()
{
    return &mFrameBufferObject;
}
