#include "Library/Nw/ResGraphicsFile.hpp"

#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nw/FragmentShaderSetup.hpp"
#include "Library/Nw/GfxResourceSetup.hpp"
#include "Library/Nw/MaterialCleanup.hpp"
#include "Library/Nw/MaterialSetup.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/RenderCommand.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Nw/ResFogUpdater.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/ShaderContext.hpp"
#include "Library/Nw/ShapeSetup.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern void* sSetupSeparateDataShapeFunc;
extern void* sSetupParticleShapeFunc;
extern void* sCleanupSeparateDataShapeFunc;
extern void* sCleanupParticleShapeFunc;
extern void* sCleanupImageTextureFunc;
extern void* sCleanupCubeTextureFunc;
extern void* sCleanupReferenceTextureFunc;
extern void* sCleanupProceduralTextureFunc;
extern void* sCleanupShadowTextureFunc;

void nw::gfx::cleanupTexture(nw::gfx::ResTexture** texture)
{
    nw::gfx::ResTexture* texture2 = *texture;
    u32 typeInfo = texture2->mTypeInfo;
    if ((s32)typeInfo == 0x20000009) {
        ((void (*)(s32))sCleanupCubeTextureFunc)((s32)texture2);
        return;
    }
    if ((s32)typeInfo > 0x20000009) {
        if ((s32)((s32)typeInfo - 16) == 0x20000001) {
            ((void (*)(s32))sCleanupImageTextureFunc)((s32)texture2);
            return;
        }
        if ((s32)(typeInfo + (s32)(s32)0xDFFFFFEF) == 16) ((void (*)(s32))sCleanupShadowTextureFunc)((s32)texture2);
    } else {
        if ((s32)typeInfo == 0x20000002) {
            ((void (*)(s32))sCleanupProceduralTextureFunc)((s32)texture2);
            return;
        }
        if ((s32)typeInfo == 0x20000004) ((void (*)(s32))sCleanupReferenceTextureFunc)((s32)texture2);
    }
}

// Nothing in an animation needs it: the loop does nothing.
void nw::gfx::cleanupAnim(nw::anim::ResAnim** anim)
{
    s32 i = 0;
    if ((*anim)->mMemberNum > 0) {
        do {
            nw::anim::ResAnim* anim2 = *anim;
            s32 membersOffset = anim2->mMembersOffset;
            s32 v = (s32)(membersOffset == 0 ? NULL : (u8*)anim2 + membersOffset + 0x1C);
            if (v != 0) {
            }
            i++;
            if (v != 0) {
            }
        } while ((*anim)->mMemberNum > i);
    }
}

s32 nw::gfx::setupMaterial(nw::gfx::ResMaterial* material, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResFragmentShader* fragmentShader;
    s32 v = 0;
    nw::gfx::ResMaterialData* data = material->mData;
    s32 result = v;
    s32 v3 = 0x100 & ~data->mFlags;
    if (v3 != 0) result |= nw::gfx::setupMaterialTextureMappers(material, allocator, data, file);
    nw::gfx::ResMaterialData* data2 = material->mData;
    s32 v5 = 128 & ~data2->mFlags;
    if (v5 != 0) {
        s32 shaderOffset = data2->mShaderOffset;
        result = result | nw::gfx::setupMaterialShader(material, allocator, shaderOffset != 0 ? (nw::gfx::ResShader*)((u8*)data2 + shaderOffset + 0x284) : (nw::gfx::ResShader*)v, file);
    }
    nw::gfx::ResMaterialData* data3 = material->mData;
    if ((s32)(0x200 & ~data3->mFlags) != 0) {
        s32 fragmentShaderOffset = data3->mFragmentShaderOffset;
        if (fragmentShaderOffset != 0) v = (s32)((u8*)data3 + fragmentShaderOffset + 0x288);
        fragmentShader = (nw::gfx::ResFragmentShader*)v;
        s32 fragmentShaderResult = nw::gfx::setupFragmentShader(&fragmentShader, allocator, file);
        result |= fragmentShaderResult;
        if ((fragmentShaderResult >> 0x1F) + 1 != 0) {
            nw::gfx::ResMaterialData* data4 = material->mData;
            data4->mFlags |= 0x200;
            nw::gfx::updateFragmentLightingTableHash(material);
        }
    }
    s32 v11 = result;
    if ((result >> 0x1F) + 1 != 0) {
        nw::gfx::ResMaterialData* data5 = material->mData;
        data5->mFlags |= 64;
    }
    return v11;
}

