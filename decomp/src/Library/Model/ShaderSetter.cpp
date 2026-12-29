#include "Library/Model/ShaderSetter.hpp"

#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Execute/ExecutorUserRegister.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/ShaderContext.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::ShaderSetter::execute()
{

}

al::ShaderSetter::ShaderSetter(nw::gfx::ResShader* shader, const char* listName)
{
    mShader = shader;
    al::registerExecutorUser(this, listName);
}

void al::ShaderSetter::draw()
{
    nw::gfx::ResShader* resShader = nw::gfx::dereferenceShader(&mShader);
    s32 programsOffset = resShader->mProgramsOffset;
    s32 v2 = 0;
    s32 v3 = (s32)(programsOffset != 0 ? (u8*)resShader + programsOffset + 0x2C : (u8*)(void*)v2);
    s32 v4 = field<s32>(v3, 0x0);
    s32 v5 = v4 != 0 ? v3 + v4 : v2;
    s32 v6 = field<s32>(v5, 0x84);
    if (v6 != 0) v2 = v6 + v5 + 0x84;
    s32 commandSize = field<s32>(v2, 0x3C);
    memcpy(sCommandPointer, (void*)field<s32>(v2, 0x38), commandSize);
    sCommandPointer = (u32*)((u8*)sCommandPointer + (commandSize & ~3));
}

// Follows references from shader to shader until it finds one that has a program, or NULL.
nw::gfx::ResShader* nw::gfx::dereferenceShader(nw::gfx::ResShader** shader)
{
    nw::gfx::ResShader* b8;
    nw::gfx::ResShader* shader2 = *shader;
    s32 v = 0;
    u32 typeInfo = shader2->mTypeInfo;
    if ((s32)typeInfo == (s32)(s32)0x80000001) {
        s32 dataOffset = shader2->mDataOffset;
        shader2 = dataOffset == 0 ? (nw::gfx::ResShader*)v : (nw::gfx::ResShader*)((u8*)shader2 + dataOffset + 0x1C);
        u32 typeInfo2 = shader2->mTypeInfo;
        if ((s32)typeInfo2 == (s32)(s32)0x80000001) {
            s32 dataOffset2 = shader2->mDataOffset;
            s32* p = &shader2->mDataOffset;
            if (dataOffset2 != 0) v = (s32)((u8*)p + dataOffset2);
            b8 = (nw::gfx::ResShader*)v;
            return nw::gfx::resolveShaderReference(&b8);
        }
        if ((s32)typeInfo2 == (s32)(s32)0x80000002) return shader2;
    } else if ((s32)typeInfo == (s32)(s32)0x80000002) {
        return shader2;
    }
    shader2 = (nw::gfx::ResShader*)v;
    return shader2;
}
