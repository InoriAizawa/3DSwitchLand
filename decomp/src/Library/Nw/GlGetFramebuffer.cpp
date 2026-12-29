#include "Library/Nw/GlGetFramebuffer.hpp"

#include "Library/Nn/DateTime.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nngx::getFramebufferIntegerv(u32 name, s32* params)
{
    s32 value;
    nngx::FrameBufferState* sFrameBufferState2 = sFrameBufferState;
    nngx::FrameBuffer* boundFrameBuffer = sFrameBufferState2->mBoundFrameBuffer;
    if ((s32)name == 0xD56) {
        nngx::TextureImage* image = boundFrameBuffer->mDepthAttachment.mImage;
        if (!image) goto L17;
        value = image->mBitsPerPixel;
        if (value != 16) {
            s32 v = value;
            s32 v2 = 0x18;
            if (v != v2) {
                v = value;
                v2 = 32;
            }
            if (v != v2) goto L17;
            *params = 0x18;
            return;
        }
    } else if ((s32)name > 0xD56) {
        if ((s32)((s32)name - 0xD56) == 1) {
            nngx::TextureImage* image2 = boundFrameBuffer->mDepthAttachment.mImage;
            if (!image2 || image2->mBitsPerPixel != 32) goto L17;
            value = 8;
        } else if ((s32)((s32)name - 0x7D56) == 0xF50) {
            value = boundFrameBuffer->mId;
        } else {
            if ((s32)((s32)name - 0x8CA6) != 1) return;
            value = (s32)sFrameBufferState2->mBoundRenderBuffer;
            if (value != 0) value = field<s32>(value, 0x40);
        }
    } else {
        if ((s32)((s32)name - 0xD00) != 0x52 && (s32)((s32)name - 0xD52) != 1 && (s32)((s32)name - 0xD52) != 2 && (s32)((s32)name - 0xD52) != 3) return;
        nngx::TextureImage* image3 = boundFrameBuffer->mColorAttachment.mImage;
        if (!image3) goto L17;
        value = field<s32>(image3, name * 4 - 0x3524);
    }
    *params = value;
    return;
L17:;
    *params = 0;
}

nngx::TextureImage* nngx::getColorBuffer()
{
    return sFrameBufferState->mBoundFrameBuffer->mColorAttachment.mImage;
}

nngx::TextureImage* nngx::getDepthBuffer()
{
    return sFrameBufferState->mBoundFrameBuffer->mDepthAttachment.mImage;
}
