#include "Library/Nw/MaterialCleanup.hpp"

#include "Library/Nw/FragmentShaderSetup.hpp"
#include "Library/Nw/MaterialSetup.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/RenderCommand.hpp"
#include "Library/Nw/TextureMapperTexture.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::cleanupMaterial(nw::gfx::ResMaterial* material)
{
    nw::gfx::ResTextureMapper* proceduralMapperHandle;
    nw::gfx::ResTextureMapper* textureMapperHandle;
    nw::gfx::ResFragmentShader* fragmentShaderHandle;
    s32 v = 0;
    nw::gfx::ResMaterialData* data = material->mData;
    s32 newFlags = data->mFlags & ~64;
    data->mFlags = newFlags;
    material->mData->mFlags = newFlags & ~0x200;
    nw::gfx::ResMaterialData* data2 = material->mData;
    s32 fragmentShaderOffset = data2->mFragmentShaderOffset;
    s32 fragmentShader = (s32)(fragmentShaderOffset == 0 ? (u8*)(void*)v : (u8*)data2 + fragmentShaderOffset + 0x288);
    fragmentShaderHandle = (nw::gfx::ResFragmentShader*)fragmentShader;
    if (fragmentShader != 0) nw::gfx::cleanupFragmentShader(&fragmentShaderHandle);
    nw::gfx::ResMaterialData* data3 = material->mData;
    data3->mFlags &= ~128;
    nw::gfx::ResMaterialData* data4 = material->mData;
    s32 shaderOffset = data4->mShaderOffset;
    s32 referenceShader = (s32)(shaderOffset == 0 ? (u8*)(void*)v : (u8*)data4 + shaderOffset + 0x284);
    if (referenceShader == 0 || ((s32)0x80000001 & ~field<s32>(referenceShader, 0x0)) != 0) referenceShader = v;
    if (referenceShader != 0) field<s32>(referenceShader, 0x1C) = v;
    nw::gfx::ResMaterialData* data5 = material->mData;
    data5->mFlags &= ~0x100;
    for (s32 mapperIndex = 0; mapperIndex < 3; mapperIndex++) {
        s32 v7 = (s32)((u8*)material->mData + mapperIndex * 4);
        s32 mapperOffset = field<s32>(v7, 0x274);
        s32 textureMapper = mapperOffset == 0 ? v : v7 + mapperOffset + 0x274;
        textureMapperHandle = (nw::gfx::ResTextureMapper*)textureMapper;
        if (textureMapper != 0) textureMapper = 1;
        if (textureMapper != 0) nw::gfx::cleanupTextureMapper(&textureMapperHandle);
    }
    nw::gfx::ResMaterialData* data6 = material->mData;
    s32 proceduralTextureMapperOffset = data6->mProceduralTextureMapperOffset;
    s32 proceduralMapper = (s32)(proceduralTextureMapperOffset == 0 ? (u8*)(void*)v : (u8*)data6 + proceduralTextureMapperOffset + 0x280);
    if (proceduralMapper != 0) {
        nw::gfx::ResMaterialData* data7 = material->mData;
        s32 proceduralTextureMapperOffset2 = data7->mProceduralTextureMapperOffset;
        if (proceduralTextureMapperOffset2 != 0) v = (s32)((u8*)data7 + proceduralTextureMapperOffset2 + 0x280);
        proceduralMapperHandle = (nw::gfx::ResTextureMapper*)v;
        nw::gfx::cleanupTextureMapper(&proceduralMapperHandle);
    }
}

void nw::gfx::writePrimitiveCommands(nw::gfx::ResPrimitive** primitive, bool isGeometryPrimitive)
{
    nw::gfx::CommandBuffer commandBuffer;
    s32 streamEntry;
    s32 isEnd;
    nw::gfx::ResPrimitive* primitive2 = *primitive;
    s32 indexStreamsOffset = primitive2->mIndexStreamsOffset;
    if (indexStreamsOffset != 0) streamEntry = (s32)((u8*)primitive2 + indexStreamsOffset + 0x4);
    s32 indexStreamNum = primitive2->mIndexStreamNum;
    if (indexStreamsOffset == 0) streamEntry = 0;
    s32 streamsEnd = streamEntry + (indexStreamNum << 2);
    s32 isEmpty = streamEntry != streamsEnd ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        do {
            s32 streamOffset = field<s32>(streamEntry, 0x0);
            nw::gfx::ResIndexStream* resIndexStream = streamOffset == 0 ? NULL : (nw::gfx::ResIndexStream*)(streamOffset + streamEntry);
            u32* commandCache = resIndexStream->mCommandCache;
            s32 commandCacheSize = resIndexStream->mCommandCacheSize;
            commandBuffer.mBegin = commandCache;
            commandBuffer.mSize = commandCacheSize;
            commandBuffer.mCurrent = commandCache;
            commandBuffer.mEnd = (u32*)((u8*)commandCache + commandCacheSize);
            nw::gfx::writeIndexStreamCommands(&commandBuffer, resIndexStream, isGeometryPrimitive);
            streamEntry += 4;
            isEnd = streamEntry != streamsEnd ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
    nw::gfx::ResPrimitive* primitive3 = *primitive;
    primitive3->mFlags |= 1;
}
