#include "Library/Nw/ShaderContext.hpp"

#include "Library/Cfl/MiiTexture.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/GfxCommandUniform.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/RenderCommand.hpp"
#include "Library/Nw/RenderContext.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/ShaderContextCreate.hpp"
#include "Library/Scene/Scene.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::ShaderContext::setShaderProgram(nw::gfx::ResShaderProgram* shaderProgram)
{
    s32 ownerShader;
    s32 ownerShaderOffset = shaderProgram->mOwnerShaderOffset;
    s32 oldOwnerShader = 0;
    if (ownerShaderOffset != 0) ownerShader = (s32)((u8*)shaderProgram + ownerShaderOffset + 0x84);
    s32 geometryExeIndex = shaderProgram->mGeometryExeIndex;
    nw::gfx::ResShaderProgram* oldProgram = mShaderProgram;
    if (ownerShaderOffset == 0) ownerShader = oldOwnerShader;
    s32 isSameShader = 0;
    s32 isUseGeometry = (geometryExeIndex >> 0x1F) + 1;
    s32 isSameKind = isSameShader;
    if (oldProgram) {
        s32 oldOwnerShaderOffset = oldProgram->mOwnerShaderOffset;
        if (isUseGeometry == (oldProgram->mGeometryExeIndex >> 0x1F) + 1) isSameKind = 1;
        if (oldOwnerShaderOffset != 0) oldOwnerShader = (s32)((u8*)oldProgram + oldOwnerShaderOffset + 0x84);
        if (ownerShader == oldOwnerShader) isSameShader = 1;
        if (isSameKind != 0) goto L23;
    }
    nw::gfx::setGeometryShaderCommand(isUseGeometry);
    mShaderKind = isUseGeometry == 0 ? 1 : 2;
    mIsUseGeometryShader = isUseGeometry;
L23:;
    if (isSameShader == 0) {
        s32 shaderCommandSize = field<s32>(ownerShader, 0x3C);
        memcpy(sCommandPointer, (void*)field<s32>(ownerShader, 0x38), shaderCommandSize);
        sCommandPointer = (u32*)((u8*)sCommandPointer + (shaderCommandSize & ~3));
    }
    s32 commandCacheSize = shaderProgram->mCommandCacheSize;
    memcpy(sCommandPointer, shaderProgram->mCommandCache, commandCacheSize);
    s32 vertexBools = 0;
    sCommandPointer = (u32*)((u8*)sCommandPointer + (commandCacheSize & ~3));
    s32 shaderBinary = field<s32>(ownerShader, 0x40);
    s32 vertexExe = field<s32>(shaderBinary, shaderProgram->mVertexExeIndex * 4 + 0x8);
    s32 vertexConstantNum = field<s32>(vertexExe, 0x1C);
    s32 vertexConstants = vertexExe + field<s32>(vertexExe, 0x18);
    s32 vertexConstantIndex = vertexBools;
    if (vertexConstantNum > 0) {
        do {
            s32 vertexConstant = vertexConstants + vertexConstantIndex * 0x14;
            if (field<u16>(vertexConstant, 0x0) == 0) vertexBools = vertexBools | lsl(field<s32>(vertexConstant, 0x4) & 1, field<u16>(vertexConstant, 0x2));
            vertexConstantIndex++;
        } while (vertexConstantNum > vertexConstantIndex);
    }
    mVertexBoolConstants |= vertexBools;
    if (isUseGeometry != 0) {
        s32 geometryBools = 0;
        s32 geometryExe = field<s32>(shaderBinary, shaderProgram->mGeometryExeIndex * 4 + 0x8);
        s32 geometryConstantNum = field<s32>(geometryExe, 0x1C);
        s32 geometryConstants = geometryExe + field<s32>(geometryExe, 0x18);
        s32 geometryConstantIndex = geometryBools;
        if (geometryConstantNum > 0) {
            do {
                s32 geometryConstant = geometryConstants + geometryConstantIndex * 0x14;
                if (field<u16>(geometryConstant, 0x0) == 0) geometryBools = geometryBools | lsl(field<s32>(geometryConstant, 0x4) & 1, field<u16>(geometryConstant, 0x2));
                geometryConstantIndex++;
            } while (geometryConstantNum > geometryConstantIndex);
        }
        mGeometryBoolConstants |= geometryBools;
    }
    mShaderProgram = shaderProgram;
}

