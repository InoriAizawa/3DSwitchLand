#include "Library/Nw/RenderContextTarget.hpp"

#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nw/FrameBufferObjectSend.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/RenderContext.hpp"
#include "Library/Nw/RenderTarget.hpp"
#include "Library/Nw/RenderTargetDescription.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sRenderTargetWidth;
extern s32 sRenderTargetHeight;

void nw::gfx::RenderContext::setRenderTargetWithViewport(nw::gfx::RenderTarget* renderTarget, const nw::gfx::ViewportRect& viewport)
{
    u32 commands[8];
    mRenderTarget = renderTarget;
    if (renderTarget) {
        nw::gfx::sendFrameBufferObject(renderTarget->getFrameBufferObject());
        nw::gfx::RenderTarget* renderTarget2 = mRenderTarget;
        nw::gfx::RenderTargetDescription* description = renderTarget2->getDescription();
        s32 width = description->mWidth;
        nw::gfx::RenderTarget* renderTarget3 = mRenderTarget;
        nw::gfx::RenderTargetDescription* heightDescription = renderTarget3->getDescription();
        s32 height = heightDescription->mHeight;
        sRenderTargetWidth = width;
        sRenderTargetHeight = height;
        s32 left = (u16)toUInt(viewport.mLeft);
        s32 top = (u16)toUInt(viewport.mTop);
        commands[0] = 0;
        commands[1] = 0;
        commands[2] = 0;
        commands[3] = 0;
        commands[4] = 0;
        commands[5] = 0;
        commands[6] = 0;
        commands[7] = 0;
        s32 halfWidthBits = bits((viewport.mRight - viewport.mLeft) * 0.5f);
        s32 halfWidthCommand = halfWidthBits & (s32)0x80000000;
        if (halfWidthCommand != 0) halfWidthCommand = 0x800000;
        s32 halfWidthExponent = halfWidthBits & 0x7FFFFFFF;
        if (halfWidthExponent != 0) halfWidthExponent = (s32)((u32)(halfWidthBits << 1) >> 0x18) - 64;
        if (halfWidthExponent >= 0) halfWidthCommand = halfWidthExponent <= 0x7F ? (s32)(halfWidthCommand | (u32)(halfWidthBits & 0x7FFFFF) >> 7 | (halfWidthExponent & 0x7F) << 16) : 0x7F0000;
        commands[0] = halfWidthCommand;
        commands[1] = (s32)(s32)0x803F0041;
        s32 inverseHalfWidthBits = bits(2.0f / (viewport.mRight - viewport.mLeft));
        s32 inverseHalfWidthCommand = inverseHalfWidthBits & (s32)0x80000000;
        if (inverseHalfWidthCommand != 0) inverseHalfWidthCommand = 0x40000000;
        s32 v10 = (u32)(inverseHalfWidthBits << 1) >> 0x18;
        s32 inverseHalfWidthExponent = inverseHalfWidthBits & 0x7FFFFFFF;
        if (inverseHalfWidthExponent != 0) {
            inverseHalfWidthExponent = v10 - 64;
            if (v10 - 64 < 0) goto L57;
            if (inverseHalfWidthExponent > 0x7F) {
                inverseHalfWidthCommand = 0x3F800000;
                goto L57;
            }
        }
        inverseHalfWidthCommand = inverseHalfWidthCommand | inverseHalfWidthBits & 0x7FFFFF | (inverseHalfWidthExponent & 0x7F) << 0x17;
    L57:;
        commands[2] = inverseHalfWidthCommand << 1;
        s32 halfHeightBits = bits((viewport.mBottom - viewport.mTop) * 0.5f);
        s32 halfHeightCommand = halfHeightBits & (s32)0x80000000;
        if (halfHeightCommand != 0) halfHeightCommand = 0x800000;
        s32 halfHeightExponent = halfHeightBits & 0x7FFFFFFF;
        if (halfHeightExponent != 0) halfHeightExponent = (s32)((u32)(halfHeightBits << 1) >> 0x18) - 64;
        if (halfHeightExponent >= 0) halfHeightCommand = halfHeightExponent <= 0x7F ? (s32)(halfHeightCommand | (u32)(halfHeightBits & 0x7FFFFF) >> 7 | (halfHeightExponent & 0x7F) << 16) : 0x7F0000;
        commands[3] = halfHeightCommand;
        s32 inverseHalfHeightBits = bits(2.0f / (viewport.mBottom - viewport.mTop));
        s32 inverseHalfHeightCommand = inverseHalfHeightBits & (s32)0x80000000;
        if (inverseHalfHeightCommand != 0) inverseHalfHeightCommand = 0x40000000;
        s32 v17 = (u32)(inverseHalfHeightBits << 1) >> 0x18;
        s32 inverseHalfHeightExponent = inverseHalfHeightBits & 0x7FFFFFFF;
        if (inverseHalfHeightExponent != 0) {
            inverseHalfHeightExponent = v17 - 64;
            if (v17 - 64 < 0) goto L84;
            if (inverseHalfHeightExponent > 0x7F) {
                inverseHalfHeightCommand = 0x3F800000;
                goto L84;
            }
        }
        inverseHalfHeightCommand = inverseHalfHeightCommand | inverseHalfHeightBits & 0x7FFFFF | (inverseHalfHeightExponent & 0x7F) << 0x17;
    L84:;
        commands[7] = 0xF0068;
        commands[4] = inverseHalfHeightCommand << 1;
        commands[6] = left | top << 16;
        sCommandPointer = nw::gfx::copyCommands8(sCommandPointer, (u32*)commands);
        f32 near = viewport.mNear;
        f32 far = viewport.mFar;
        if (near > 1.0f) {
            near = 1.0f;
        } else if (near < 0.0f) {
            near = 0.0f;
        }
        sViewportNear = near;
        if (far > 1.0f) {
            far = 1.0f;
        } else if (far < 0.0f) {
            far = 0.0f;
        }
        sViewportFar = far;
        s32 depthScaleBits = bits(near - far);
        s32 depthScaleCommand = depthScaleBits & (s32)0x80000000;
        if (depthScaleCommand != 0) depthScaleCommand = 0x800000;
        s32 depthScaleExponent = depthScaleBits & 0x7FFFFFFF;
        if (depthScaleExponent != 0) depthScaleExponent = (s32)((u32)(depthScaleBits << 1) >> 0x18) - 64;
        if (depthScaleExponent >= 0) depthScaleCommand = depthScaleExponent <= 0x7F ? (s32)(depthScaleCommand | (u32)(depthScaleBits & 0x7FFFFF) >> 7 | (depthScaleExponent & 0x7F) << 16) : 0x7F0000;
        sDepthScaleCommand = depthScaleCommand;
        nw::gfx::RenderTarget* renderTarget4 = mRenderTarget;
        nw::gfx::RenderTargetDescription* depthDescription = renderTarget4->getDescription();
        sDepthFormat = depthDescription->mDepthFormat;
    }
}
