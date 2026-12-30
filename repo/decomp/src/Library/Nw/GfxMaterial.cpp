#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/GfxMaterial.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResLightingLookupTable.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/ShaderContext.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

nw::gfx::Material::Material(nw::os::IAllocator* allocator, nw::gfx::ResMaterialData* original, s32 bufferNum, nw::gfx::Model* ownerModel)
{
    nw::gfx::ResShader* shaderRef;
    mAllocator = allocator;
    mOriginal = original;
    s32 v = 0;
    mBuffersAllocator = (nw::os::IAllocator*)v;
    mBuffersBegin = (nw::gfx::ResMaterialData**)v;
    mBuffersEnd = (nw::gfx::ResMaterialData**)v;
    mOwnerModel = ownerModel;
    mBuffersCapacity = v;
    mBufferNum = bufferNum;
    mShaderProgram = (nw::gfx::ResShaderProgram*)v;
    mShaderParameter = (nw::gfx::ResMaterialData*)v;
    mShadingParameter = (nw::gfx::ResMaterialData*)v;
    mMaterialColor = (nw::gfx::ResMaterialData*)v;
    mRasterization = (nw::gfx::ResMaterialData*)v;
    mTextureCoordinator = (nw::gfx::ResMaterialData*)v;
    mTextureMapper = (nw::gfx::ResMaterialData*)v;
    mFragmentLighting = (nw::gfx::ResMaterialData*)v;
    mFragmentLightingTable = (nw::gfx::ResMaterialData*)v;
    mTextureCombiner = (nw::gfx::ResMaterialData*)v;
    mAlphaTest = (nw::gfx::ResMaterialData*)v;
    mFragmentOperation = (nw::gfx::ResMaterialData*)v;
    mSceneEnvironment = (nw::gfx::ResMaterialData*)v;
    s32 shaderOffset = original->mShaderOffset;
    shaderRef = shaderOffset == 0 ? (nw::gfx::ResShader*)v : (nw::gfx::ResShader*)((u8*)original + shaderOffset + 0x284);
    nw::gfx::ResShader* resShader = nw::gfx::resolveShaderReference(&shaderRef);
    s32 programsOffset = resShader->mProgramsOffset;
    s32 shaderProgramIndex = original->mShaderProgramIndex;
    s32 programs = (s32)(programsOffset == 0 ? (u8*)(void*)v : (u8*)resShader + programsOffset + 0x2C);
    s32 programOffset = field<s32>(programs, shaderProgramIndex * 4);
    if (programOffset != 0) v = programOffset + (programs + (shaderProgramIndex << 2));
    mShaderProgram = (nw::gfx::ResShaderProgram*)v;
}

nw::gfx::Material::~Material()
{
    nw::gfx::ResMaterialData** buffersBegin = mBuffersBegin;
    nw::gfx::ResMaterialData** buffersEnd = mBuffersEnd;
    nw::os::IAllocator* allocator = mAllocator;
    while (buffersBegin != buffersEnd) {
        nw::gfx::destroyClonedMaterial(allocator, *buffersBegin);
        buffersBegin = &buffersBegin[1];
    }
    nw::gfx::ResMaterialData** buffersBegin2 = mBuffersBegin;
    nw::gfx::ResMaterialData** buffersEnd2 = mBuffersEnd;
    s32 i = 1;
    s32 v3 = i;
    if (i + ((s32)((u8*)buffersEnd2 + -(s32)buffersBegin2) >> 2) > 1) {
        do {
            i++;
        } while (v3 + ((s32)((u8*)buffersEnd2 + -(s32)buffersBegin2) >> 2) > i);
    }
    mBuffersEnd = buffersBegin2;
    nw::os::IAllocator* buffersAllocator = mBuffersAllocator;
    if (buffersAllocator && buffersBegin2) vcall<void>(buffersAllocator, 0xC, (s32)buffersBegin2);
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::Material::getRuntimeTypeInfo()
{
    return &sMaterialTypeInfo;
}