void nw::gfx::ResGraphicsFile::cleanup()
{
    nw::gfx::ResLookupTableSet* lookupTableSet;
    nw::gfx::ResFragmentLight* light;
    nw::gfx::ResFog* fog;
    nw::gfx::ResShader* shader;
    nw::gfx::ResTexture* texture;
    nw::anim::ResAnim* skeletalAnim;
    nw::anim::ResAnim* materialAnim;
    nw::anim::ResAnim* visibilityAnim;
    nw::anim::ResAnim* cameraAnim;
    nw::anim::ResAnim* lightAnim;
    nw::gfx::ResModel* model;
    s32 v33;
    s32 v41;
    s32 v49;
    s32 v58;
    s32 v67;
    s32 v76;
    s32 v9;
    s32 v85;
    s32 v94;
    s32 v17;
    s32 v25;
    nw::gfx::ResGraphicsFileData* data = mData;
    s32 modelsOffset = data->mModelsOffset;
    s32 v = (s32)(modelsOffset == 0 ? NULL : (u8*)data + modelsOffset + 0x20);
    s32 v2 = v != 0 ? v + 0x1C : v;
    s32 v3 = v2 + (mData->mModelNum << 4);
    s32 v4 = v2 != v3 ? 0 : 1;
    if ((v4 ^ 1) != 0) {
        do {
            s32 v5 = field<s32>(v2, 0xC);
            s32 v6 = v5 == 0 ? 0 : v2 + v5 + 0xC;
            model = (nw::gfx::ResModel*)v6;
            if (v6 != 0) v6 = 1;
            if (v6 != 0) nw::gfx::cleanupModel(&model);
            v2 += 16;
            v9 = v2 != v3 ? 0 : 1;
        } while ((v9 ^ 1) != 0);
    }
    nw::gfx::ResGraphicsFileData* data2 = mData;
    s32 lightAnimsOffset = data2->mLightAnimsOffset;
    s32 v10 = (s32)(lightAnimsOffset == 0 ? NULL : (u8*)data2 + lightAnimsOffset + 0x88);
    s32 v11 = v10 != 0 ? v10 + 0x1C : v10;
    s32 v12 = v11 + (mData->mLightAnimNum << 4);
    s32 v13 = v11 != v12 ? 0 : 1;
    if ((v13 ^ 1) != 0) {
        do {
            s32 v14 = field<s32>(v11, 0xC);
            s32 v15 = v14 == 0 ? 0 : v11 + v14 + 0xC;
            lightAnim = (nw::anim::ResAnim*)v15;
            if (v15 != 0) v15 = 1;
            if (v15 != 0) nw::gfx::cleanupAnim(&lightAnim);
            v11 += 16;
            v17 = v11 != v12 ? 0 : 1;
        } while ((v17 ^ 1) != 0);
    }
    nw::gfx::ResGraphicsFileData* data3 = mData;
    s32 cameraAnimsOffset = data3->mCameraAnimsOffset;
    s32 v18 = (s32)(cameraAnimsOffset == 0 ? NULL : (u8*)data3 + cameraAnimsOffset + 0x80);
    s32 v19 = v18 != 0 ? v18 + 0x1C : v18;
    s32 v20 = v19 + (mData->mCameraAnimNum << 4);
    s32 v21 = v19 != v20 ? 0 : 1;
    if ((v21 ^ 1) != 0) {
        do {
            s32 v22 = field<s32>(v19, 0xC);
            s32 v23 = v22 == 0 ? 0 : v19 + v22 + 0xC;
            cameraAnim = (nw::anim::ResAnim*)v23;
            if (v23 != 0) v23 = 1;
            if (v23 != 0) nw::gfx::cleanupAnim(&cameraAnim);
            v19 += 16;
            v25 = v19 != v20 ? 0 : 1;
        } while ((v25 ^ 1) != 0);
    }
    nw::gfx::ResGraphicsFileData* data4 = mData;
    s32 visibilityAnimsOffset = data4->mVisibilityAnimsOffset;
    s32 v26 = (s32)(visibilityAnimsOffset == 0 ? NULL : (u8*)data4 + visibilityAnimsOffset + 0x78);
    s32 v27 = v26 != 0 ? v26 + 0x1C : v26;
    s32 v28 = v27 + (mData->mVisibilityAnimNum << 4);
    s32 v29 = v27 != v28 ? 0 : 1;
    if ((v29 ^ 1) != 0) {
        do {
            s32 v30 = field<s32>(v27, 0xC);
            s32 v31 = v30 == 0 ? 0 : v27 + v30 + 0xC;
            visibilityAnim = (nw::anim::ResAnim*)v31;
            if (v31 != 0) v31 = 1;
            if (v31 != 0) nw::gfx::cleanupAnim(&visibilityAnim);
            v27 += 16;
            v33 = v27 != v28 ? 0 : 1;
        } while ((v33 ^ 1) != 0);
    }
    nw::gfx::ResGraphicsFileData* data5 = mData;
    s32 materialAnimsOffset = data5->mMaterialAnimsOffset;
    s32 v34 = (s32)(materialAnimsOffset == 0 ? NULL : (u8*)data5 + materialAnimsOffset + 0x70);
    s32 v35 = v34 != 0 ? v34 + 0x1C : v34;
    s32 v36 = v35 + (mData->mMaterialAnimNum << 4);
    s32 v37 = v35 != v36 ? 0 : 1;
    if ((v37 ^ 1) != 0) {
        do {
            s32 v38 = field<s32>(v35, 0xC);
            s32 v39 = v38 == 0 ? 0 : v35 + v38 + 0xC;
            materialAnim = (nw::anim::ResAnim*)v39;
            if (v39 != 0) v39 = 1;
            if (v39 != 0) nw::gfx::cleanupAnim(&materialAnim);
            v35 += 16;
            v41 = v35 != v36 ? 0 : 1;
        } while ((v41 ^ 1) != 0);
    }
    nw::gfx::ResGraphicsFileData* data6 = mData;
    s32 skeletalAnimsOffset = data6->mSkeletalAnimsOffset;
    s32 v42 = (s32)(skeletalAnimsOffset == 0 ? NULL : (u8*)data6 + skeletalAnimsOffset + 0x68);
    s32 v43 = v42 != 0 ? v42 + 0x1C : v42;
    s32 v44 = v43 + (mData->mSkeletalAnimNum << 4);
    s32 v45 = v43 != v44 ? 0 : 1;
    if ((v45 ^ 1) != 0) {
        do {
            s32 v46 = field<s32>(v43, 0xC);
            s32 v47 = v46 == 0 ? 0 : v43 + v46 + 0xC;
            skeletalAnim = (nw::anim::ResAnim*)v47;
            if (v47 != 0) v47 = 1;
            if (v47 != 0) nw::gfx::cleanupAnim(&skeletalAnim);
            v43 += 16;
            v49 = v43 != v44 ? 0 : 1;
        } while ((v49 ^ 1) != 0);
    }
    nw::gfx::ResGraphicsFileData* data7 = mData;
    s32 texturesOffset = data7->mTexturesOffset;
    s32 v50 = (s32)(texturesOffset == 0 ? NULL : (u8*)data7 + texturesOffset + 0x28);
    s32 v51 = v50 != 0 ? v50 + 0x1C : v50;
    s32 v52 = v51 + (mData->mTextureNum << 4);
    s32 v53 = v51 != v52 ? 0 : 1;
    if ((v53 ^ 1) != 0) {
        do {
            s32 v54 = field<s32>(v51, 0xC);
            s32 v55 = v54 == 0 ? 0 : v51 + v54 + 0xC;
            texture = (nw::gfx::ResTexture*)v55;
            if (v55 != 0) v55 = 1;
            if (v55 != 0) nw::gfx::cleanupTexture(&texture);
            v51 += 16;
            v58 = v51 != v52 ? 0 : 1;
        } while ((v58 ^ 1) != 0);
    }
    nw::gfx::ResGraphicsFileData* data8 = mData;
    s32 shadersOffset = data8->mShadersOffset;
    s32 v59 = (s32)(shadersOffset == 0 ? NULL : (u8*)data8 + shadersOffset + 0x40);
    s32 v60 = v59 != 0 ? v59 + 0x1C : v59;
    s32 v61 = v60 + (mData->mShaderNum << 4);
    s32 v62 = v60 != v61 ? 0 : 1;
    if ((v62 ^ 1) != 0) {
        do {
            s32 v63 = field<s32>(v60, 0xC);
            s32 v64 = v63 == 0 ? 0 : v60 + v63 + 0xC;
            shader = (nw::gfx::ResShader*)v64;
            if (v64 != 0) v64 = 1;
            if (v64 != 0) nw::gfx::cleanupShader(&shader);
            v60 += 16;
            v67 = v60 != v61 ? 0 : 1;
        } while ((v67 ^ 1) != 0);
    }
    nw::gfx::ResGraphicsFileData* data9 = mData;
    s32 fogsOffset = data9->mFogsOffset;
    s32 v68 = (s32)(fogsOffset == 0 ? NULL : (u8*)data9 + fogsOffset + 0x58);
    s32 v69 = v68 != 0 ? v68 + 0x1C : v68;
    s32 v70 = v69 + (mData->mFogNum << 4);
    s32 v71 = v69 != v70 ? 0 : 1;
    if ((v71 ^ 1) != 0) {
        do {
            s32 v72 = field<s32>(v69, 0xC);
            s32 v73 = v72 == 0 ? 0 : v69 + v72 + 0xC;
            fog = (nw::gfx::ResFog*)v73;
            if (v73 != 0) v73 = 1;
            if (v73 != 0) nw::gfx::cleanupFog(&fog);
            v69 += 16;
            v76 = v69 != v70 ? 0 : 1;
        } while ((v76 ^ 1) != 0);
    }
    nw::gfx::ResGraphicsFileData* data10 = mData;
    s32 lightsOffset = data10->mLightsOffset;
    s32 v77 = (s32)(lightsOffset == 0 ? NULL : (u8*)data10 + lightsOffset + 0x50);
    s32 v78 = v77 != 0 ? v77 + 0x1C : v77;
    s32 v79 = v78 + (mData->mLightNum << 4);
    s32 v80 = v78 != v79 ? 0 : 1;
    if ((v80 ^ 1) != 0) {
        do {
            s32 v81 = field<s32>(v78, 0xC);
            s32 v82 = v81 == 0 ? 0 : v78 + v81 + 0xC;
            light = (nw::gfx::ResFragmentLight*)v82;
            if (v82 != 0) v82 = 1;
            if (v82 != 0) nw::gfx::cleanupLight(&light);
            v78 += 16;
            v85 = v78 != v79 ? 0 : 1;
        } while ((v85 ^ 1) != 0);
    }
    nw::gfx::ResGraphicsFileData* data11 = mData;
    s32 lookupTableSetsOffset = data11->mLookupTableSetsOffset;
    s32 v86 = (s32)(lookupTableSetsOffset == 0 ? NULL : (u8*)data11 + lookupTableSetsOffset + 0x30);
    s32 v87 = v86 != 0 ? v86 + 0x1C : v86;
    s32 v88 = v87 + (mData->mLookupTableSetNum << 4);
    s32 v89 = v87 != v88 ? 0 : 1;
    if ((v89 ^ 1) != 0) {
        do {
            s32 v90 = field<s32>(v87, 0xC);
            s32 v91 = v90 == 0 ? 0 : v87 + v90 + 0xC;
            lookupTableSet = (nw::gfx::ResLookupTableSet*)v91;
            if (v91 != 0) v91 = 1;
            if (v91 != 0) nw::gfx::cleanupLookupTableSet(&lookupTableSet);
            v87 += 16;
            v94 = v87 != v88 ? 0 : 1;
        } while ((v94 ^ 1) != 0);
    }
}