nw::gfx::ResShader* nw::gfx::resolveShaderReference(nw::gfx::ResShader** shader)
{
    nw::gfx::ResShader* referencedShader;
    nw::gfx::ResShader* shaderObj = *shader;
    s32 target = 0;
    u32 typeInfo = shaderObj->mTypeInfo;
    if ((s32)typeInfo != (s32)(s32)0x80000001) {
        if ((s32)typeInfo != (s32)(s32)0x80000002) shaderObj = (nw::gfx::ResShader*)target;
        return shaderObj;
    }
    s32 dataOffset = shaderObj->mDataOffset;
    s32* p = &shaderObj->mDataOffset;
    if (dataOffset != 0) target = (s32)((u8*)p + dataOffset);
    referencedShader = (nw::gfx::ResShader*)target;
    return nw::gfx::resolveShaderReference(&referencedShader);
}

void nw::gfx::RenderContext::setCamera(nw::gfx::Camera* camera, bool isForce)
{
    if (mCamera != camera || isForce) {
        mCamera = camera;
        u32* vertexViewCommand = sCommandPointer;
        *vertexViewCommand = (s32)(s32)0x8000005A;
        vertexViewCommand[1] = 0xF02C0;
        nw::gfx::writeUniform3x4WithHeader((f32*)&vertexViewCommand[2], camera->mViewMatrix.m[0], 0xBF02C1);
        u32* vertexProjectionCommand = &sCommandPointer[16];
        sCommandPointer = vertexProjectionCommand;
        vertexProjectionCommand[1] = 0xF02C0;
        *vertexProjectionCommand = (s32)(s32)0x80000056;
        nw::gfx::writeUniform4x4WithHeader((f32*)&vertexProjectionCommand[2], &camera->mProjectionMatrix.m[0], 0xFF02C1);
        u32* geometryViewCommand = &sCommandPointer[20];
        sCommandPointer = geometryViewCommand;
        *geometryViewCommand = (s32)(s32)0x8000005A;
        geometryViewCommand[1] = 0xF0290;
        nw::gfx::writeUniform3x4WithHeader((f32*)&geometryViewCommand[2], camera->mViewMatrix.m[0], 0xBF0291);
        u32* geometryProjectionCommand = &sCommandPointer[16];
        sCommandPointer = geometryProjectionCommand;
        geometryProjectionCommand[1] = 0xF0290;
        *geometryProjectionCommand = (s32)(s32)0x80000056;
        nw::gfx::writeUniform4x4WithHeader((f32*)&geometryProjectionCommand[2], &camera->mProjectionMatrix.m[0], 0xFF0291);
        sCommandPointer = &sCommandPointer[20];
    }
}

void nw::gfx::RenderContext::reset()
{
    field<s32>(this, 0x1C) = 0;
    field<s32>(this, 0x20) = 0;
    field<s32>(this, 0x24) = 0;
    mCamera = NULL;
    mSceneEnvironment.reset();
    field<u8>(this, 0x12) = 1;
    nw::gfx::ShaderContext* shaderContext = mShaderContext;
    shaderContext->mShaderKind = 0;
    shaderContext->unkC = 0;
    shaderContext->mShaderProgram = NULL;
    clearBoundTextures();
    mMaterialHashCache.invalidate(0x1FFF);
}

void al::LightDirector::setBlackLight()
{
    al::LightParam* blackLight = mBlackLight;
    if (!blackLight) return;
    setLight(blackLight);
}

MiiTextureEntry* MiiTextureHolder::find(cfl::StoreData* mii, s32 color)
{
    MiiTextureEntry* node = mFirst;
    if ((s32)node != (s32)this) {
    L4:;
        for (;;) {
            MiiTextureEntry* entry = node->mEntry;
            s32 byteIndex = 0;
            cfl::StoreData* storeData = entry->mStoreData;
            for (;;) {
                if (field<s8>(mii, byteIndex) == field<s8>(storeData, byteIndex) && field<s8>(mii, byteIndex + 0x1) == field<s8>(storeData, byteIndex + 0x1)) {
                    byteIndex += 2;
                    if (byteIndex < 0x60) continue;
                    break;
                }
            L1A:;
                node = node->mNext;
                if ((s32)node != (s32)this) goto L4;
                return NULL;
            }
            if (entry->mColor != color) goto L1A;
            break;
        }
        return node->mEntry;
    }
    return NULL;
}
