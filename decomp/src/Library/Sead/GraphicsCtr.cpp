#include "Library/Sead/GraphicsCtr.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Light/LightParam.hpp"
#include "Library/Nn/AlphaTest.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/CullFace.hpp"
#include "Library/Nn/DepthTest.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/RenderState.hpp"
#include "Library/Nn/StencilTest.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/ByamlStringTableIter.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003DA9AC[];

sead::GraphicsCtr::GraphicsCtr()
{
    mOwnerThread = 0;
    mLockCount = 0;
    mViewport.mX = 0;
    mViewport.mHeight = 0x140;
    mViewport.mY = 0;
    mViewport.mWidth = 0xF0;
    mScissor.mIsEnabled = true;
    mScissor.mX = 0;
    mScissor.mHeight = 0x140;
    mScissor.mScreenWidth = 0x100;
    mScissor.mScreenHeight = 0x140;
    mScissor.mY = 0;
    mScissor.mWidth = 0xF0;
}

sead::GraphicsCtr* sead::GraphicsCtr::constructBase_()
{
    new (this) sead::IDisposer();
    mOwnerThread = 0;
    field<s32>(this, 0x0) = (s32)data_003DA9AC;
    mLockCount = 0;
    new (&mCriticalSection) sead::CriticalSection();
    return this;
}