void nw::gfx::cleanupFog(nw::gfx::ResFog** fog)
{
    nw::gfx::ResLookupTable* table;
    nw::gfx::ResFog* fog2 = *fog;
    s32 lookupTableOffset = fog2->mLookupTableOffset;
    s32 v = (s32)(lookupTableOffset == 0 ? NULL : (u8*)fog2 + lookupTableOffset + 0xC4);
    table = (nw::gfx::ResLookupTable*)v;
    if (v != 0) nw::gfx::cleanupLookupTable(&table);
}

s32 nw::gfx::setupMesh(nw::gfx::ResMesh** mesh, nw::gfx::ResModel* model, nw::os::IAllocator* allocator)
{
    nw::gfx::CommandBuffer commandBuffer;
    nw::gfx::ResShader* b2c[2];
    nw::gfx::ResSeparateDataShape* shape;
    nw::gfx::ResShaderProgram* shaderProgram;
    s32 v30;
    s32 v31;
    s32 attribute;
    u8 dimension;
    s32 v37;
    s32 unscaledIndex;
    s32 scaleIndex;
    s32 v41;
    s32 material;
    s32 v42;
    nw::os::IAllocator* commandAllocator = allocator;
    s32 shapesOffset = model->mShapesOffset;
    if (!commandAllocator) commandAllocator = sDefaultAllocator;
    s32 shapeIndex = (*mesh)->mShapeIndex;
    s32 v = (s32)(shapesOffset == 0 ? NULL : (u8*)model + shapesOffset + 0xC8);
    s32 v2 = field<s32>(v, shapeIndex * 4);
    if (v2 != 0) shape = (nw::gfx::ResSeparateDataShape*)(v2 + (v + (shapeIndex << 2)));
    nw::gfx::ResMesh* mesh2 = *mesh;
    if (v2 == 0) shape = NULL;
    s32 materialIndex = mesh2->mMaterialIndex;
    s32 materialsOffset = model->mMaterialsOffset;
    s32 v3 = (s32)(materialsOffset == 0 ? NULL : (u8*)model + materialsOffset + 0xC0);
    if (v3 == 0) {
        material = 0;
    } else {
        s32 v5 = v3 + (materialIndex << 4);
        s32 v6 = field<s32>(v5, 0x28);
        material = v6 == 0 ? 0 : v6 + v5 + 0x28;
    }
    s32 v7 = field<s32>(material, 0x284);
    b2c[0] = v7 == 0 ? NULL : (nw::gfx::ResShader*)(material + v7 + 0x284);
    nw::gfx::ResShader* resShader = nw::gfx::resolveShaderReference((nw::gfx::ResShader**)b2c);
    s32 programsOffset = resShader->mProgramsOffset;
    s32 v9 = field<s32>(material, 0x28C);
    s32 v10 = (s32)(programsOffset == 0 ? NULL : (u8*)resShader + programsOffset + 0x2C);
    s32 v11 = field<s32>(v10, v9 * 4);
    if (v11 != 0) shaderProgram = (nw::gfx::ResShaderProgram*)(v11 + (v10 + (v9 << 2)));
    u32 typeInfo = shape->mTypeInfo;
    if (v11 == 0) shaderProgram = NULL;
    if ((s32)typeInfo == 0x10000001) {
        s32 activateSize = nw::gfx::getVertexActivateCommandSize(shape, shaderProgram);
        s32 deactivateSize = nw::gfx::getVertexDeactivateCommandSize(shape);
        b2c[1] = (nw::gfx::ResShader*)(deactivateSize + activateSize);
        s32 commands = vcall<s32>(commandAllocator, 0x8, (s32)b2c[1], 4);
        s32 v17 = (s32)b2c[1];
        commandBuffer.mSize = v17;
        commandBuffer.mEnd = (u32*)(v17 + commands);
        commandBuffer.mBegin = (u32*)commands;
        commandBuffer.mCurrent = (u32*)commands;
        nw::gfx::makeVertexActivateCommand(&commandBuffer, shape, shaderProgram);
        nw::gfx::makeVertexDeactivateCommand(&commandBuffer, shape);
        (*mesh)->mActivateCommand = (void*)commands;
        (*mesh)->mActivateCommandSize = activateSize;
        nw::gfx::ResMesh* mesh3 = *mesh;
        mesh3->mDeactivateCommand = (u8*)mesh3->mActivateCommand + activateSize;
        (*mesh)->mDeactivateCommandSize = deactivateSize;
        (*mesh)->mCommandAllocator = commandAllocator;
        nw::gfx::ResMesh* mesh4 = *mesh;
        mesh4->mFlags &= ~3;
        mesh4->mVertexScaleCommand[0] = 0;
        mesh4->mVertexScaleCommand[1] = 0;
        mesh4->mVertexScaleCommand[2] = 0;
        mesh4->mVertexScaleCommand[3] = 0;
        mesh4->mVertexScaleCommand[4] = 0;
        mesh4->mVertexScaleCommand[5] = 0;
        mesh4->mVertexScaleCommand[6] = 0;
        mesh4->mVertexScaleCommand[7] = 0;
        mesh4->mVertexScaleCommand[8] = 0;
        mesh4->mVertexScaleCommand[9] = 0;
        mesh4->mVertexScaleCommand[10] = 0;
        mesh4->mVertexScaleCommand[11] = 0;
        mesh4->mVertexScaleCommand[0] = (s32)(s32)0x80000007;
        mesh4->mVertexScaleCommand[1] = 0xF02C0;
        mesh4->mVertexScaleCommand[3] = 0x7F02C1;
        s32 interleavedStream = 0;
        nw::gfx::ResSeparateDataShape* resSeparateDataShape = shape;
        s32 attributeIndex = 0;
        s32 streamIndex = -1;
        s32 vertexAttributesOffset = shape->mVertexAttributesOffset;
        s32 v25 = (s32)(vertexAttributesOffset == 0 ? NULL : (u8*)shape + vertexAttributesOffset + 0x3C);
        s32 v26 = field<s32>(v25, 0x0);
        s32 firstAttribute = v26 == 0 ? 0 : v25 + v26;
        if ((field<s32>(firstAttribute, 0x8) & 2) != 0) {
            interleavedStream = firstAttribute;
            streamIndex = 0;
        }
        do {
            s32 v28 = interleavedStream;
            if (v28 != 0) v28 = 1;
            if (v28 == 0) {
                s32 vertexAttributesOffset2 = resSeparateDataShape->mVertexAttributesOffset;
                s32 v29 = (s32)(vertexAttributesOffset2 == 0 ? NULL : (u8*)resSeparateDataShape + vertexAttributesOffset2 + 0x3C);
                v30 = field<s32>(v29, attributeIndex * 4);
                v31 = v29 + (attributeIndex << 2);
                if (v30 != 0) goto LA1;
            } else {
                s32 v32 = field<s32>(interleavedStream, 0x2C);
                s32 v33 = v32 == 0 ? 0 : interleavedStream + v32 + 0x2C;
                v30 = field<s32>(v33, streamIndex * 4);
                v31 = v33 + (streamIndex << 2);
                if (v30 != 0) goto LA1;
            }
            attribute = 0;
            goto LA4;
        LA1:;
            attribute = v31 + v30;
        LA4:;
            s32 usage = field<s32>(attribute, 0x4);
            if (field<s8>(shaderProgram, usage + 0x4C) >= 0) {
                if ((field<s32>(attribute, 0x8) & 1) == 0) {
                    dimension = field<u8>(attribute, 0x28);
                    v37 = (u8)usage;
                    s32 scale = field<s32>(attribute, 0x2C);
                    switch (v37) {
                    case 0:
                        scaleIndex = 6;
                        break;
                    case 1:
                        scaleIndex = 5;
                        break;
                    case 2:
                        scaleIndex = 4;
                        break;
                    case 3:
                        scaleIndex = 2;
                        break;
                    case 4:
                        scaleIndex = 0xA;
                        break;
                    case 5:
                        scaleIndex = 9;
                        break;
                    case 6:
                        scaleIndex = 8;
                        break;
                    case 7:
                        scaleIndex = -2;
                        break;
                    case 8:
                        scaleIndex = 7;
                        break;
                    default:
                        scaleIndex = -1;
                        break;
                    }
                    if (scaleIndex >= 0) mesh4->mVertexScaleCommand[scaleIndex] = scale;
                } else {
                    dimension = field<u8>(attribute, 0x10);
                    v37 = (u8)usage;
                    switch (v37) {
                    case 0:
                        unscaledIndex = 6;
                        break;
                    case 1:
                        unscaledIndex = 5;
                        break;
                    case 2:
                        unscaledIndex = 4;
                        break;
                    case 3:
                        unscaledIndex = 2;
                        break;
                    case 4:
                        unscaledIndex = 0xA;
                        break;
                    case 5:
                        unscaledIndex = 9;
                        break;
                    case 6:
                        unscaledIndex = 8;
                        break;
                    case 7:
                        unscaledIndex = -2;
                        break;
                    case 8:
                        unscaledIndex = 7;
                        break;
                    default:
                        unscaledIndex = -1;
                        break;
                    }
                    if (unscaledIndex >= 0) mesh4->mVertexScaleCommand[unscaledIndex] = 0x3F800000;
                }
                if (dimension == 4) {
                    if (v37 == 3) {
                        v41 = mesh4->mFlags | 1;
                    } else {
                        if (v37 != 8) goto L100;
                        v41 = mesh4->mFlags | 2;
                    }
                    mesh4->mFlags = v41;
                }
            }
        L100:;
            if (interleavedStream != 0) {
                streamIndex++;
                if (field<s32>(interleavedStream, 0x28) > streamIndex) goto L124;
                interleavedStream = 0;
                streamIndex = -1;
            }
            attributeIndex++;
            v42 = attributeIndex;
            if (resSeparateDataShape->mVertexAttributeNum <= v42) {
                attributeIndex = -1;
            } else {
                s32 vertexAttributesOffset3 = resSeparateDataShape->mVertexAttributesOffset;
                s32 v43 = (s32)(vertexAttributesOffset3 == 0 ? NULL : (u8*)resSeparateDataShape + vertexAttributesOffset3 + 0x3C);
                s32 v44 = field<s32>(v43, v42 * 4);
                s32 nextAttribute = v44 == 0 ? 0 : v43 + (v42 << 2) + v44;
                if ((field<s32>(nextAttribute, 0x8) & 2) != 0) {
                    interleavedStream = nextAttribute;
                    streamIndex = 0;
                }
            }
        L124:;
        } while (-1 != attributeIndex >> 0x1F);
    }
    if ((0 >> 0x1F) + 1 != 0) {
        nw::gfx::ResMesh* mesh5 = *mesh;
        mesh5->mFlags |= 8;
    }
    return 0;
}

