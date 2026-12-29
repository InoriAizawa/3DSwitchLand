#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ResShaderProgram; } }
namespace nw { namespace gfx { class ShaderContext; } }
namespace nw { namespace os { class IAllocator; } }

// The shader program in use and its constants. mShaderKind: 1 a vertex shader alone, 2 with a geometry shader, 0 not known after a reset.
// 0x4c bytes, as far as is known
class nw::gfx::ShaderContext
{
public:
    ShaderContext(nw::os::IAllocator* allocator); // 0029FB70
    virtual void vf00(); // 0029FBF0 v00
    void setShaderProgram(nw::gfx::ResShaderProgram* shaderProgram); // 0024D320

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::ResShaderProgram* mShaderProgram; // 8
    s32 unkC; // C
    u8 mShaderKind; // 10
    u8 unk11[0x3];
    u32 mVertexBoolConstants; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    u32 mGeometryBoolConstants; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 mIsUseGeometryShader; // 44
    s32 unk48; // 48
};