// Flag 1 clears the color, 2 the depth, 4 the stencil.
void nn::gr::RenderBuffer::clear(u32 flags, bool splitsCommandList)
{
    f32 a;
    s32 depthSize;
    s32 depthData;
    s32 depthBits;
    f32 clearDepth;
    u8 depthFormat;
    s32 colorSize = 0;
    f32 x = 1.0f;
    s32 colorBits = colorSize;
    s32 colorData = colorSize;
    if ((s32)(flags & 1) == 0) {
        depthSize = 0;
        depthData = depthSize;
        depthBits = depthSize;
        if ((s32)(flags & 6) == 0) {
            if ((s32)(flags & 3) == 0) return;
            goto LF5;
        }
    } else {
        f32 r = mClearColor.r;
        if (r < 0.0f) {
            r = 0.0f;
        } else if (r > 1.0f) {
            r = x;
        }
        f32 g = mClearColor.g;
        s32 red = (u8)toUInt(0.5f + r * 255.0f);
        if (g < 0.0f) {
            g = 0.0f;
        } else if (g > 1.0f) {
            g = x;
        }
        f32 b = mClearColor.b;
        s32 green = (u8)toUInt(0.5f + g * 255.0f);
        if (b < 0.0f) {
            b = 0.0f;
        } else if (b > 1.0f) {
            b = x;
        }
        u8 colorFormat = mColorFormat;
        s32 blue = (u8)toUInt(0.5f + b * 255.0f);
        if (colorFormat != 0) {
            if (colorFormat != 2) {
                if (colorFormat != 3) {
                    if (colorFormat != 4) {
                        depthSize = 0;
                        depthData = depthSize;
                        depthBits = depthSize;
                        if ((s32)(flags & 6) == 0) {
                            if ((s32)(flags & 3) == 0) return;
                            goto LF5;
                        }
                    } else {
                        a = mClearColor.a;
                        if (a < 0.0f) {
                            colorBits = 16;
                            colorSize = mColorWidth * mColorHeight << 1;
                            colorData = (u32)red >> 4 << 0xC | (u32)green >> 4 << 8 | blue & ~0xF | (u8)toUInt(0.5f + 0.0f * 255.0f) >> 4;
                            depthSize = 0;
                            depthData = depthSize;
                            depthBits = depthSize;
                            if ((s32)(flags & 6) == 0) {
                                if ((s32)(flags & 3) == 0) return;
                                goto LF5;
                            }
                        } else if (a > 1.0f) {
                            colorBits = 16;
                            colorSize = mColorWidth * mColorHeight << 1;
                            colorData = (u32)red >> 4 << 0xC | (u32)green >> 4 << 8 | blue & ~0xF | (u8)toUInt(0.5f + x * 255.0f) >> 4;
                            depthSize = 0;
                            depthData = depthSize;
                            depthBits = depthSize;
                            if ((s32)(flags & 6) == 0) {
                                if ((s32)(flags & 3) == 0) return;
                                goto LF5;
                            }
                        } else {
                            colorBits = 16;
                            colorSize = mColorWidth * mColorHeight << 1;
                            colorData = (u32)red >> 4 << 0xC | (u32)green >> 4 << 8 | blue & ~0xF | (u8)toUInt(0.5f + a * 255.0f) >> 4;
                            depthSize = 0;
                            depthData = depthSize;
                            depthBits = depthSize;
                            if ((s32)(flags & 6) == 0) {
                                if ((s32)(flags & 3) == 0) return;
                                goto LF5;
                            }
                        }
                    }
                } else {
                    colorBits = 16;
                    colorData = (u32)red >> 3 << 0xB | (u32)green >> 2 << 5 | (u32)blue >> 3;
                    colorSize = mColorWidth * mColorHeight << 1;
                    depthSize = 0;
                    depthData = depthSize;
                    depthBits = depthSize;
                    if ((s32)(flags & 6) == 0) {
                        if ((s32)(flags & 3) == 0) return;
                        goto LF5;
                    }
                }
            } else {
                f32 a3 = mClearColor.a;
                if (a3 < 0.0f) {
                    a3 = 0.0f;
                } else if (a3 > 1.0f) {
                    a3 = x;
                }
                colorBits = 16;
                colorSize = mColorWidth * mColorHeight << 1;
                colorData = (u32)red >> 3 << 0xB | (u32)green >> 3 << 6 | (u32)blue >> 3 << 1 | ((u8)toUInt(0.5f + a3 * 255.0f) <= 0x7F ? 0 : 1);
                depthSize = 0;
                depthData = depthSize;
                depthBits = depthSize;
                if ((s32)(flags & 6) == 0) {
                    if ((s32)(flags & 3) == 0) return;
                    goto LF5;
                }
            }
        } else {
            f32 a4 = mClearColor.a;
            if (a4 < 0.0f) {
                colorBits = 32;
                colorSize = mColorWidth * mColorHeight << 2;
                colorData = red << 0x18 | green << 16 | blue << 8 | (u8)toUInt(0.5f + 0.0f * 255.0f);
                depthSize = 0;
                depthData = depthSize;
                depthBits = depthSize;
                if ((s32)(flags & 6) == 0) {
                    if ((s32)(flags & 3) == 0) return;
                    goto LF5;
                }
            } else if (a4 > 1.0f) {
                colorBits = 32;
                colorSize = mColorWidth * mColorHeight << 2;
                colorData = red << 0x18 | green << 16 | blue << 8 | (u8)toUInt(0.5f + x * 255.0f);
                depthSize = 0;
                depthData = depthSize;
                depthBits = depthSize;
                if ((s32)(flags & 6) == 0) {
                    if ((s32)(flags & 3) == 0) return;
                    goto LF5;
                }
            } else {
                colorBits = 32;
                colorSize = mColorWidth * mColorHeight << 2;
                colorData = red << 0x18 | green << 16 | blue << 8 | (u8)toUInt(0.5f + a4 * 255.0f);
                depthSize = 0;
                depthData = depthSize;
                depthBits = depthSize;
                if ((s32)(flags & 6) == 0) {
                    if ((s32)(flags & 3) == 0) return;
                    goto LF5;
                }
            }
        }
    }
    clearDepth = mClearDepth;
    if (clearDepth <= 1.0f) {
        x = 0.0f;
        if (!(clearDepth < x)) x = clearDepth;
    }
    mClearDepth = x;
    depthFormat = mDepthFormat;
    if (depthFormat != 3) {
        if (depthFormat != 0) {
            if (depthFormat != 2) {
                if ((s32)(flags & 3) == 0) return;
            } else {
                s32 v10 = mDepthWidth * mDepthHeight;
                depthSize = v10 * 3;
                s32 v11 = bits(x);
                if (x <= 0.0f) {
                    depthBits = 0x18;
                    depthData = 0;
                    if ((s32)(flags & 3) == 0) return;
                } else if (0xFF == (s32)((u32)(v11 << 1) >> 0x18)) {
                    depthBits = 0x18;
                    depthData = 0;
                    if ((s32)(flags & 3) == 0) return;
                } else {
                    f32 x2 = x * 16777216.0f;
                    if (x2 < 16777216.0f) {
                        depthBits = 0x18;
                        depthData = toUInt(x2);
                        if ((s32)(flags & 3) == 0) return;
                    } else {
                        depthBits = 0x18;
                        depthData = 0xFFFFFF;
                        if ((s32)(flags & 3) == 0) return;
                    }
                }
            }
        } else {
            depthSize = mDepthWidth * mDepthHeight << 1;
            s32 v12 = bits(x);
            if (x <= 0.0f) {
                depthBits = 16;
                depthData = 0;
                if ((s32)(flags & 3) == 0) return;
            } else if (0xFF == (s32)((u32)(v12 << 1) >> 0x18)) {
                depthBits = 16;
                depthData = 0;
                if ((s32)(flags & 3) == 0) return;
            } else {
                f32 x3 = x * 65536.0f;
                if (x3 < 65536.0f) {
                    depthBits = 16;
                    depthData = toUInt(x3);
                    if ((s32)(flags & 3) == 0) return;
                } else {
                    depthBits = 16;
                    depthData = 0xFFFF;
                    if ((s32)(flags & 3) == 0) return;
                }
            }
        }
    } else {
        depthSize = mDepthWidth * mDepthHeight << 2;
        s32 v13 = bits(x);
        if (x <= 0.0f) {
            depthBits = 32;
            depthData = 0 | mClearStencil << 0x18;
            if ((s32)(flags & 3) == 0) return;
        } else if (0xFF == (s32)((u32)(v13 << 1) >> 0x18)) {
            depthBits = 32;
            depthData = 0 | mClearStencil << 0x18;
            if ((s32)(flags & 3) == 0) return;
        } else {
            f32 x4 = x * 16777216.0f;
            if (x4 < 16777216.0f) {
                depthBits = 32;
                depthData = toUInt(x4) | mClearStencil << 0x18;
                if ((s32)(flags & 3) == 0) return;
            } else {
                depthBits = 32;
                depthData = 0xFFFFFF | mClearStencil << 0x18;
                if ((s32)(flags & 3) == 0) return;
            }
        }
    }
LF5:;
    if (splitsCommandList) nngxSplitDrawCmdlist();
    u32 depthAddress = flags & 6;
    u32 v16 = depthAddress;
    if ((s32)v16 != 0) depthAddress = mDepthAddress;
    u32 v17 = depthAddress;
    s32 v18 = depthSize;
    s32 v19 = depthData;
    s32 v20 = depthBits;
    u32 colorAddress = flags & 1;
    if ((s32)colorAddress != 0) colorAddress = mColorAddress;
    nngxAddMemoryFillCommand(colorAddress, colorSize, colorData, colorBits, v17, v18, v19, v20);
}