void nw::gfx::cleanupMesh(nw::gfx::ResMesh** mesh)
{
    nw::gfx::ResMesh* mesh2 = *mesh;
    mesh2->mFlags &= ~8;
    nw::gfx::ResMesh* mesh3 = *mesh;
    void* activateCommand = mesh3->mActivateCommand;
    if (activateCommand) {
        nw::os::IAllocator* commandAllocator = mesh3->mCommandAllocator;
        vcall<void>(commandAllocator, 0xC, (s32)activateCommand);
        (*mesh)->mActivateCommand = NULL;
        (*mesh)->mActivateCommandSize = 0;
        nw::gfx::ResMesh* mesh4 = *mesh;
        if (mesh4->mDeactivateCommand) {
            mesh4->mDeactivateCommand = NULL;
            (*mesh)->mDeactivateCommandSize = 0;
        }
    }
}

s32 nw::gfx::setupLight(nw::gfx::ResFragmentLight** light, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResLookupTable* angleTable;
    nw::gfx::ResLookupTable* distanceTable;
    s32 result = 0;
    nw::gfx::ResFragmentLight* light2 = *light;
    if (!light2 || (0x400000A2 & ~light2->mTypeInfo) != 0) light2 = NULL;
    if (light2) {
        s32 distanceSamplerOffset = light2->mDistanceSamplerOffset;
        nw::gfx::ResReferenceLookupTable* distanceReference = distanceSamplerOffset == 0 ? NULL : (nw::gfx::ResReferenceLookupTable*)((u8*)light2 + distanceSamplerOffset + 0x118);
        if (!distanceReference || (s32)(distanceReference->mTypeInfo & 0x40000000) == 0) distanceReference = NULL;
        s32 v2 = nw::gfx::setupLookupTableReference(distanceReference, file);
        s32 distanceSamplerOffset2 = light2->mDistanceSamplerOffset;
        s32 distanceResult = v2;
        s32 distanceSampler = (s32)(distanceSamplerOffset2 == 0 ? NULL : (u8*)light2 + distanceSamplerOffset2 + 0x118);
        if (distanceSampler != 0 && (distanceResult >> 0x1F) + 1 != 0) {
            distanceTable = distanceSamplerOffset2 == 0 ? NULL : (nw::gfx::ResLookupTable*)((u8*)light2 + distanceSamplerOffset2 + 0x118);
            result |= nw::gfx::setupLookupTable(&distanceTable);
        }
        s32 angleSamplerOffset = light2->mAngleSamplerOffset;
        result |= distanceResult;
        s32 angleSampler = (s32)(angleSamplerOffset == 0 ? NULL : (u8*)light2 + angleSamplerOffset + 0x11C);
        s32 v8 = result;
        if (angleSampler != 0) {
            s32 v9 = (s32)(angleSamplerOffset == 0 ? NULL : (u8*)light2 + angleSamplerOffset + 0x11C);
            s32 v10 = field<s32>(v9, 0x8);
            nw::gfx::ResReferenceLookupTable* angleReference = v10 == 0 ? NULL : (nw::gfx::ResReferenceLookupTable*)(v9 + v10 + 8);
            angleTable = (nw::gfx::ResLookupTable*)angleReference;
            if (!angleReference) {
                result = v8 | 8;
            } else {
                if ((s32)(angleReference->mTypeInfo & 0x40000000) == 0) angleReference = NULL;
                s32 angleResult = nw::gfx::setupLookupTableReference(angleReference, file);
                if ((angleResult >> 0x1F) + 1 != 0) result |= nw::gfx::setupLookupTable(&angleTable);
                result |= angleResult;
            }
        }
    }
    return result;
}

void nw::gfx::cleanupLight(nw::gfx::ResFragmentLight** light)
{
    nw::gfx::ResLookupTable* angleTable;
    nw::gfx::ResLookupTable* distanceTable;
    s32 v3;
    s32 v = 0;
    s32 light2 = (s32)*light;
    s32 v2 = light2;
    if (v2 == 0) {
        light2 = v;
        v3 = light2;
        if (v3 == 0) return;
    } else {
        s32 v4 = 0x400000A2 & ~field<s32>(light2, 0x0);
        if (v4 == 0) {
            v3 = light2;
            if (v3 == 0) return;
        } else {
            light2 = v;
            v3 = light2;
            if (v3 == 0) return;
        }
    }
    s32 v5 = field<s32>(light2, 0x118);
    s32 v6 = v5 == 0 ? v : light2 + v5 + 0x118;
    distanceTable = (nw::gfx::ResLookupTable*)v6;
    if (v6 != 0) nw::gfx::cleanupLookupTable(&distanceTable);
    s32 v9 = field<s32>(v3, 0x11C);
    light2 = v9 == 0 ? v : v3 + v9 + 0x11C;
    if (light2 != 0) {
        s32 v10 = field<s32>(light2, 0x8);
        light2 += 8;
        if (v10 != 0) v = v10 + light2;
        angleTable = (nw::gfx::ResLookupTable*)v;
        if (v != 0) nw::gfx::cleanupLookupTable(&angleTable);
    }
}

