#pragma once

#include "Library/Nn/AlphaTest.hpp"
#include "Library/Nn/Blend.hpp"
#include "Library/Nn/CullFace.hpp"
#include "Library/Nn/DepthTest.hpp"
#include "Library/Nn/GxLowRequest.hpp"
#include "Library/Nn/LogicOp.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/StencilTest.hpp"
#include "Types.hpp"

namespace nn { namespace gr { class RenderState; } }

// 0x84 bytes, as far as is known
class nn::gr::RenderState
{
public:
    RenderState(); // 0028D3B4
    u32* makeCommand(u32* command, bool addsFlush); // 00108484

    nn::gr::Blend mBlend; // 0
    nn::gr::LogicOp mLogicOp; // 10
    nn::gr::ShadowMap mShadowMap; // 18
    nn::gr::AlphaTest mAlphaTest; // 30
    nn::gr::StencilTest mStencilTest; // 38
    u8 mColorMask; // 50
    u8 unk51[0x3];
    nn::gr::DepthTest mDepthTest; // 54
    nn::gr::CullFace mCullFace; // 5C
    nn::gr::WBuffer mWBuffer; // 64
    nn::gr::FrameBufferAccess mFrameBufferAccess; // 80
};