u32* nn::gr::StencilTest::makeCommand(u32* command, bool updatesAccess)
{
    bool isEnabled = mIsEnabled;
    u8 function = mFunction;
    u8 writeMask = mWriteMask;
    s32 reference = mReference;
    if (isEnabled) isEnabled = true;
    *command = isEnabled | function << 4 | writeMask << 8 | reference << 16 | mMask << 0x18;
    command[1] = 0xF0105;
    command[2] = mDepthFailOperation << 4 | mDepthPassOperation << 8 | mFailOperation;
    command[3] = 0xF0106;
    if (!updatesAccess) return &command[4];
    return mRenderState->mFrameBufferAccess.makeCommand(&command[4], true);
}

void nngxWaitVSync(s32 display)
{
    s32 sUpperVBlankCount2 = sUpperVBlankCount;
    s32 sLowerVBlankCount2 = sLowerVBlankCount;
    for (;;) {
        if (display == 0x400) {
            if (sUpperVBlankCount2 != sUpperVBlankCount) break;
        } else if (display - 0x400 == 1) {
            if (sLowerVBlankCount2 != sLowerVBlankCount) break;
        } else if (display - 0x401 == 1 && sUpperVBlankCount2 != sUpperVBlankCount && sLowerVBlankCount2 != sLowerVBlankCount) {
            break;
        }
        nn::gxlow::waitInterrupt();
    }
}