s32 nw::gfx::setupModel(nw::gfx::ResModel** model, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResMesh* resMesh;
    nw::gfx::ResMaterial resShape2;
    nw::gfx::ResShape* resShape;
    s32 result = 0;
    s32 shapeNum = (*model)->mShapeNum;
    for (s32 v2 = 0; v2 < shapeNum; v2++) {
        nw::gfx::ResModel* model2 = *model;
        s32 shapesOffset = model2->mShapesOffset;
        s32 v3 = (s32)(shapesOffset == 0 ? NULL : (u8*)model2 + shapesOffset + 0xC8);
        s32 v4 = field<s32>(v3, v2 * 4);
        s32 shape = v4 == 0 ? 0 : v3 + (v2 << 2) + v4;
        if ((field<s32>(shape, 0x18) & 1) == 0) {
            nw::gfx::ResModel* model3 = *model;
            s32 shapesOffset2 = model3->mShapesOffset;
            s32 v6 = (s32)(shapesOffset2 == 0 ? NULL : (u8*)model3 + shapesOffset2 + 0xC8);
            s32 v7 = field<s32>(v6, v2 * 4);
            resShape = v7 != 0 ? (nw::gfx::ResShape*)(v6 + (v2 << 2) + v7) : NULL;
            result |= nw::gfx::setupShape(&resShape, allocator);
        }
    }
    s32 materialNum = (*model)->mMaterialNum;
    for (s32 i = 0; i < materialNum; i++) {
        nw::gfx::ResModel* model4 = *model;
        s32 materialsOffset = model4->mMaterialsOffset;
        s32 material = (s32)(materialsOffset == 0 ? NULL : (u8*)model4 + materialsOffset + 0xC0);
        if (material != 0) {
            s32 v10 = material + (i << 4);
            s32 v11 = field<s32>(v10, 0x28);
            material = v11 == 0 ? 0 : v10 + v11 + 0x28;
        }
        s32 v12 = field<s32>(material, 0x18) & 64;
        if ((s32)((u32)v12 >> 6) == 0) {
            nw::gfx::ResModel* model5 = *model;
            s32 materialsOffset2 = model5->mMaterialsOffset;
            s32 v13 = (s32)(materialsOffset2 == 0 ? NULL : (u8*)model5 + materialsOffset2 + 0xC0);
            if (v13 != 0) {
                s32 v14 = v13 + (i << 4);
                s32 v15 = field<s32>(v14, 0x28);
                v13 = v15 == 0 ? 0 : v14 + v15 + 0x28;
            }
            resShape2.mData = (nw::gfx::ResMaterialData*)v13;
            result |= nw::gfx::setupMaterial(&resShape2, allocator, file);
        }
    }
    if ((result & 2) == 0) {
        s32 meshNum = (*model)->mMeshNum;
        for (s32 j = 0; j < meshNum; j++) {
            nw::gfx::ResModel* model6 = *model;
            s32 meshesOffset = model6->mMeshesOffset;
            s32 v17 = (s32)(meshesOffset == 0 ? NULL : (u8*)model6 + meshesOffset + 0xB8);
            s32 v18 = field<s32>(v17, j * 4);
            s32 mesh = v18 == 0 ? 0 : v17 + (j << 2) + v18;
            resMesh = (nw::gfx::ResMesh*)mesh;
            s32 v20 = field<s32>(mesh, 0x2C) & 8;
            if ((s32)((u32)v20 >> 3) == 0) nw::gfx::setupMesh(&resMesh, *model, allocator);
        }
    }
    return result;
}

void nw::gfx::cleanupModel(nw::gfx::ResModel** model)
{
    nw::gfx::ResMesh* resMesh;
    nw::gfx::ResMaterial resShape2;
    nw::gfx::ResShape* resShape;
    s32 i = 0;
    s32 v = i;
    s32 shapeNum = (*model)->mShapeNum;
    if (shapeNum > 0) {
        do {
            nw::gfx::ResModel* model2 = *model;
            s32 shapesOffset = model2->mShapesOffset;
            s32 v2 = (s32)(shapesOffset == 0 ? (u8*)(void*)v : (u8*)model2 + shapesOffset + 0xC8);
            s32 v3 = field<s32>(v2, i * 4);
            s32 shape = v3 == 0 ? v : v2 + (i << 2) + v3;
            if ((field<s32>(shape, 0x18) & 1) != 0) {
                nw::gfx::ResModel* model3 = *model;
                s32 shapesOffset2 = model3->mShapesOffset;
                s32 v5 = (s32)(shapesOffset2 == 0 ? (u8*)(void*)v : (u8*)model3 + shapesOffset2 + 0xC8);
                s32 v6 = field<s32>(v5, i * 4);
                resShape = v6 == 0 ? (nw::gfx::ResShape*)v : (nw::gfx::ResShape*)(v5 + (i << 2) + v6);
                nw::gfx::cleanupShape(&resShape);
            }
            i++;
        } while (i < shapeNum);
    }
    s32 materialNum = (*model)->mMaterialNum;
    for (s32 j = 0; j < materialNum; j++) {
        nw::gfx::ResModel* model4 = *model;
        s32 materialsOffset = model4->mMaterialsOffset;
        s32 material = (s32)(materialsOffset == 0 ? (u8*)(void*)v : (u8*)model4 + materialsOffset + 0xC0);
        if (material != 0) {
            s32 v10 = material + (j << 4);
            s32 v11 = field<s32>(v10, 0x28);
            material = v11 == 0 ? v : v10 + v11 + 0x28;
        }
        resShape2.mData = (nw::gfx::ResMaterialData*)material;
        nw::gfx::cleanupMaterial(&resShape2);
    }
    s32 meshNum = (*model)->mMeshNum;
    for (s32 k = 0; k < meshNum; k++) {
        nw::gfx::ResModel* model5 = *model;
        s32 meshesOffset = model5->mMeshesOffset;
        s32 v14 = (s32)(meshesOffset == 0 ? (u8*)(void*)v : (u8*)model5 + meshesOffset + 0xB8);
        s32 v15 = field<s32>(v14, k * 4);
        resMesh = v15 == 0 ? (nw::gfx::ResMesh*)v : (nw::gfx::ResMesh*)(v14 + (k << 2) + v15);
        nw::gfx::cleanupMesh(&resMesh);
    }
}

s32 nw::gfx::setupShape(nw::gfx::ResShape** shape, nw::os::IAllocator* allocator)
{
    nw::gfx::ResShape* shape2 = *shape;
    u32 typeInfo = shape2->mTypeInfo;
    if ((s32)typeInfo == 0x10000001) {
        ((void (*)(s32, s32))sSetupSeparateDataShapeFunc)((s32)allocator, (s32)shape2);
        nw::gfx::ResShape* shape3 = *shape;
        shape3->mFlags |= 1;
    } else if ((s32)typeInfo == 0x10000002) {
        ((void (*)(s32, s32))sSetupParticleShapeFunc)((s32)allocator, (s32)shape2);
        nw::gfx::ResShape* shape4 = *shape;
        shape4->mFlags |= 1;
    }
    return 0;
}

void nw::gfx::cleanupShape(nw::gfx::ResShape** shape)
{
    nw::gfx::ResShape* shape2 = *shape;
    u32 typeInfo = shape2->mTypeInfo;
    if ((s32)typeInfo == 0x10000001) {
        ((void (*)(s32))sCleanupSeparateDataShapeFunc)((s32)shape2);
        nw::gfx::ResShape* shape3 = *shape;
        shape3->mFlags &= ~1;
        return;
    }
    if ((s32)typeInfo == 0x10000002) {
        ((void (*)(s32))sCleanupParticleShapeFunc)((s32)shape2);
        nw::gfx::ResShape* shape4 = *shape;
        shape4->mFlags &= ~1;
    }
}

