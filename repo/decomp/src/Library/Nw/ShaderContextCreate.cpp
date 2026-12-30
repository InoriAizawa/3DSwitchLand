#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/ShaderContextCreate.hpp"
#include "Types.hpp"

nw::gfx::ShaderContext::ShaderContext(nw::os::IAllocator* allocator)
{
    mAllocator = allocator;
    mShaderProgram = NULL;
    unkC = 0;
    mShaderKind = 0;
    unk1C = 0;
    unk18 = (s32)(s32)0x804F02B0;
    mVertexBoolConstants = 0x7FFF0000;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    mGeometryBoolConstants = 0x7FFF0000;
    unk30 = (s32)(s32)0x804F0280;
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    mIsUseGeometryShader = 0;
    unk48 = 0x10244;
}

void nw::gfx::ShaderContext::vf00()
{

}