u32* nn::gr::DepthTest::makeCommand(u32* command, bool updatesAccess)
{
    bool isEnabled = mIsEnabled;
    u8 function = mFunction;
    s32 enableBit = isEnabled;
    nn::gr::RenderState* renderState = mRenderState;
    if (isEnabled) enableBit = 1;
    s32 v2 = enableBit | function << 4;
    u8 colorMask = renderState->mColorMask;
    s32 redWrite = colorMask & 1;
    s32 v4 = redWrite;
    if (v4 != 0) redWrite = 0x100;
    s32 v5 = v2 | redWrite;
    s32 greenWrite = colorMask & 2;
    s32 v6 = (((u32)(isEnabled) < (u32)0) != 0);
    s32 v8 = greenWrite;
    if (v8 != 0) greenWrite = 0x200;
    s32 v9 = v5 | greenWrite;
    s32 blueWrite = colorMask & 4;
    s32 v11 = blueWrite;
    if (v11 != 0) blueWrite = 0x400;
    s32 alphaWrite = colorMask & 8;
    s32 v13 = blueWrite | v9;
    if (alphaWrite != 0) alphaWrite = 0x800;
    s32 v14 = v13 | alphaWrite;
    s32 isWriteEnabled = mIsWriteEnabled;
    if (isWriteEnabled != 0) isWriteEnabled = 0x1000;
    *command = isWriteEnabled | v14;
    command[1] = 0xF0107;
    if (!updatesAccess) return &command[2];
    return mRenderState->mFrameBufferAccess.makeCommand(&command[2], true);
}

void sead::GraphicsCtr::initializeImpl_()
{

}