s32 nw::gfx::setupResolvedShader(nw::gfx::ResShader** shader, nw::os::IAllocator* allocator)
{
    nw::gfx::ResShader* shader2 = *shader;
    s32 v = 0;
    u32 typeInfo = shader2->mTypeInfo;
    if ((s32)typeInfo == (s32)(s32)0x80000001) {
        v |= ((s32 (*)(s32, s32))sSetupReferenceShaderFunc)((s32)allocator, (s32)shader2);
    } else if ((s32)typeInfo == (s32)(s32)0x80000002) {
        v |= ((s32 (*)(s32, s32))sSetupBinaryShaderFunc)((s32)allocator, (s32)shader2);
    }
    return v;
}

void nw::gfx::cleanupShader(nw::gfx::ResShader** shader)
{
    s32 programOffset;
    s32 v21;
    nw::gfx::ResShader* shader2 = *shader;
    if (!shader2 || (s32)((s32)0x80000002 & ~shader2->mTypeInfo) != 0) shader2 = NULL;
    if (shader2) {
        void* commandCache = shader2->mCommandCache;
        nw::os::IAllocator* allocator = shader2->mAllocator;
        if (commandCache) {
            vcall<void>(allocator, 0xC, (s32)commandCache);
            shader2->mCommandCache = NULL;
            shader2->mCommandCacheSize = 0;
        }
        nw::gfx::ShaderBinaryInfo* binaryInfo = shader2->mBinaryInfo;
        if (binaryInfo) {
            nw::os::IAllocator* allocator2 = shader2->mAllocator;
            vcall<void>(allocator2, 0xC, (s32)binaryInfo);
            shader2->mBinaryInfo = NULL;
        }
        s32 programsOffset = shader2->mProgramsOffset;
        s32* p = &shader2->mProgramsOffset;
        if (programsOffset != 0) programOffset = (s32)((u8*)p + programsOffset);
        s32 programNum = shader2->mProgramNum;
        if (programsOffset == 0) programOffset = 0;
        s32 programOffsetsEnd = programOffset + (programNum << 2);
        s32 v6 = programOffset != programOffsetsEnd ? 0 : 1;
        if ((v6 ^ 1) != 0) {
            do {
                s32 v7 = field<s32>(programOffset, 0x0);
                s32 program = v7 == 0 ? 0 : v7 + programOffset;
                s32 v9 = program == 0 ? program : 1;
                if (v9 != 0) {
                    s32 v10 = field<s32>(program, 0x14);
                    s32 i = 0;
                    if (v10 > 0) {
                        do {
                            s32 v11 = field<s32>(program, 0x18);
                            s32 v12 = v11 == 0 ? 0 : v11 + program + 0x18;
                            s32 v13 = field<s32>(v12, i * 4);
                            s32 v14 = v12 + (i << 2);
                            i++;
                            s32 v15 = v13 == 0 ? 0 : v14 + v13;
                            field<s32>(v15, 0x8) = -1;
                            field<u8>(v15, 0x5) = 0;
                        } while (i < v10);
                    }
                    field<s32>(program, 0x74) = 0;
                    s32 commandCachePart = field<s32>(program, 0x7C);
                    if (commandCachePart != 0) {
                        s32 v17 = field<s32>(program, 0x84);
                        s32 commandAllocator = field<s32>(v17 == 0 ? 0 : program + v17 + 0x84, 0x44);
                        vcall<void>(commandAllocator, 0xC, commandCachePart);
                        field<s32>(program, 0x7C) = 0;
                        field<s32>(program, 0x80) = 0;
                    }
                }
                programOffset += 4;
                v21 = programOffset != programOffsetsEnd ? 0 : 1;
            } while ((v21 ^ 1) != 0);
        }
        for (s32 j = 0; shader2->mShaderObjectNum > j; j++) {
            s32 shaderObjectsOffset = shader2->mShaderObjectsOffset;
            s32 v22 = (s32)(shaderObjectsOffset == 0 ? NULL : (u8*)shader2 + shaderObjectsOffset + 0x34);
            if (field<s32>(v22, j * 4) != 0) field<s32>(shaderObjectsOffset == 0 ? NULL : (u8*)shader2 + shaderObjectsOffset + 0x34, j * 4) = 0;
        }
        shader2->mAllocator = NULL;
    }
}

s32 nw::gfx::makeVertexDeactivateCommand(nw::gfx::CommandBuffer* buffer, nw::gfx::ResSeparateDataShape* shape)
{
    s32 hasRoom;
    s32 registerNum = 0;
    s32 loaderNum = registerNum;
    s32 wordNum = registerNum;
    u32* current = buffer->mCurrent;
    s32 vertexAttributeNum = shape->mVertexAttributeNum;
    s32 v3 = registerNum;
    if (!current) current = sCommandPointer;
    s32 v4 = registerNum;
    if (vertexAttributeNum > 0) {
        do {
            s32 vertexAttributesOffset = shape->mVertexAttributesOffset;
            s32 v5 = (s32)(vertexAttributesOffset == 0 ? (u8*)(void*)v4 : (u8*)shape + vertexAttributesOffset + 0x3C);
            s32 v6 = field<s32>(v5, v3 * 4);
            s32 attribute = v6 == 0 ? v4 : v5 + (v3 << 2) + v6;
            s32 attributeFlags = field<s32>(attribute, 0x8);
            if ((attributeFlags & 1) != 0) {
                registerNum++;
            } else {
                current[wordNum] = v4;
                if ((attributeFlags & 2) == 0) {
                    u32* p = &current[wordNum];
                    wordNum += 2;
                    registerNum++;
                    p[1] = (u16)(loaderNum * 3 + 0x205) | 0xF0000;
                } else {
                    current[wordNum + 1] = (u16)(loaderNum * 3 + 0x205) | 0xF0000;
                    wordNum += 2;
                    registerNum += field<s32>(attribute, 0x28);
                }
                loaderNum++;
            }
            v3++;
        } while (v3 < vertexAttributeNum);
    }
    current[wordNum] = 0x76543210;
    current[wordNum + 1] = (s32)(s32)0x801F02BB;
    current[wordNum + 2] = 0xBA98;
    current[wordNum + 3] = v4;
    current[wordNum + 4] = (lsl(1, registerNum) << 16) - 0x20000 | (registerNum << 0x1C) + (s32)(s32)0xF0000000;
    s32 commandWordNum = wordNum + 6;
    current[wordNum + 5] = 0xF0202;
    if (registerNum - 1 > 0) {
        u32* registerCommand = &current[commandWordNum];
        s32 j = 1;
        s32 v10 = registerNum - 1;
        do {
            *registerCommand = j;
            registerCommand[1] = (s32)(s32)0x803F0232;
            registerCommand[2] = v4;
            v10--;
            registerCommand[3] = v4;
            registerCommand[4] = v4;
            registerCommand[5] = v4;
            j++;
            registerCommand = &registerCommand[6];
        } while (v10 != 0);
        commandWordNum = commandWordNum + registerNum * 6 - 6;
    }
    u32* current2 = buffer->mCurrent;
    s32 usedSize = commandWordNum << 2;
    if (current2) {
        if ((u32)(s32)((u8*)current2 + usedSize) <= (u32)(s32)buffer->mEnd) goto L6D;
    } else if ((u32)(s32)((u8*)sCommandPointer + usedSize) <= (u32)(s32)sCommandBufferEnd) {
        goto L6D;
    }
    hasRoom = 0;
    goto L70;
L6D:;
    hasRoom = 1;
L70:;
    if (hasRoom != 0) {
        if (current2) {
            buffer->mCurrent = (u32*)((u8*)current2 + usedSize);
        } else {
            sCommandPointer = (u32*)((u8*)sCommandPointer + usedSize);
        }
    }
    return usedSize;
}

