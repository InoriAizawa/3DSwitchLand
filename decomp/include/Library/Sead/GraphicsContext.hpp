#pragma once

#include "Library/Nn/RenderState.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Types.hpp"

namespace sead { class GraphicsContext; }

// A set of render states (depth, culling, blending, alpha and stencil test) that is applied in one go.
// 0xec bytes, as far as is known
class sead::GraphicsContext
{
public:
    virtual void vf00() {}
    GraphicsContext(); // 00105D0C
    void apply(); // 0028CD70

    bool mIsDepthTestEnabled; // 4
    bool mIsDepthWriteEnabled; // 5
    u8 unk6[0x2];
    s32 mDepthFunc; // 8
    s32 mCullingMode; // C
    bool mIsBlendEnabled; // 10
    u8 unk11[0x3];
    s32 mBlendFactorSrcRgb; // 14
    s32 mBlendFactorSrcAlpha; // 18
    s32 mBlendFactorDstRgb; // 1C
    s32 mBlendFactorDstAlpha; // 20
    s32 mBlendEquationRgb; // 24
    s32 mBlendEquationAlpha; // 28
    sead::Color4f mBlendConstantColor; // 2C
    bool mIsAlphaTestEnabled; // 3C
    u8 unk3D[0x3];
    s32 mAlphaTestFunc; // 40
    f32 mAlphaTestRef; // 44
    bool mColorWriteMask[4]; // 48
    bool mIsStencilTestEnabled; // 4C
    u8 unk4D[0x3];
    s32 mStencilTestFunc; // 50
    s32 mStencilTestRef; // 54
    s32 mStencilTestMask; // 58
    s32 mStencilOpFail; // 5C
    s32 mStencilOpDepthFail; // 60
    s32 mStencilOpDepthPass; // 64
    nn::gr::RenderState mRenderState; // 68
};
