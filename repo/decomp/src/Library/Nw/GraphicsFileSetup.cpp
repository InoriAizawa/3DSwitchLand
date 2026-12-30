#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/FogSetup.hpp"
#include "Library/Nw/GfxResourceSetup.hpp"
#include "Library/Nw/MaterialSetup.hpp"
#include "Library/Nw/ResAnim.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Nw/ResFogUpdater.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::gfx::ResGraphicsFile::setup(nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResModel* modelHandle;
    nw::anim::ResAnim* lightAnimHandle;
    nw::anim::ResAnim* cameraAnimHandle;
    nw::anim::ResAnim* visibilityAnimHandle;
    nw::anim::ResAnim* materialAnimHandle;
    nw::anim::ResAnim* skeletalAnimHandle;
    nw::gfx::ResTexture* textureHandle;
    nw::gfx::ResShader* shaderHandle;
    nw::gfx::ResFog* fogHandle;
    nw::gfx::ResFragmentLight* lightHandle;
    nw::gfx::ResLookupTableSet* lookupTableSetHandle;
    s32 result = 0;
    s32 lookupTableSetIndex = 0;
    s32 lookupTableSetNum = mData->mLookupTableSetNum;
    if (lookupTableSetNum > 0) {
        do {
            nw::gfx::ResGraphicsFileData* data = mData;
            s32 lookupTableSetsOffset = data->mLookupTableSetsOffset;
            s32 lookupTableSet = (s32)(lookupTableSetsOffset == 0 ? NULL : (u8*)data + lookupTableSetsOffset + 0x30);
            if (lookupTableSet != 0) {
                s32 lookupTableSetNode = lookupTableSet + (lookupTableSetIndex << 4);
                s32 lookupTableSetOffset = field<s32>(lookupTableSetNode, 0x28);
                lookupTableSet = lookupTableSetOffset == 0 ? 0 : lookupTableSetNode + lookupTableSetOffset + 0x28;
            }
            lookupTableSetHandle = (nw::gfx::ResLookupTableSet*)lookupTableSet;
            lookupTableSetIndex++;
            result |= nw::gfx::setupLookupTableSet(&lookupTableSetHandle);
        } while (lookupTableSetIndex < lookupTableSetNum);
    }
    s32 lightIndex = 0;
    s32 lightNum = mData->mLightNum;
    if (lightNum > 0) {
        do {
            nw::gfx::ResGraphicsFileData* data2 = mData;
            s32 lightsOffset = data2->mLightsOffset;
            s32 light = (s32)(lightsOffset == 0 ? NULL : (u8*)data2 + lightsOffset + 0x50);
            if (light != 0) {
                s32 lightNode = light + (lightIndex << 4);
                s32 lightOffset = field<s32>(lightNode, 0x28);
                light = lightOffset == 0 ? 0 : lightNode + lightOffset + 0x28;
            }
            lightHandle = (nw::gfx::ResFragmentLight*)light;
            lightIndex++;
            result |= nw::gfx::setupLight(&lightHandle, allocator, file);
        } while (lightIndex < lightNum);
    }
    s32 fogIndex = 0;
    s32 fogNum = mData->mFogNum;
    if (fogNum > 0) {
        do {
            nw::gfx::ResGraphicsFileData* data3 = mData;
            s32 fogsOffset = data3->mFogsOffset;
            s32 fog = (s32)(fogsOffset == 0 ? NULL : (u8*)data3 + fogsOffset + 0x58);
            if (fog != 0) {
                s32 fogNode = fog + (fogIndex << 4);
                s32 fogOffset = field<s32>(fogNode, 0x28);
                fog = fogOffset == 0 ? 0 : fogNode + fogOffset + 0x28;
            }
            fogHandle = (nw::gfx::ResFog*)fog;
            fogIndex++;
            result |= nw::gfx::setupFog(&fogHandle, allocator, file);
        } while (fogIndex < fogNum);
    }
    s32 shaderIndex = 0;
    s32 shaderNum = mData->mShaderNum;
    if (shaderNum > 0) {
        do {
            nw::gfx::ResGraphicsFileData* data4 = mData;
            s32 shadersOffset = data4->mShadersOffset;
            s32 shader = (s32)(shadersOffset == 0 ? NULL : (u8*)data4 + shadersOffset + 0x40);
            if (shader != 0) {
                s32 shaderNode = shader + (shaderIndex << 4);
                s32 shaderOffset = field<s32>(shaderNode, 0x28);
                shader = shaderOffset == 0 ? 0 : shaderNode + shaderOffset + 0x28;
            }
            shaderHandle = (nw::gfx::ResShader*)shader;
            shaderIndex++;
            result |= nw::gfx::setupResolvedShader(&shaderHandle, allocator);
        } while (shaderIndex < shaderNum);
    }
    s32 textureIndex = 0;
    s32 textureNum = mData->mTextureNum;
    if (textureNum > 0) {
        do {
            nw::gfx::ResGraphicsFileData* data5 = mData;
            s32 texturesOffset = data5->mTexturesOffset;
            s32 texture = (s32)(texturesOffset == 0 ? NULL : (u8*)data5 + texturesOffset + 0x28);
            if (texture != 0) {
                s32 textureNode = texture + (textureIndex << 4);
                s32 textureOffset = field<s32>(textureNode, 0x28);
                texture = textureOffset == 0 ? 0 : textureNode + textureOffset + 0x28;
            }
            textureHandle = (nw::gfx::ResTexture*)texture;
            textureIndex++;
            result |= nw::gfx::setupTexture(&textureHandle);
        } while (textureIndex < textureNum);
    }
    s32 skeletalAnimIndex = 0;
    s32 skeletalAnimNum = mData->mSkeletalAnimNum;
    if (skeletalAnimNum > 0) {
        do {
            nw::gfx::ResGraphicsFileData* data6 = mData;
            s32 skeletalAnimsOffset = data6->mSkeletalAnimsOffset;
            s32 skeletalAnim = (s32)(skeletalAnimsOffset == 0 ? NULL : (u8*)data6 + skeletalAnimsOffset + 0x68);
            if (skeletalAnim != 0) {
                s32 skeletalAnimNode = skeletalAnim + (skeletalAnimIndex << 4);
                s32 skeletalAnimOffset = field<s32>(skeletalAnimNode, 0x28);
                skeletalAnim = skeletalAnimOffset == 0 ? 0 : skeletalAnimNode + skeletalAnimOffset + 0x28;
            }
            skeletalAnimHandle = (nw::anim::ResAnim*)skeletalAnim;
            skeletalAnimIndex++;
            result |= nw::gfx::setupAnim(&skeletalAnimHandle, allocator, file);
        } while (skeletalAnimIndex < skeletalAnimNum);
    }
    s32 materialAnimIndex = 0;
    s32 materialAnimNum = mData->mMaterialAnimNum;
    if (materialAnimNum > 0) {
        do {
            nw::gfx::ResGraphicsFileData* data7 = mData;
            s32 materialAnimsOffset = data7->mMaterialAnimsOffset;
            s32 materialAnim = (s32)(materialAnimsOffset == 0 ? NULL : (u8*)data7 + materialAnimsOffset + 0x70);
            if (materialAnim != 0) {
                s32 materialAnimNode = materialAnim + (materialAnimIndex << 4);
                s32 materialAnimOffset = field<s32>(materialAnimNode, 0x28);
                materialAnim = materialAnimOffset == 0 ? 0 : materialAnimNode + materialAnimOffset + 0x28;
            }
            materialAnimHandle = (nw::anim::ResAnim*)materialAnim;
            materialAnimIndex++;
            result |= nw::gfx::setupAnim(&materialAnimHandle, allocator, file);
        } while (materialAnimIndex < materialAnimNum);
    }
    s32 visibilityAnimIndex = 0;
    s32 visibilityAnimNum = mData->mVisibilityAnimNum;
    if (visibilityAnimNum > 0) {
        do {
            nw::gfx::ResGraphicsFileData* data8 = mData;
            s32 visibilityAnimsOffset = data8->mVisibilityAnimsOffset;
            s32 visibilityAnim = (s32)(visibilityAnimsOffset == 0 ? NULL : (u8*)data8 + visibilityAnimsOffset + 0x78);
            if (visibilityAnim != 0) {
                s32 visibilityAnimNode = visibilityAnim + (visibilityAnimIndex << 4);
                s32 visibilityAnimOffset = field<s32>(visibilityAnimNode, 0x28);
                visibilityAnim = visibilityAnimOffset == 0 ? 0 : visibilityAnimNode + visibilityAnimOffset + 0x28;
            }
            visibilityAnimHandle = (nw::anim::ResAnim*)visibilityAnim;
            visibilityAnimIndex++;
            result |= nw::gfx::setupAnim(&visibilityAnimHandle, allocator, file);
        } while (visibilityAnimIndex < visibilityAnimNum);
    }
    s32 cameraAnimIndex = 0;
    s32 cameraAnimNum = mData->mCameraAnimNum;
    if (cameraAnimNum > 0) {
        do {
            nw::gfx::ResGraphicsFileData* data9 = mData;
            s32 cameraAnimsOffset = data9->mCameraAnimsOffset;
            s32 cameraAnim = (s32)(cameraAnimsOffset == 0 ? NULL : (u8*)data9 + cameraAnimsOffset + 0x80);
            if (cameraAnim != 0) {
                s32 cameraAnimNode = cameraAnim + (cameraAnimIndex << 4);
                s32 cameraAnimOffset = field<s32>(cameraAnimNode, 0x28);
                cameraAnim = cameraAnimOffset == 0 ? 0 : cameraAnimNode + cameraAnimOffset + 0x28;
            }
            cameraAnimHandle = (nw::anim::ResAnim*)cameraAnim;
            cameraAnimIndex++;
            result |= nw::gfx::setupAnim(&cameraAnimHandle, allocator, file);
        } while (cameraAnimIndex < cameraAnimNum);
    }
    s32 lightAnimIndex = 0;
    s32 lightAnimNum = mData->mLightAnimNum;
    if (lightAnimNum > 0) {
        do {
            nw::gfx::ResGraphicsFileData* data10 = mData;
            s32 lightAnimsOffset = data10->mLightAnimsOffset;
            s32 lightAnim = (s32)(lightAnimsOffset == 0 ? NULL : (u8*)data10 + lightAnimsOffset + 0x88);
            if (lightAnim != 0) {
                s32 lightAnimNode = lightAnim + (lightAnimIndex << 4);
                s32 lightAnimOffset = field<s32>(lightAnimNode, 0x28);
                lightAnim = lightAnimOffset == 0 ? 0 : lightAnimNode + lightAnimOffset + 0x28;
            }
            lightAnimHandle = (nw::anim::ResAnim*)lightAnim;
            lightAnimIndex++;
            result |= nw::gfx::setupAnim(&lightAnimHandle, allocator, file);
        } while (lightAnimIndex < lightAnimNum);
    }
    s32 modelIndex = 0;
    s32 modelNum = mData->mModelNum;
    if (modelNum > 0) {
        do {
            nw::gfx::ResGraphicsFileData* data11 = mData;
            s32 modelsOffset = data11->mModelsOffset;
            s32 model = (s32)(modelsOffset == 0 ? NULL : (u8*)data11 + modelsOffset + 0x20);
            if (model != 0) {
                s32 modelNode = model + (modelIndex << 4);
                s32 modelOffset = field<s32>(modelNode, 0x28);
                model = modelOffset == 0 ? 0 : modelNode + modelOffset + 0x28;
            }
            modelHandle = (nw::gfx::ResModel*)model;
            modelIndex++;
            result |= nw::gfx::setupModel(&modelHandle, allocator, file);
        } while (modelIndex < modelNum);
    }
    return result;
}