s32 nw::gfx::getVertexActivateCommandSize(nw::gfx::ResSeparateDataShape* shape, nw::gfx::ResShaderProgram* shaderProgram)
{
    s32 wordNum = 0xC;
    s32 vertexAttributeNum = shape->mVertexAttributeNum;
    s32 i = 0;
    if (vertexAttributeNum > 0) {
        s32 vertexAttributesOffset = shape->mVertexAttributesOffset;
        do {
            s32 v2 = (s32)(vertexAttributesOffset == 0 ? NULL : (u8*)shape + vertexAttributesOffset + 0x3C);
            s32 v3 = field<s32>(v2, i * 4);
            s32 v4 = v2 + (i << 2);
            i++;
            s32 attribute = v3 == 0 ? 0 : v4 + v3;
            wordNum = (field<s32>(attribute, 0x8) & 1) == 0 ? wordNum + 4 : wordNum + 6;
        } while (i < vertexAttributeNum);
    }
    if (shaderProgram->mGeometryExeIndex >= 0) wordNum += 4;
    return wordNum << 2;
}

s32 nw::gfx::getVertexDeactivateCommandSize(nw::gfx::ResSeparateDataShape* shape)
{
    s32 registerNum = 0;
    s32 wordNum = registerNum;
    s32 vertexAttributeNum = shape->mVertexAttributeNum;
    s32 v2 = registerNum;
    if (vertexAttributeNum > 0) {
        s32 vertexAttributesOffset = shape->mVertexAttributesOffset;
        do {
            s32 v3 = (s32)(vertexAttributesOffset == 0 ? NULL : (u8*)shape + vertexAttributesOffset + 0x3C);
            s32 v4 = field<s32>(v3, v2 * 4);
            s32 attribute = v4 == 0 ? 0 : v3 + (v2 << 2) + v4;
            s32 v6 = field<s32>(attribute, 0x8);
            if ((v6 & 1) != 0) {
                registerNum++;
            } else {
                if ((v6 & 2) != 0) attribute = field<s32>(attribute, 0x28);
                wordNum += 2;
                registerNum = (v6 & 2) == 0 ? registerNum + 1 : registerNum + attribute;
            }
            v2++;
        } while (v2 < vertexAttributeNum);
    }
    s32 totalWordNum = wordNum + 6;
    if (registerNum - 1 > 0) totalWordNum = totalWordNum + registerNum * 6 - 6;
    return totalWordNum << 2;
}

void nw::eft::GraphicsFileResource::doCreate_(u8* buffer, u32 bufferSize, sead::Heap* heap)
{
    mGraphicsFile.mData = (nw::gfx::ResGraphicsFileData*)buffer;
}

nw::eft::GraphicsFileResource::GraphicsFileResource()
{
    mGraphicsFile.mData = NULL;
}

nw::eft::GraphicsFileResource::~GraphicsFileResource()
{
    nw::gfx::ResGraphicsFileData* resGraphicsFileData = mGraphicsFile.mData;
    if (resGraphicsFileData) mGraphicsFile.cleanup();
}

s32 nw::eft::GraphicsFileResource::getLoadDataAlignment()
{
    return 128;
}