void sead::GraphicsCtr::setScissorImpl_(f32 x, f32 y, f32 width, f32 height)
{
    s32 command;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    s32 screenWidth = sBoundRenderBuffer.mWidth;
    s32 screenHeight = sBoundRenderBuffer.mHeight;
    mScissor.mX = toInt(x);
    mScissor.mY = toInt(y);
    mScissor.mWidth = toInt(width);
    mScissor.mHeight = toInt(height);
    mScissor.mScreenWidth = screenWidth;
    mScissor.mScreenHeight = screenHeight;
    u32* commandEnd = mScissor.makeCommand(command2);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::setViewportImpl_(f32 x, f32 y, f32 width, f32 height)
{
    s32 command;
    mViewport.mX = toInt(x);
    mViewport.mY = toInt(y);
    mViewport.mWidth = toInt(width);
    mViewport.mHeight = toInt(height);
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    u32* commandEnd = mViewport.makeCommand(command2);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::setDepthFuncImpl_(s32 func)
{
    s32 command;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    mRenderState.mDepthTest.mFunction = func;
    u32* commandEnd = mRenderState.mDepthTest.makeCommand(command2, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::waitForVBlankImpl_()
{
    nngxWaitVSync(0x402);
}

void sead::GraphicsCtr::setBlendEnableImpl_(bool isEnabled)
{
    s32 command;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    mRenderState.mBlend.mIsEnabled = isEnabled;
    u32* commandEnd = mRenderState.mBlend.makeCommand(command2, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::setBlendFactorImpl_(s32 srcRgb, s32 dstRgb, s32 srcAlpha, s32 dstAlpha)
{
    s32 command;
    command = srcAlpha;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    mRenderState.mBlend.mSrcFactorRgb = srcRgb;
    mRenderState.mBlend.mDstFactorRgb = dstRgb;
    mRenderState.mBlend.mSrcFactorAlpha = srcAlpha;
    mRenderState.mBlend.mDstFactorAlpha = dstAlpha;
    u32* commandEnd = mRenderState.mBlend.makeCommand(command2, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::setCullingModeImpl_(s32 mode)
{
    s32 command;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    s32 v3 = 16;
    if (mode + v3 == 0) {
        mRenderState.mCullFace.mIsEnabled = false;
    } else {
        v3 = 0xF;
    }
    if (mode + v3 != 0 && (mode == 0 || mode == 1)) {
        mRenderState.mCullFace.mIsEnabled = true;
        mRenderState.mCullFace.mCulledFace = mode;
    }
    u32* commandEnd = mRenderState.mCullFace.makeCommand(command2, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::lockImpl_()
{

}

void sead::GraphicsCtr::setBlendEquationImpl_(s32 rgb, s32 alpha)
{
    s32 command;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    mRenderState.mBlend.mEquationRgb = rgb;
    mRenderState.mBlend.mEquationAlpha = alpha;
    u32* commandEnd = mRenderState.mBlend.makeCommand(command2, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::setStencilTestOpImpl_(s32 fail, s32 depthFail, s32 depthPass)
{
    s32 command;
    command = depthPass;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    mRenderState.mStencilTest.mFailOperation = fail;
    mRenderState.mStencilTest.mDepthFailOperation = depthFail;
    mRenderState.mStencilTest.mDepthPassOperation = depthPass;
    u32* commandEnd = mRenderState.mStencilTest.makeCommand(command2, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::unlockImpl_()
{

}

void sead::GraphicsCtr::setAlphaTestEnableImpl_(bool isEnabled)
{
    s32 command;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    mRenderState.mAlphaTest.mIsEnabled = isEnabled;
    u32* commandEnd = mRenderState.mAlphaTest.makeCommand(command2, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::setDepthTestEnableImpl_(bool isEnabled)
{
    s32 command;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    mRenderState.mDepthTest.mIsEnabled = isEnabled;
    u32* commandEnd = mRenderState.mDepthTest.makeCommand(command2, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::setStencilTestFuncImpl_(s32 func, s32 ref, s32 mask)
{
    s32 command;
    command = mask;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    mRenderState.mStencilTest.mReference = ref;
    mRenderState.mStencilTest.mMask = mask;
    mRenderState.mStencilTest.mFunction = func;
    u32* commandEnd = mRenderState.mStencilTest.makeCommand(command2, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::setDepthWriteEnableImpl_(bool isEnabled)
{
    s32 command;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    mRenderState.mDepthTest.mIsWriteEnabled = isEnabled;
    u32* commandEnd = mRenderState.mDepthTest.makeCommand(command2, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::setStencilTestEnableImpl_(bool isEnabled)
{
    s32 command;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    mRenderState.mStencilTest.mIsEnabled = isEnabled;
    mRenderState.mStencilTest.mWriteMask = isEnabled ? 0xFF : 0;
    u32* commandEnd = mRenderState.mStencilTest.makeCommand(command2, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::GraphicsCtr::setBlendConstantColorImpl_(const sead::Color4f& color)
{
    s32 command;
    s32 color4u8[1];
    nngxGetCmdlistParameteri(0x208, &command);
    ((sead::Color4u8*)color4u8)->a = 0xFF;
    ((sead::Color4u8*)color4u8)->b = 0;
    ((sead::Color4u8*)color4u8)->g = 0;
    ((sead::Color4u8*)color4u8)->r = 0;
    s32 command2 = command;
    ((sead::Color4u8*)color4u8)->setf(color.r, color.g, color.b, color.a);
    mRenderState.mBlend.mConstantRed = ((sead::Color4u8*)color4u8)->r;
    mRenderState.mBlend.mConstantGreen = ((sead::Color4u8*)color4u8)->g;
    mRenderState.mBlend.mConstantBlue = ((sead::Color4u8*)color4u8)->b;
    mRenderState.mBlend.mConstantAlpha = ((sead::Color4u8*)color4u8)->a;
    u32* commandEnd = mRenderState.mBlend.makeCommand((u32*)command, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -command2) & ~3);
}

void sead::GraphicsCtr::clearImpl_(u32 flags, const sead::Color4f& color, s32 stencil, f32 depth)
{
    s32 bufferFlags = (s32)(flags & 1) != 0 ? 1 : 0;
    if ((s32)(flags & 2) != 0) bufferFlags |= 2;
    if ((s32)(flags & 4) != 0) bufferFlags |= 4;
    memcpy((void*)data_0041E238, &color, 16);
    sBoundRenderBuffer.mClearDepth = depth;
    sBoundRenderBuffer.mClearStencil = stencil;
    nngx::splitDrawCmdlistIfUsed();
    sBoundRenderBuffer.clear(bufferFlags, false);
}

sead::GraphicsCtr::~GraphicsCtr()
{

}

u32* nn::gr::CullFace::makeCommand(u32* command, bool updatesAccess)
{
    s32 cullMode = 0;
    if (mIsEnabled) {
        u8 frontFace = mFrontFace;
        if (frontFace != 0) {
            if (frontFace == 1 && mCulledFace == 1) goto LF;
        } else if (mCulledFace == 0) {
            goto LF;
        }
        cullMode = 1;
        goto L12;
    LF:;
        cullMode = 2;
    }
L12:;
    *command = cullMode;
    command[1] = 0xF0040;
    if (!updatesAccess) return &command[2];
    return mRenderState->mFrameBufferAccess.makeCommand(&command[2], true);
}

u32* nn::gr::AlphaTest::makeCommand(u32* command, bool updatesAccess)
{
    bool isEnabled = mIsEnabled;
    *command = (!isEnabled ? isEnabled : 1) | mFunction << 4 | mReference << 8;
    command[1] = 0x30104;
    if (!updatesAccess) return &command[2];
    return mRenderState->mFrameBufferAccess.makeCommand(&command[2], true);
}

u32* nn::gr::Scissor::makeCommand(u32* command)
{
    s32 minYBits;
    s32 maxBits;
    s32 right = mX + mWidth;
    s32 bottom = mY + mHeight;
    *command = !mIsEnabled ? 0 : 3;
    s32 maxY = bottom - 1;
    command[1] = (s32)(s32)0x802F0065;
    s32 x = mX;
    if (x < 0) {
        x = 0;
    } else {
        s32 screenWidth = mScreenWidth;
        if (x >= screenWidth) x = screenWidth - 1;
    }
    s32 y = mY;
    if (y < 0) {
        minYBits = 0;
    } else {
        s32 screenHeight = mScreenHeight;
        if (y >= screenHeight) y = screenHeight - 1;
        minYBits = y << 16;
    }
    command[2] = minYBits | x;
    if (right - 1 < 0) {
        maxBits = 0;
    } else {
        if (maxY < 0) maxY = 0;
        maxBits = right - 1 | maxY << 16;
    }
    command[3] = maxBits;
    return &command[4];
}

u32* nn::gr::Viewport::makeCommand(u32* command)
{
    s32 width = mWidth;
    s32 halfWidthBits = bits((f32)(u32)width * 0.5f);
    s32 halfWidthExponent = halfWidthBits & 0x7FFFFFFF;
    if (halfWidthExponent != 0) halfWidthExponent = (s32)((u32)(halfWidthBits << 1) >> 0x18) - 64;
    s32 halfWidth = halfWidthExponent < 0 ? (s32)((u32)halfWidthBits >> 0x1F << 0x17) : (s32)((u32)(halfWidthBits << 9) >> 16 | halfWidthExponent << 16 | (u32)halfWidthBits >> 0x1F << 0x17);
    s32 height = mHeight;
    s32 inverseWidthBits = bits(2.0f / (f32)(u32)width);
    s32 inverseWidthExponent = inverseWidthBits & 0x7FFFFFFF;
    if (inverseWidthExponent != 0) inverseWidthExponent = (s32)((u32)(inverseWidthBits << 1) >> 0x18) - 64;
    s32 inverseWidth = (inverseWidthExponent < 0 ? (s32)((u32)inverseWidthBits >> 0x1F << 0x1E) : (s32)(inverseWidthBits & 0x7FFFFF | inverseWidthExponent << 0x17 | (u32)inverseWidthBits >> 0x1F << 0x1E)) << 1;
    s32 halfHeightBits = bits((f32)(u32)height * 0.5f);
    s32 halfHeightExponent = halfHeightBits & 0x7FFFFFFF;
    if (halfHeightExponent != 0) halfHeightExponent = (s32)((u32)(halfHeightBits << 1) >> 0x18) - 64;
    s32 halfHeight = halfHeightExponent < 0 ? (s32)((u32)halfHeightBits >> 0x1F << 0x17) : (s32)((u32)(halfHeightBits << 9) >> 16 | halfHeightExponent << 16 | (u32)halfHeightBits >> 0x1F << 0x17);
    *command = halfWidth;
    s32 inverseHeightBits = bits(2.0f / (f32)(u32)height);
    s32 inverseHeightExponent = inverseHeightBits & 0x7FFFFFFF;
    if (inverseHeightExponent != 0) inverseHeightExponent = (s32)((u32)(inverseHeightBits << 1) >> 0x18) - 64;
    command[1] = 0x70041;
    command[2] = inverseWidth;
    command[3] = 0xF0042;
    command[4] = halfHeight;
    command[6] = (inverseHeightExponent < 0 ? (s32)((u32)inverseHeightBits >> 0x1F << 0x1E) : (s32)(inverseHeightBits & 0x7FFFFF | inverseHeightExponent << 0x17 | (u32)inverseHeightBits >> 0x1F << 0x1E)) << 1;
    command[5] = 0x70043;
    command[7] = 0xF0044;
    command[8] = mX | mY << 16;
    command[9] = 0xF0068;
    return &command[10];
}

void nngxAddMemoryFillCommand(u32 startAddress0, s32 size0, u32 data0, s32 width0, u32 startAddress1, s32 size1, u32 data1, s32 width1)
{
    s32 v2;
    s32 v4;
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    nngx::CommandRequest* commandRequest = &sBoundCommandList2->mRequests[sBoundCommandList2->mRequestNum];
    commandRequest->mType = cCommandRequestType_MemoryFill;
    commandRequest->mArgs[0] = startAddress0;
    commandRequest->mArgs[1] = data0;
    s32 sizeAndWidth0 = (u32)commandRequest->mArgs[2] >> 0x17 << 0x17 | size0 & 0x7FFFFF;
    commandRequest->mArgs[2] = sizeAndWidth0;
    if (width0 == 16) {
        v2 = sizeAndWidth0 & ~0x1800000;
    } else {
        if (width0 != 0x18) {
            if (width0 != 32) goto L22;
            commandRequest->mArgs[2] = sizeAndWidth0 & ~0x1800000 | 0x1000000;
            goto L22;
        }
        v2 = sizeAndWidth0 & ~0x1800000 | 0x800000;
    }
    commandRequest->mArgs[2] = v2;
L22:;
    commandRequest->mArgs[3] = startAddress1;
    commandRequest->mArgs[4] = data1;
    s32 sizeAndWidth1 = (u32)commandRequest->mArgs[5] >> 0x17 << 0x17 | size1 & 0x7FFFFF;
    commandRequest->mArgs[5] = sizeAndWidth1;
    if (width1 == 16) {
        v4 = sizeAndWidth1 & ~0x1800000;
    } else {
        if (width1 != 0x18) {
            if (width1 != 32) goto L38;
            commandRequest->mArgs[5] = sizeAndWidth1 & ~0x1800000 | 0x1000000;
            goto L38;
        }
        v4 = sizeAndWidth1 & ~0x1800000 | 0x800000;
    }
    commandRequest->mArgs[5] = v4;
L38:;
    nn::gxlow::disableInterrupts();
    sBoundCommandList2->mRequestNum++;
    if (sRunningCommandList == sBoundCommandList2 && sIsCommandListRunning && !sIsCommandListBusy) {
        sIsCommandListBusy = true;
        nngx::runNextRequest();
    }
    nn::gxlow::enableInterrupts();
}

u32* nn::gr::makeOutputStateResetCommand(u32* command, bool flushesFrameBuffer)
{
    *command = 0;
    command[1] = 0x10040;
    command[2] = 0xE40100;
    command[3] = 0x30100;
    command[4] = 0x1010000;
    command[5] = 0xF0101;
    command[6] = 0;
    command[7] = 0x10104;
    command[8] = 0;
    command[9] = 0x10104 | 0x10104 >> 8;
    command[10] = 0xF40;
    command[11] = 0xF0107;
    u32* p = &command[12];
    if (flushesFrameBuffer) {
        *p = 1;
        p[1] = 0xF0111;
        p[2] = 1;
        p[3] = 0xF0111 & ~1;
        p = &p[4];
    }
    *p = 0xF;
    p[2] = 0xF;
    p[3] = 0;
    p[1] = (s32)(s32)0x80310112;
    p[4] = 0;
    p[5] = 0;
    return &p[6];
}
