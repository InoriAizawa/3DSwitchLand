#include "Library/Sead/GraphicsContext.hpp"


sead::GraphicsContext::GraphicsContext()
{
    mIsDepthTestEnabled = true;
    mIsDepthWriteEnabled = true;
    mCullingMode = 1;
    mDepthFunc = 5;
    mIsBlendEnabled = true;
    mBlendFactorSrcRgb = 6;
    mBlendFactorDstRgb = 7;
    mBlendFactorSrcAlpha = 6;
    mBlendFactorDstAlpha = 7;
    mBlendEquationRgb = 0;
    mBlendEquationAlpha = 0;
    mBlendConstantColor.r = 1.0f;
    mBlendConstantColor.g = 1.0f;
    mBlendConstantColor.b = 1.0f;
    mBlendConstantColor.a = 1.0f;
    mBlendConstantColor.clamp();
    mIsAlphaTestEnabled = false;
    mAlphaTestFunc = 6;
    mAlphaTestRef = 0.0f;
    mColorWriteMask[0] = true;
    mColorWriteMask[1] = true;
    mColorWriteMask[2] = true;
    mColorWriteMask[3] = true;
    mIsStencilTestEnabled = false;
    mStencilTestFunc = 0;
    mStencilTestRef = 0;
    mStencilTestMask = -1;
    mStencilOpFail = 0;
    mStencilOpDepthFail = 0;
    mStencilOpDepthPass = 0;
    mRenderState.mDepthTest.mFunction = 5;
    mRenderState.mBlend.mIsEnabled = true;
    mRenderState.mAlphaTest.mFunction = 6;
    mRenderState.mColorMask = 0xF;
    mRenderState.mStencilTest.mFunction = 0;
    mRenderState.mStencilTest.mMask = -1;
}
