#include "Library/Sead/FrameBufferCtr.hpp"

#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/ByamlStringTableIter.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::FrameBufferCtr::FrameBufferCtr(nn::gr::RenderBuffer* renderBuffer, sead::Vector2f* virtualSize, void* a3, f32 x, f32 y, f32 width, f32 height)
{
    mVirtualSize = *virtualSize;
    if (x < x + width) {
        mMinX = x;
        mMaxX = x + width;
    } else {
        mMinX = x + width;
        mMaxX = x;
    }
    if (y < y + height) {
        mMinY = y;
        mMaxY = y + height;
    } else {
        mMinY = y + height;
        mMaxY = y;
    }
    memcpy(&mRenderBuffer, renderBuffer, 0x48);
    mRenderBuffer.mColorAddress = renderBuffer->mColorAddress;
    mRenderBuffer.mColorFormat = renderBuffer->mColorFormat;
    mRenderBuffer.mIsBlock32 = renderBuffer->mIsBlock32;
    mRenderBuffer.mColorWidth = renderBuffer->mColorWidth;
    mRenderBuffer.mColorHeight = renderBuffer->mColorHeight;
    memcpy(&mRenderBuffer.mClearColor, &renderBuffer->mClearColor, 16);
    mRenderBuffer.mDepthAddress = renderBuffer->mDepthAddress;
    mRenderBuffer.mDepthFormat = renderBuffer->mDepthFormat;
    mRenderBuffer.mDepthWidth = renderBuffer->mDepthWidth;
    mRenderBuffer.mDepthHeight = renderBuffer->mDepthHeight;
    mRenderBuffer.mClearDepth = renderBuffer->mClearDepth;
    mRenderBuffer.mClearStencil = renderBuffer->mClearStencil;
    mRenderBuffer.mWidth = renderBuffer->mWidth;
    mRenderBuffer.mHeight = renderBuffer->mHeight;
}

u32* nn::gr::RenderBuffer::makeBindCommand(u32* command, u32 flags, bool addsFlush)
{
    if (addsFlush) {
        *command = 1;
        command[1] = 0xF0111;
        command[2] = 1;
        command[3] = 0xF0111 & ~1;
        command = &command[4];
    }
    if ((s32)(flags & 1) != 0) {
        u8 colorFormat = mColorFormat;
        *command = (colorFormat != 0 ? 0 : 2) | colorFormat << 16;
        command[1] = 0xF0117;
        command[2] = (u32)nngxGetPhysicalAddr((void*)mColorAddress) >> 3;
        command[3] = 0xF011D;
        command = &command[4];
    }
    if ((s32)(flags & 6) != 0) {
        *command = mDepthFormat;
        command[1] = 0xF0116;
        command[2] = (u32)nngxGetPhysicalAddr((void*)mDepthAddress) >> 3;
        command[3] = 0xF011C;
        command = &command[4];
    }
    *command = mWidth | ((mHeight << 0xC) - 0x1000 | 0x1000000);
    command[1] = 0xF011E;
    command[2] = mWidth | ((mHeight << 0xC) - 0x1000 | 0x1000000);
    command[3] = 0xF006E;
    command[4] = 1;
    command[5] = 0xF0111;
    command[6] = 1;
    command[7] = 0xF0111 & ~1;
    return &command[8];
}

void sead::FrameBufferCtr::bindImpl_()
{
    s32 commandPointer;
    if ((s32)sBoundRenderBuffer.mColorAddress != (s32)mRenderBuffer.mColorAddress || sBoundRenderBuffer.mColorFormat != mRenderBuffer.mColorFormat || sBoundRenderBuffer.mIsBlock32 != mRenderBuffer.mIsBlock32 || sBoundRenderBuffer.mColorWidth != mRenderBuffer.mColorWidth || sBoundRenderBuffer.mColorHeight != mRenderBuffer.mColorHeight || (s32)sBoundRenderBuffer.mDepthAddress != (s32)mRenderBuffer.mDepthAddress || sBoundRenderBuffer.mDepthFormat != mRenderBuffer.mDepthFormat || sBoundRenderBuffer.mDepthWidth != mRenderBuffer.mDepthWidth || sBoundRenderBuffer.mDepthHeight != mRenderBuffer.mDepthHeight || sBoundRenderBuffer.mWidth != mRenderBuffer.mWidth || sBoundRenderBuffer.mHeight != mRenderBuffer.mHeight) {
        nngxGetCmdlistParameteri(0x208, &commandPointer);
        u32* commandBegin = (u32*)commandPointer;
        u32* commandEnd = mRenderBuffer.makeBindCommand(commandBegin, 7, true);
        commandPointer = (s32)commandEnd;
        nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)commandBegin) & ~3);
        sBoundRenderBuffer.mColorAddress = mRenderBuffer.mColorAddress;
        sBoundRenderBuffer.mColorFormat = mRenderBuffer.mColorFormat;
        sBoundRenderBuffer.mIsBlock32 = mRenderBuffer.mIsBlock32;
        sBoundRenderBuffer.mColorWidth = mRenderBuffer.mColorWidth;
        sBoundRenderBuffer.mColorHeight = mRenderBuffer.mColorHeight;
        memcpy((void*)data_0041E238, &mRenderBuffer.mClearColor, 16);
        sBoundRenderBuffer.mDepthAddress = mRenderBuffer.mDepthAddress;
        sBoundRenderBuffer.mDepthFormat = mRenderBuffer.mDepthFormat;
        sBoundRenderBuffer.mDepthWidth = mRenderBuffer.mDepthWidth;
        sBoundRenderBuffer.mDepthHeight = mRenderBuffer.mDepthHeight;
        sBoundRenderBuffer.mClearDepth = mRenderBuffer.mClearDepth;
        sBoundRenderBuffer.mClearStencil = mRenderBuffer.mClearStencil;
        sBoundRenderBuffer.mWidth = mRenderBuffer.mWidth;
        sBoundRenderBuffer.mHeight = mRenderBuffer.mHeight;
    }
}