void nw::gfx::makeVertexActivateCommand(nw::gfx::CommandBuffer* buffer, nw::gfx::ResSeparateDataShape* shape, nw::gfx::ResShaderProgram* shaderProgram)
{
    s32 b68[14];
    s32 v50;
    s32 v51;
    s32 v74;
    s32 ownerShaderOffset = shaderProgram->mOwnerShaderOffset;
    s32 i = 0;
    s32 j = 16;
    u16 v = field<u16>(field<s32>(field<s32>(ownerShaderOffset == 0 ? NULL : (u8*)shaderProgram + ownerShaderOffset + 0x84, 0x40), shaderProgram->mVertexExeIndex * 4 + 0x8), 0x10);
    s32 v2 = i;
    do {
        if ((v & lsl(1, v2)) != 0) i++;
        j--;
        v2++;
    } while (j != 0);
    b68[12] = i;
    s32 v3 = nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000));
    b68[11] = v3;
    b68[13] = (s32)shape;
    shape->mBaseAddress = v3;
    s32 v5 = b68[12];
    s32 k = 0;
    b68[10] = field<s32>(b68[13], 0x38);
    s32 v6 = 0xC;
    u32* current = buffer->mCurrent;
    if (!current) current = sCommandPointer;
    b68[9] = (s32)current;
    *current = v5 - 1 | (s32)0xA0000000;
    field<s32>(b68[9], 0x4) = 0xB02B9;
    field<s32>(b68[9], 0x8) = v5 - 1;
    field<s32>(b68[9], 0xC) = 0x10242;
    field<s32>(b68[9], 0x10) = 0;
    field<s32>(b68[9], 0x14) = (s32)(s32)0x801F02BB;
    field<s32>(b68[9], 0x18) = 0;
    field<s32>(b68[9], 0x1C) = 0;
    s32 v7 = k;
    field<s32>(b68[9], 0x20) = (u32)b68[11] >> 3;
    field<s32>(b68[9], 0x24) = (s32)(s32)0x802F0200;
    field<s32>(b68[9], 0x28) = 0;
    field<s32>(b68[9], 0x2C) = (v5 << 0x1C) + (s32)(s32)0xF0000000;
    s32 v8 = b68[9];
    b68[5] = k;
    b68[8] = v8 + 16;
    s32 v9 = b68[9];
    b68[3] = k;
    b68[7] = v9 + 0x28;
    b68[6] = b68[9] + 0x2C;
    if (b68[10] > 0) {
        do {
            s32 v10 = b68[13];
            s32 v11 = field<s32>(v10, 0x3C);
            s32 v12 = v10 + 0x3C;
            if (v11 != 0) v12 += v11;
            s32 v13 = b68[3];
            if (v11 == 0) v12 = 0;
            s32 v15 = field<s32>(v12, v13 * 4);
            s32 v14 = v12 + (v13 << 2);
            if (v15 != 0) v15 += v14;
            s32 v16 = field<s32>(v15, 0x8);
            if ((v16 & 1) == 0) {
                if ((v16 & 2) == 0) {
                    s32 v17 = k + ((u32)(k >> 0x1F) >> 0x1D);
                    s32 v18 = (v17 & ~7) + b68[8];
                    u8 v19 = field<u8>(shaderProgram, field<s32>(v15, 0x4) + 0x4C);
                    s32 v20 = (k - (v17 & ~7)) * 4;
                    field<s32>(v18, 0x0) = field<s32>(v18, 0x0) | lsl(v19 & 0xF, v20);
                    s32 v21 = field<s32>(v15, 0x24);
                    v7 |= lsl(1, v19);
                    s32 v22 = field<u8>(v15, 0x28);
                    s32 v23 = 0;
                    if (v21 != 0x1400) {
                        if (v21 - 0x1400 == 1) {
                            v23 = 1;
                        } else if (v21 - 0x1401 == 1) {
                            v23 = 2;
                        } else if (v21 - 0x1401 == 5) {
                            v23 = 3;
                        }
                    }
                    s32 v24 = b68[7] + (v17 >> 3 << 2);
                    field<s32>(v24, 0x0) = field<s32>(v24, 0x0) | lsl(v23 + (v22 << 2) - 4, v20);
                    void* p = (void*)field<s32>(v15, 0x1C);
                    if (!p) {
                        s32 v25 = field<s32>(v15, 0x18);
                        p = v25 == 0 ? NULL : (void*)(v15 + v25 + 0x18);
                    }
                    s32 v26 = nngxGetPhysicalAddr(p);
                    field<s32>(b68[9], v6 * 4) = v26 - b68[11];
                    s32 v28 = b68[5];
                    s32 v29 = b68[9] + (v6 << 2);
                    field<s32>(v29, 0x4) = (u16)(v28 * 3 + 0x203) | (s32)0x802F0000;
                    field<s32>(v29, 0x8) = k;
                    if (v21 != 0x1400 && v21 - 0x1400 != 1) v22 = v21 - 0x1401 == 1 ? v22 << 1 : (v21 - 0x1401 == 5 ? v22 << 2 : 0);
                    k++;
                    v6 += 4;
                    field<s32>(v29, 0xC) = (v22 << 16) + 0x10000000;
                } else {
                    b68[2] = v15;
                    void* p2 = (void*)field<s32>(v15, 0x1C);
                    if (!p2) {
                        s32 v30 = field<s32>(v15, 0x18);
                        p2 = v30 == 0 ? NULL : (void*)(v15 + v30 + 0x18);
                    }
                    s32 v31 = nngxGetPhysicalAddr(p2);
                    s32 v33 = field<s32>(b68[2], 0x28);
                    field<s32>(b68[9], v6 * 4) = v31 - b68[11];
                    s32 v34 = b68[5];
                    s32 v35 = b68[9] + (v6 << 2);
                    v6 += 4;
                    field<s32>(v35, 0x4) = (u16)(v34 * 3 + 0x203) | (s32)0x802F0000;
                    field<s32>(v35, 0x8) = 0;
                    field<s32>(v35, 0xC) = field<s32>(b68[2], 0x24) << 16 | v33 << 0x1C;
                    s32 v36 = 0;
                    if (v33 > 0) {
                        do {
                            s32 v37 = b68[2];
                            s32 v38 = field<s32>(v37, 0x2C);
                            s32 v39 = v38 == 0 ? 0 : v37 + v38 + 0x2C;
                            s32 v40 = field<s32>(v39, v36 * 4);
                            s32 v41 = v40 != 0 ? v40 + (v39 + (v36 << 2)) : v40;
                            s32 v42 = k + ((u32)(k >> 0x1F) >> 0x1D);
                            s32 v43 = b68[8] + (v42 & ~7);
                            u8 v44 = field<u8>(shaderProgram, field<s32>(v41, 0x4) + 0x4C);
                            s32 v45 = (k - (v42 & ~7)) * 4;
                            field<s32>(v43, 0x0) = field<s32>(v43, 0x0) | lsl(v44 & 0xF, v45);
                            v7 |= lsl(1, v44);
                            s32 v46 = field<s32>(v41, 0x24);
                            u8 v47 = field<u8>(v41, 0x28);
                            s32 v48 = 0;
                            if (v46 != 0x1400) {
                                if (v46 - 0x1400 == 1) {
                                    v48 = 1;
                                } else if (v46 - 0x1401 == 1) {
                                    v48 = 2;
                                } else if (v46 - 0x1401 == 5) {
                                    v48 = 3;
                                }
                            }
                            s32 v49 = b68[7] + (v42 >> 3 << 2);
                            field<s32>(v49, 0x0) = field<s32>(v49, 0x0) | lsl(v48 + (v47 << 2) - 4, v45);
                            if (v36 >= 8) {
                                field<s32>(v35, 0xC) = field<s32>(v35, 0xC) | lsl(k, (v36 << 2) - 32);
                            } else {
                                field<s32>(v35, 0x8) = field<s32>(v35, 0x8) | lsl(k, v36 << 2);
                            }
                            v36++;
                            k++;
                        } while (v36 < v33);
                    }
                }
                b68[5]++;
            }
            v50 = b68[3] + 1;
            v51 = b68[10];
            b68[3] = v50;
        } while (v50 < v51);
    }
    b68[4] = (s32)(s32)0x803F0232;
    for (s32 m = 0; m < b68[10]; m++) {
        s32 v52 = b68[13];
        s32 v53 = field<s32>(v52, 0x3C);
        s32 v54 = v53 == 0 ? 0 : v52 + v53 + 0x3C;
        s32 v55 = field<s32>(v54, m * 4);
        s32 v56 = v55 == 0 ? 0 : v54 + (m << 2) + v55;
        if ((field<s32>(v56, 0x8) & 1) != 0) {
            u8 v57 = field<u8>(shaderProgram, field<s32>(v56, 0x4) + 0x4C);
            s32 v58 = k + ((u32)(k >> 0x1F) >> 0x1D) & ~7;
            s32 v59 = b68[8] + v58;
            v7 |= lsl(1, v57);
            field<s32>(v59, 0x0) = field<s32>(v59, 0x0) | lsl(v57 & 0xF, (k - v58) * 4);
            b68[0] = 0;
            b68[1] = 0;
            b68[2] = 0;
            b68[3] = 0;
            s32 v60 = field<s32>(v56, 0x18);
            s32 v61 = field<s32>(v56, 0x1C);
            for (s32 n = 0; n < v60; n++) {
                s32 v62 = field<s32>(v61 != 0 ? v61 + v56 + 0x1C : v61, n * 4);
                s32 v63 = v62 & (s32)0x80000000;
                if (v63 != 0) v63 = 0x800000;
                s32 v64 = v62 & 0x7FFFFFFF;
                if (v64 != 0) v64 = (s32)((u32)(v62 << 1) >> 0x18) - 64;
                if (v64 >= 0) v63 = v64 <= 0x7F ? (s32)(v63 | (u32)(v62 & 0x7FFFFF) >> 7 | (v64 & 0x7F) << 16) : 0x7F0000;
                b68[n] = v63;
            }
            field<s32>(b68[9], v6 * 4) = k;
            s32 v65 = b68[9] + (v6 << 2);
            v6 += 6;
            field<s32>(v65, 0x4) = b68[4];
            field<s32>(v65, 0x8) = b68[3] << 8 | (u32)b68[2] >> 16;
            field<s32>(v65, 0xC) = b68[2] << 16 | (u32)b68[1] >> 8;
            field<s32>(v65, 0x10) = b68[0] | b68[1] << 0x18;
            field<s32>(v65, 0x14) = 0;
            s32 v66 = k + 16;
            k++;
            field<s32>(b68[6], 0x0) |= lsl(1, v66);
        }
    }
    s32 v67 = b68[12];
    while ((u32)k < (u32)v67) {
        s32 v68 = field<s8>(shaderProgram, v67 + 0x4B);
        while ((v7 & lsl(1, v68)) != 0) {
            v68--;
        }
        s32 v69 = k + ((u32)(k >> 0x1F) >> 0x1D) & ~7;
        s32 v70 = b68[8] + v69;
        v7 |= lsl(1, v68);
        field<s32>(v70, 0x0) = field<s32>(v70, 0x0) | lsl(v68 & 0xF, (k - v69) * 4);
        s32 v71 = k + 16;
        k++;
        field<s32>(b68[6], 0x0) |= lsl(1, v71);
        v67 = b68[12];
    }
    if (shaderProgram->mGeometryExeIndex >= 0) {
        field<s32>(b68[9], v6 * 4) = 0x76543210;
        s32 v72 = b68[9] + (v6 << 2);
        v6 += 4;
        field<s32>(v72, 0x4) = 0xF028B;
        field<s32>(v72, 0x8) = (s32)(s32)0xFEDCBA98;
        field<s32>(v72, 0xC) = 0xF028C;
    }
    s32 v73 = v6 << 2;
    u32* current2 = buffer->mCurrent;
    if (current2) {
        if ((u32)(s32)((u8*)current2 + v73) <= (u32)(s32)buffer->mEnd) goto L1D0;
    } else if ((u32)(s32)((u8*)sCommandPointer + v73) <= (u32)(s32)sCommandBufferEnd) {
        goto L1D0;
    }
    v74 = 0;
    goto L1D3;
L1D0:;
    v74 = 1;
L1D3:;
    if (v74 != 0) {
        if (!current2) {
            sCommandPointer = (u32*)((u8*)sCommandPointer + v73);
            return;
        }
        buffer->mCurrent = (u32*)((u8*)current2 + v73);
    }
}
