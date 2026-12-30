#include "Library/Execute/ExecutorActorModelDraw.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Eft/EmitterCompactCalc.hpp"
#include "Library/Execute/CommandListCacheUse.hpp"
#include "Library/Execute/ExecutorActorModelDrawBase.hpp"
#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Library/Execute/MaterialDrawEntry.hpp"
#include "Library/Fog/FogDirector.hpp"
#include "Library/Fog/ViewUpdater.hpp"
#include "Library/LiveActor/ActorLightSend.hpp"
#include "Library/LiveActor/ActorLightType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/Fog.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/FragmentShaderSetup.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/GfxCommandUniform.hpp"
#include "Library/Nw/GfxFrameBufferFlush.hpp"
#include "Library/Nw/GfxMaterial.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/MaterialTextureCoordinator.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/RenderContext.hpp"
#include "Library/Nw/RenderContextTarget.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResMeshNodeVisibility.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/ShaderContextCreate.hpp"
#include "Library/Nw/ShaderReference.hpp"
#include "Library/Nw/ShadowTexture.hpp"
#include "Library/Nw/TextureMatrixMode.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern f32 data_003AEB98;
extern f32 data_003AEB9C;
extern f32 data_003AEBA0;
extern f32 data_003AEBA4;
extern f32 data_003AEBA8;
extern f32 data_003AEBAC;
extern u8 data_003F0344;
extern u8 data_003F0345;
extern u8 data_003F0346;
extern u8 data_003F0347;
extern u8 data_003F0348;
extern u8 data_003F0349;
extern u8 data_003F034A;
extern s8 data_003F034B;
extern u8 data_003F034C;
extern u8 data_003F03EC[];
extern u8 data_003F1474;
extern u8 data_003F1475;
extern s8 data_003F1476;
extern s8 data_003F1477;
extern s8 data_003F1478;
extern s8 data_003F1479;
extern u8 data_003F147A;
extern u8 data_003F147B;
extern s32 data_003F147C;
extern u8 data_003F148C[];
extern s32 data_003F149C;
extern s32 data_003F14A4;
extern s32 data_003F14A8;
extern s32 data_003F14AC;
extern s32 data_003F14C4;
extern s32 data_003F14D0;
extern s32 data_003F14D4;
extern s32 data_003F14D8;
extern s32 data_003F14DC;
extern s32 data_003F14E0;
extern s32 data_003F38A4;
extern s32 data_00430CD8;
extern s32 data_00430CDC;
extern s32 data_00430CE0;
extern s32 data_00430CE4;
extern s32 data_00430CE8;

void nw::gfx::drawMesh(nw::gfx::ResMesh* mesh, nw::gfx::Model* model, nw::gfx::ShaderContext* shaderContext, nw::gfx::Model** lastModel, bool isUseIdentityMatrix)
{
    s32 shape;
    u32* p5;
    u32* p3;
    nw::gfx::ResTransformNode* resModel = model->mResource;
    s32 shapesOffset = field<s32>(resModel, 0xC8);
    s32 shapeEntry = (s32)(shapesOffset != 0 ? (u8*)resModel + shapesOffset + 0xC8 : NULL) + (mesh->mShapeIndex << 2);
    s32 shapeOffset = field<s32>(shapeEntry, 0x0);
    if (shapeOffset != 0) shape = shapeOffset + shapeEntry;
    if (shapeOffset == 0) shape = 0;
    s32 primitiveIndex = mesh->mPrimitiveIndex;
    if (shape != 0) {
        s32 commandSize = mesh->mActivateCommandSize;
        memcpy(sCommandPointer, mesh->mActivateCommand, commandSize);
        void* p = (u8*)sCommandPointer + (commandSize & ~3);
        sCommandPointer = (u32*)p;
        memcpy(p, (void*)mesh->mVertexScaleCommand, 0x30);
        u32* p2 = &sCommandPointer[12];
        sCommandPointer = p2;
        *p2 = (s32)(s32)0x80000006;
        p2[1] = (s32)(s32)0x804F02C0;
        nw::gfx::writeUniform1x3((f32*)&p2[2], (f32*)(shape + 32));
        sCommandPointer = &sCommandPointer[6];
        nw::gfx::sendModelMatrix(model, lastModel, isUseIdentityMatrix);
        nw::gfx::Model* skeletalModel = model;
        if (skeletalModel) {
            nw::ut::internal::RuntimeTypeInfo* parent = skeletalModel->getRuntimeTypeInfo();
            do {
                if (parent == &sSkeletalModelTypeInfo) goto L44;
                parent = parent->mParent;
            } while (parent);
        }
        skeletalModel = NULL;
    L44:;
        nw::gfx::Model* model3 = skeletalModel;
        s32 primitiveSetsOffset = field<s32>(shape, 0x30);
        s32 primitiveSetIter = shape + 0x30;
        if (primitiveSetsOffset != 0) primitiveSetIter += primitiveSetsOffset;
        s32 primitiveSetNum = field<s32>(shape, 0x2C);
        if (primitiveSetsOffset == 0) primitiveSetIter = 0;
        s32 primitiveSetEntry = primitiveSetIter;
        s32 primitiveSetEnd = primitiveSetIter + (primitiveSetNum << 2);
        while (primitiveSetIter != primitiveSetEnd) {
            s32 primitiveSet = field<s32>(primitiveSetIter, 0x0);
            if (primitiveSet != 0) primitiveSet += primitiveSetIter;
            s32 boneNum = field<s32>(primitiveSet, 0x0);
            if (!model3 || boneNum == 0) {
                shaderContext->mVertexBoolConstants &= ~6;
                u32* sCommandPointer2 = sCommandPointer;
                *sCommandPointer2 = (s32)(s32)0x80000019;
                sCommandPointer2[1] = 0xF02C0;
                nw::gfx::writeUniform3x4WithHeader((f32*)&sCommandPointer2[2], model->mWorldMatrix.m[0], 0xBF02C1);
                p3 = &sCommandPointer[16];
            } else {
                s32 v20 = field<s32>(primitiveSetIter, 0x0);
                s32 skeleton = field<s32>(model3, 0x220);
                s32 v22 = v20 != 0 ? v20 + primitiveSetIter : 0;
                s32 resSkeleton = field<s32>(skeleton, 0x8);
                s32 v24 = field<s32>(v22, 0x8) != 2 ? 1 : 0;
                s32 v26 = vcall<s32>(skeleton, 0x1C);
                s32 v28 = vcall<s32>(skeleton, 0x24);
                s32 i = 0;
                if (boneNum > 0) {
                    s32 commandHeader = i + boneNum * 0xC00000 + (s32)(s32)0xFFF00000 | 0xF02C1;
                    do {
                        s32 v30 = field<s32>(v22, 0x4);
                        s32 v31 = field<s32>(resSkeleton, 0x1C);
                        s32 boneIndex = field<s32>(v30 != 0 ? v22 + v30 + 4 : 0, i * 4);
                        s32 bone = v31 != 0 ? resSkeleton + v31 + 0x1C : 0;
                        s32 v34 = bone;
                        s32 v35 = 0;
                        if (v34 != v35) {
                            s32 boneEntry = bone + (boneIndex << 4);
                            s32 boneOffset = field<s32>(boneEntry, 0x28);
                            v34 = boneOffset;
                            v35 = 0;
                            bone = v34 == v35 ? 0 : boneEntry + boneOffset + 0x28;
                        }
                        s32 v38 = i * 3;
                        f32* boneMtx = (f32*)(field<s32>((s32)((u32)(field<s32>(bone, 0x4) & 0x200) >> 9 & ~v24) != 0 ? v28 : v26, 0x4) + boneIndex * 0x30);
                        if (i == 0) {
                            u32* sCommandPointer3 = sCommandPointer;
                            *sCommandPointer3 = v38 + (s32)(s32)0x80000019;
                            sCommandPointer3[1] = 0xF02C0;
                            nw::gfx::writeUniform3x4WithHeader((f32*)&sCommandPointer3[2], boneMtx, commandHeader);
                            p5 = &sCommandPointer[15];
                        } else {
                            nw::gfx::writeMatrixToCommand((f32*)sCommandPointer, *(sead::Matrix34f*)boneMtx);
                            p5 = &sCommandPointer[12];
                        }
                        i++;
                        sCommandPointer = p5;
                    } while (i < boneNum);
                }
                p3 = &sCommandPointer[1];
            }
            sCommandPointer = p3;
            s32 v41 = field<s32>(primitiveSetEntry, 0x0);
            s32 v42 = v41 != 0 ? primitiveSetEntry + v41 : 0;
            s32 v43 = field<s32>(v42, 0x10);
            s32 primitiveEntry = (v43 != 0 ? v42 + v43 + 16 : 0) + (primitiveIndex << 2);
            s32 primitive = field<s32>(primitiveEntry, 0x0);
            if (primitive != 0) primitive += primitiveEntry;
            s32 v46 = field<s32>(primitive, 0x4);
            s32 streamIter = v46 != 0 ? v46 + primitive + 4 : 0;
            s32 streamEnd = streamIter + (field<s32>(primitive, 0x0) << 2);
            while (streamIter != streamEnd) {
                s32 v49 = field<s32>(streamIter, 0x0);
                s32 stream = v49 != 0 ? v49 + streamIter : 0;
                if (field<u8>(stream, 0x5) != 0) {
                    s32 streamCommandSize = field<s32>(stream, 0x1C);
                    memcpy(sCommandPointer, (void*)field<s32>(stream, 0x18), streamCommandSize);
                    sCommandPointer = (u32*)((u8*)sCommandPointer + (streamCommandSize & ~3));
                }
                streamIter += 4;
            }
            primitiveSetIter = primitiveSetEntry + 4;
            primitiveSetEntry = primitiveSetIter;
        }
        s32 endCommandSize = mesh->mDeactivateCommandSize;
        memcpy(sCommandPointer, mesh->mDeactivateCommand, endCommandSize);
        sCommandPointer = (u32*)((u8*)sCommandPointer + (endCommandSize & ~3));
    }
}

void nw::gfx::sendMaterialWithShader(nw::gfx::Camera* camera, nw::gfx::ShaderContext* shaderContext, nw::gfx::Material* material)
{
    void** p = &material->mShaderProgram->mCommandCache;
    void* p2 = p[1];
    memcpy(sCommandPointer, *p, (s32)p2);
    sCommandPointer = (u32*)((u8*)sCommandPointer + ((s32)p2 & ~3));
    nw::gfx::sendMaterial(camera, shaderContext, material);
}

void al::FogDirector::draw()
{
    nw::gfx::Fog* fog = mFog;
    if (!fog || mIsSuspended || mIsInvalid) return;
    sendColor();
    nw::gfx::ResTransformNode* resource = fog->mResource;
    s32 v3 = field<s32>(resource, 0xC4);
    nw::gfx::writeLookupTable(v3 != 0 ? (nw::gfx::ResImageLookupTable*)((u8*)resource + v3 + 0xC4) : NULL, 0x17);
}

void nw::gfx::sendMaterialTextures(nw::gfx::Material* material)
{
    s32 enableBits = 0;
    s32 textureIndex = enableBits;
    s32 v3 = enableBits;
    nw::gfx::ResMaterialData* textureMapper = material->mTextureMapper;
    do {
        s32* mapperEntry = &textureMapper->mTextureMapperOffsets[textureIndex];
        s32 mapperOffset = *mapperEntry;
        s32 mapper = (s32)(mapperOffset != 0 ? (u8*)mapperEntry + mapperOffset : (u8*)(void*)v3);
        if (mapper != 0) {
            s32 commandSize = field<s32>(mapper, 0x48);
            enableBits |= lsl(1, textureIndex);
            memcpy(sCommandPointer, (void*)(mapper + 16), commandSize);
            sCommandPointer = (u32*)((u8*)sCommandPointer + (commandSize & ~3));
        }
        textureIndex++;
    } while (textureIndex < 3);
    u32* sCommandPointer2 = sCommandPointer;
    *sCommandPointer2 = enableBits | 0x10000;
    sCommandPointer2[1] = 0x50080;
    sCommandPointer = &sCommandPointer2[2];
}

void nw::gfx::sendMaterialFog(nw::gfx::Material* material, bool isForceFog)
{
    s32 fogMode;
    u32 materialFlags = material->mShadingParameter->mFlags;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    nw::gfx::Fog* fog = liveActorKit->mFogDirector->mFog;
    if (fog && (s32)(16 & ~materialFlags) == 0 && !al::isInvalidFog(isForceFog)) {
        fogMode = 5 | (fog->mResource->mFlags & 2) << 0xF;
    } else {
        fogMode = 0;
    }
    u32* sCommandPointer2 = sCommandPointer;
    *sCommandPointer2 = fogMode;
    sCommandPointer2[1] = 0x500E0;
    sCommandPointer = &sCommandPointer2[2];
}

void nw::gfx::sendMaterialColors(nw::gfx::Material* material, s32 updateFlags, bool isUseLightColor)
{
    nw::gfx::ResMaterialColor* resMaterialColor = &material->mMaterialColor->mColor;
    if ((updateFlags & 0x7F0) != 0) {
        nw::gfx::ResMaterialData* textureCombiner = material->mTextureCombiner;
        s32 fragmentShaderOffset = textureCombiner->mFragmentShaderOffset;
        nw::gfx::sendTextureCombiners(fragmentShaderOffset != 0 ? (nw::gfx::ResFragmentShader*)((u8*)textureCombiner + fragmentShaderOffset + 0x288) : NULL, resMaterialColor, isUseLightColor);
    }
    if ((0xF810 & updateFlags) == 0) return;
    nw::gfx::sendMaterialColorsWithLight(material);
}

void nw::gfx::sendMaterialTextureCoordinators(nw::gfx::Camera* camera, nw::gfx::ShaderContext* shaderContext, nw::gfx::Material* material)
{
    sead::Matrix34f texMtx;
    f32 texTranslates[4];
    sead::Matrix44f workMtx;
    sead::Matrix34f projectionMtx;
    f32 mappingValues[6];
    f32 m;
    al::LiveActorKit* liveActorKit;
    al::ProjTex1dMatrix* projTex1dMatrix;
    u32* nextCommand;
    nw::gfx::ResMaterialData* textureCoordinator = material->mTextureCoordinator;
    if (data_003F0345 != 0) {
        f32 x2 = data_003AEB98;
        f32 x = data_003AEB9C;
        f32 x3 = data_003AEBAC;
        f32 x4 = data_003AEBA0;
        f32 x5 = data_003AEBA4;
        texMtx.m[1][0] = data_003AEBA8;
        texMtx.m[1][1] = x3;
        texMtx.m[0][0] = x2;
        texMtx.m[0][1] = x;
        texMtx.m[0][2] = x4;
        texMtx.m[0][3] = x5;
        u32* sCommandPointer2 = sCommandPointer;
        *sCommandPointer2 = bits(texMtx.m[0][(u8)textureCoordinator->mTextureCoordinateConfig]) | 0x1000;
        sCommandPointer2[1] = 0xA0080;
        sCommandPointer = &sCommandPointer2[2];
    }
    mappingValues[0] = 0.0f;
    mappingValues[1] = 0.0f;
    mappingValues[2] = 0.0f;
    s32 coordinatorNum = textureCoordinator->mTextureCoordinatorNum;
    if (data_003F0346 != 0) {
        s32 v = shaderContext->mVertexBoolConstants & ~0x600;
        shaderContext->mVertexBoolConstants = v;
        s32 v2 = (coordinatorNum > 1 ? v | 0x2000 : v & ~0x2000) & ~0x800;
        shaderContext->mVertexBoolConstants = v2;
        shaderContext->mVertexBoolConstants = coordinatorNum > 2 ? v2 | 0x4000 : v2 & ~0x4000;
    }
    s32 isTranslateUsed = 0;
    s32 coordinatorIndex = isTranslateUsed;
    if (coordinatorNum > 0) {
        do {
            nw::gfx::ResTextureCoordinator* coordinator = &textureCoordinator->mTextureCoordinators[coordinatorIndex];
            if (coordinator->mIsEnabled) {
                if (data_003F0347 == 0 || !coordinator->mIsMatrixDirty) {
                    m = coordinator->mMatrix.m[0][1];
                    f32 m2 = coordinator->mMatrix.m[0][2];
                    f32 m3 = coordinator->mMatrix.m[0][3];
                    f32 m4 = coordinator->mMatrix.m[1][0];
                    f32 m5 = coordinator->mMatrix.m[1][1];
                    f32 m6 = coordinator->mMatrix.m[1][2];
                    f32 m7 = coordinator->mMatrix.m[1][3];
                    texMtx.m[0][0] = coordinator->mMatrix.m[0][0];
                    texMtx.m[0][1] = m;
                    texMtx.m[0][2] = m2;
                    texMtx.m[0][3] = m3;
                    texMtx.m[1][0] = m4;
                    texMtx.m[1][1] = m5;
                    texMtx.m[1][2] = m6;
                    texMtx.m[1][3] = m7;
                    copy<4>((void*)texMtx.m[2], (void*)coordinator->mMatrix.m[2]);
                } else {
                    nw::gfx::calcTextureMatrix(&workMtx, (TextureMatrixMode)(u8)coordinator->mMatrixMode, coordinator->mScaleS, coordinator->mScaleT, coordinator->mRotate, coordinator->mTranslateS, coordinator->mTranslateT);
                    f32 m8 = workMtx.m[1];
                    f32 m9 = workMtx.m[2];
                    f32 m10 = workMtx.m[3];
                    texMtx.m[0][0] = workMtx.m[0];
                    texMtx.m[0][1] = m8;
                    texMtx.m[0][2] = m9;
                    texMtx.m[0][3] = m10;
                    copy<4>((void*)texMtx.m[1], &workMtx.m[4]);
                    copy<4>((void*)texMtx.m[2], &workMtx.m[8]);
                    copy<4>(&coordinator->mMatrix, &texMtx);
                    copy<4>((void*)coordinator->mMatrix.m[1], (void*)texMtx.m[1]);
                    copy<4>((void*)coordinator->mMatrix.m[2], (void*)texMtx.m[2]);
                    coordinator->mIsMatrixDirty = false;
                }
                s32 mappingMethod = (u8)coordinator->mMappingMethod;
                switch (mappingMethod) {
                case 0:
                    if (data_003F0348 != 0) mappingValues[coordinatorIndex] = (f32)coordinator->mSourceCoordinate;
                    if (data_003F0349 != 0) shaderContext->mVertexBoolConstants = shaderContext->mVertexBoolConstants | lsl(1, coordinatorIndex + 9);
                    break;
                case 1:
                    if (camera) {
                        mappingValues[coordinatorIndex] = (f32)(u32)mappingMethod + 2.0f;
                        f32 m11 = camera->mInverseViewMatrix.m[0][1];
                        f32 m12 = camera->mInverseViewMatrix.m[0][2];
                        f32 m13 = camera->mInverseViewMatrix.m[0][3];
                        f32 m14 = camera->mInverseViewMatrix.m[1][0];
                        f32 m15 = camera->mInverseViewMatrix.m[1][1];
                        f32 m16 = camera->mInverseViewMatrix.m[1][2];
                        f32 m17 = camera->mInverseViewMatrix.m[1][3];
                        texMtx.m[0][0] = camera->mInverseViewMatrix.m[0][0];
                        texMtx.m[0][1] = m11;
                        texMtx.m[0][2] = m12;
                        texMtx.m[0][3] = m13;
                        texMtx.m[1][0] = m14;
                        texMtx.m[1][1] = m15;
                        texMtx.m[1][2] = m16;
                        texMtx.m[1][3] = m17;
                        f32 m18 = camera->mInverseViewMatrix.m[2][0];
                        f32 m19 = camera->mInverseViewMatrix.m[2][1];
                        f32 m20 = camera->mInverseViewMatrix.m[2][2];
                        texMtx.m[2][3] = camera->mInverseViewMatrix.m[2][3];
                        texMtx.m[2][0] = m18;
                        texMtx.m[2][1] = m19;
                        texMtx.m[2][2] = m20;
                    }
                    break;
                case 2:
                    mappingValues[coordinatorIndex] = (f32)(u32)mappingMethod + 2.0f;
                    break;
                case 3:
                    liveActorKit = al::getLiveActorKit();
                    projTex1dMatrix = liveActorKit->unk1C;
                    if (projTex1dMatrix->unkC == 0) {
                        sead::Matrix34f* matrix = projTex1dMatrix->mMatrix;
                        f32 m21 = matrix->m[0][1];
                        f32 m22 = matrix->m[0][2];
                        f32 m23 = matrix->m[0][3];
                        f32 m24 = matrix->m[1][0];
                        f32 m25 = matrix->m[1][1];
                        f32 m26 = matrix->m[1][2];
                        f32 m27 = matrix->m[1][3];
                        s32 v8 = coordinatorIndex;
                        texMtx.m[0][0] = matrix->m[0][0];
                        texMtx.m[0][1] = m21;
                        texMtx.m[0][2] = m22;
                        texMtx.m[0][3] = m23;
                        texMtx.m[1][0] = m24;
                        texMtx.m[1][1] = m25;
                        texMtx.m[1][2] = m26;
                        texMtx.m[1][3] = m27;
                        f32 m28 = matrix->m[2][0];
                        f32 m29 = matrix->m[2][1];
                        f32 m30 = matrix->m[2][2];
                        texMtx.m[2][3] = matrix->m[2][3];
                        texMtx.m[2][0] = m28;
                        texMtx.m[2][1] = m29;
                        texMtx.m[2][2] = m30;
                        s32 v9 = bits(projTex1dMatrix->unk4);
                        if (v8 != 0) {
                            texTranslates[2] = flt(v9);
                        } else {
                            texTranslates[0] = flt(v9);
                        }
                        s32 v10 = bits(projTex1dMatrix->unk8);
                        if (v8 != 0) {
                            texTranslates[3] = flt(v10);
                        } else {
                            texTranslates[1] = flt(v10);
                        }
                        projTex1dMatrix->unkC = 1;
                    } else if (camera) {
                        sead::Matrix34f* matrix34f = nn::math::MTX34Identity();
                        f32 m31 = matrix34f->m[0][1];
                        f32 m32 = matrix34f->m[0][2];
                        f32 m33 = matrix34f->m[0][3];
                        f32 m34 = matrix34f->m[1][0];
                        f32 m35 = matrix34f->m[1][1];
                        f32 m36 = matrix34f->m[1][2];
                        f32 m37 = matrix34f->m[1][3];
                        texMtx.m[0][0] = matrix34f->m[0][0];
                        texMtx.m[0][1] = m31;
                        texMtx.m[0][2] = m32;
                        texMtx.m[0][3] = m33;
                        texMtx.m[1][0] = m34;
                        texMtx.m[1][1] = m35;
                        texMtx.m[1][2] = m36;
                        texMtx.m[1][3] = m37;
                        f32 m38 = matrix34f->m[2][0];
                        f32 m39 = matrix34f->m[2][1];
                        f32 m40 = matrix34f->m[2][2];
                        texMtx.m[2][3] = matrix34f->m[2][3];
                        texMtx.m[2][0] = m38;
                        texMtx.m[2][1] = m39;
                        texMtx.m[2][2] = m40;
                        if (coordinatorIndex == 0) {
                            texTranslates[0] = m33;
                            texTranslates[1] = m37;
                        } else {
                            texTranslates[2] = m33;
                            texTranslates[3] = m37;
                        }
                        texMtx.m[0][3] = 0.0f;
                        texMtx.m[1][3] = 0.0f;
                        nn::math::MTX34Mult(&texMtx, &texMtx, &camera->mTextureProjectionMatrix);
                        nn::math::MTX34Mult(&texMtx, &texMtx, &camera->mViewMatrix);
                    }
                    isTranslateUsed = 1;
                    break;
                case 4:
                    if (camera) {
                        texTranslates[0] = texMtx.m[0][3];
                        texTranslates[1] = texMtx.m[1][3];
                        texMtx.m[0][3] = 0.0f;
                        texMtx.m[1][3] = 0.0f;
                        f32 nearClip = camera->getNear();
                        f32 far3 = camera->getFar();
                        nw::gfx::ProjectionUpdater* projectionUpdater = camera->mProjectionUpdater;
                        f32 farClip = far3;
                        s32 projection = vcall<s32>(projectionUpdater, 0x14);
                        nn::math::MTX34Copy(&projectionMtx, &camera->mTextureProjectionMatrix);
                        s32 projectionType = field<s32>(projection, 0x0);
                        if (projectionType == (s32)(s32)0x80000000 || projectionType == 0x20000000) {
                            f32 x30 = 1.0f / (farClip - nearClip);
                            nn::math::MTX34Copy((sead::Matrix34f*)&workMtx.m[2], nn::math::MTX34Identity());
                            workMtx.m[2] = x30;
                            workMtx.m[3] = 0.0f;
                            workMtx.m[4] = 0.0f;
                            workMtx.m[5] = 0.0f;
                            workMtx.m[6] = 0.0f;
                            workMtx.m[7] = x30;
                            workMtx.m[8] = 0.0f;
                            workMtx.m[9] = 0.0f;
                            workMtx.m[10] = 0.0f;
                            workMtx.m[11] = 0.0f;
                            workMtx.m[12] = x30;
                            workMtx.m[13] = 0.0f;
                            nn::math::MTX34Mult(&texMtx, &texMtx, (sead::Matrix34f*)&workMtx.m[2]);
                        } else if (projectionType == 0x40000000) {
                            f32 x41 = -1.0f / (farClip - nearClip);
                            projectionMtx.m[2][2] = x41;
                            projectionMtx.m[2][3] = nearClip * x41;
                        }
                        nn::math::MTX34Mult(&texMtx, &texMtx, &projectionMtx);
                        nn::math::MTX34Mult(&texMtx, &texMtx, &camera->mViewMatrix);
                        isTranslateUsed = 1;
                    }
                    break;
                default:
                    break;
                }
                u8 v23 = data_003F034A;
                s32 rowNum = coordinatorIndex == 2 ? 2 : 3;
                if (v23 != 0) {
                    s32 commandHeader = coordinatorIndex * 3 + (s32)(s32)0x8000000B;
                    workMtx.m[0] = flt((s32)&texMtx);
                    u32* sCommandPointer3 = sCommandPointer;
                    if (rowNum == 1) {
                        sCommandPointer3[1] = (s32)(s32)0x804F02C0;
                        *sCommandPointer3 = commandHeader;
                        nw::gfx::writeUniform1x4((f32*)&sCommandPointer3[2], (f32*)bits(workMtx.m[0]));
                        nextCommand = &sCommandPointer[6];
                    } else if (rowNum == 2) {
                        sCommandPointer3[1] = (s32)(s32)0x808F02C0;
                        *sCommandPointer3 = commandHeader;
                        nw::gfx::writeUniform2x4((f32*)&sCommandPointer3[2], (f32*)bits(workMtx.m[0]));
                        nextCommand = &sCommandPointer[10];
                    } else if (rowNum == 3) {
                        *sCommandPointer3 = commandHeader;
                        sCommandPointer3[1] = (s32)0x808F02C0 & 0x3F4FFFFF;
                        nw::gfx::writeUniform3x4WithHeader((f32*)&sCommandPointer3[2], (f32*)bits(workMtx.m[0]), 0xBF02C1);
                        nextCommand = &sCommandPointer[16];
                    } else {
                        if (rowNum != 4) goto L159;
                        *sCommandPointer3 = commandHeader;
                        sCommandPointer3[1] = (s32)0x808F02C0 & 0x3F4FFFFF;
                        nw::gfx::writeUniform4x4WithHeader((f32*)&sCommandPointer3[2], (f32*)bits(workMtx.m[0]), 0xFF02C1);
                        nextCommand = &sCommandPointer[20];
                    }
                    sCommandPointer = nextCommand;
                }
            }
        L159:;
            coordinatorIndex++;
        } while (coordinatorIndex < coordinatorNum);
    }
    if ((data_003F034B & isTranslateUsed) != 0) {
        u32* sCommandPointer4 = sCommandPointer;
        *sCommandPointer4 = (s32)(s32)0x80000013;
        sCommandPointer4[1] = (s32)(s32)0x804F02C0;
        nw::gfx::writeUniform1x4((f32*)&sCommandPointer4[2], (f32*)texTranslates);
        sCommandPointer = &sCommandPointer[6];
    }
    if (data_003F034C != 0) {
        u32* sCommandPointer5 = sCommandPointer;
        *sCommandPointer5 = (s32)(s32)0x8000000A;
        sCommandPointer5[1] = (s32)(s32)0x804F02C0;
        nw::gfx::writeUniform1x3((f32*)&sCommandPointer5[2], (f32*)mappingValues);
        sCommandPointer = &sCommandPointer[6];
    }
}

bool nw::gfx::isMeshDrawnAfter(nw::gfx::ResMesh* meshA, nw::gfx::ResMesh* meshB, nw::gfx::ResModel* resModel, nw::gfx::Model* model)
{
    s32 materialIndexA = meshA->mMaterialIndex;
    nw::gfx::Material** materials = model->mMaterialsBegin;
    s32 materialIndexB = meshB->mMaterialIndex;
    s32 layerA = (u8)field<s32>(materials[materialIndexA]->mShadingParameter, 0x20);
    s32 layerB = (u8)field<s32>(materials[materialIndexB]->mShadingParameter, 0x20);
    if (layerA == layerB) {
        u8 priorityA = meshA->mPriority;
        u8 priorityB = meshB->mPriority;
        if (priorityA == priorityB) {
            s32 materialsOffset = resModel->mMaterialsOffset;
            const char* nameB = NULL;
            const char* materialA = materialsOffset != 0 ? (const char*)((u8*)resModel + materialsOffset + 0xC0) : nameB;
            if (materialA) {
                const char* p3 = &materialA[materialIndexA * 16];
                s32 v5 = field<s32>(p3, 0x28);
                materialA = v5 == 0 ? nameB : &p3[v5 + 40];
            }
            s32 v6 = field<s32>(materialA, 0xC);
            const char* nameA = v6 != 0 ? &materialA[v6 + 12] : nameB;
            const char* materialB = materialsOffset != 0 ? (const char*)((u8*)resModel + materialsOffset + 0xC0) : nameB;
            if (materialB) {
                const char* p6 = &materialB[materialIndexB * 16];
                s32 v7 = field<s32>(p6, 0x28);
                materialB = v7 == 0 ? nameB : &p6[v7 + 40];
            }
            s32 v8 = field<s32>(materialB, 0xC);
            const char* p7 = &materialB[12];
            if (v8 != 0) nameB = &p7[v8];
            s32 compareResult = strcasecmp(nameA, nameB);
            if (compareResult <= 0) return false;
        } else if (priorityA <= priorityB) {
            return false;
        }
    } else if (layerA <= layerB) {
        return false;
    }
    return true;
}

bool nw::gfx::isExistTextureProjection(nw::gfx::Material* material)
{
    nw::gfx::ResMaterialData* textureCoordinator = material->mTextureCoordinator;
    s32 i = 0;
    s32 textureCoordinatorNum = textureCoordinator->mTextureCoordinatorNum;
    if (textureCoordinatorNum > 0) {
        while ((u8)textureCoordinator->mTextureCoordinators[i].mMappingMethod == 0) {
            i++;
            if (i >= textureCoordinatorNum) return false;
        }
        return true;
    }
    return false;
}

void nw::gfx::sendMeshShaderMode(nw::gfx::ShaderContext* shaderContext, nw::gfx::ResMesh* mesh, nw::gfx::ResShape* shape)
{
    if (data_003F0344 != 0) nw::gfx::resetVertexUniforms();
    u32 meshFlags = mesh->mFlags;
    u32 vertexBoolConstants = shaderContext->mVertexBoolConstants;
    s32 isSmoothSkinned = 0;
    s32 v4 = (s32)(meshFlags & 1) != 0 ? (s32)(vertexBoolConstants | 128) : (s32)(vertexBoolConstants & ~128);
    shaderContext->mVertexBoolConstants = v4;
    shaderContext->mVertexBoolConstants = (s32)((meshFlags & 2) >> 1) != 0 ? v4 | 0x100 : v4 & ~0x100;
    s32 primitiveSetsOffset = shape->mPrimitiveSetsOffset;
    s32* primitiveSetIter = &shape->mPrimitiveSetsOffset;
    if (primitiveSetsOffset != 0) primitiveSetIter = (s32*)((u8*)primitiveSetIter + primitiveSetsOffset);
    s32 primitiveSetNum = shape->mPrimitiveSetNum;
    if (primitiveSetsOffset == 0) primitiveSetIter = (s32*)isSmoothSkinned;
    s32* primitiveSetEnd = &primitiveSetIter[primitiveSetNum];
    if (primitiveSetIter != primitiveSetEnd) {
        for (;;) {
            s32 p3 = *primitiveSetIter;
            s32 primitiveSet = (s32)(p3 != 0 ? (u8*)primitiveSetIter + p3 : (u8*)(void*)isSmoothSkinned);
            if (field<s32>(primitiveSet, 0x8) == 2) break;
            primitiveSetIter = &primitiveSetIter[1];
            if (primitiveSetIter == primitiveSetEnd) goto L29;
        }
        isSmoothSkinned = 1;
    }
L29:;
    u32 vertexBoolConstants2 = shaderContext->mVertexBoolConstants;
    shaderContext->mVertexBoolConstants = isSmoothSkinned != 0 ? (s32)(vertexBoolConstants2 | 2) : (s32)(vertexBoolConstants2 & ~2);
    u32 vertexBoolConstants3 = shaderContext->mVertexBoolConstants;
    shaderContext->mVertexBoolConstants = (isSmoothSkinned ^ 1) != 0 ? (s32)(vertexBoolConstants3 | 4) : (s32)(vertexBoolConstants3 & ~4);
    u32* command = nw::gfx::copyCommands6(sCommandPointer, &shaderContext->mVertexBoolConstants);
    sCommandPointer = command;
    if (shaderContext->mShaderProgram->mGeometryExeIndex < 0) return;
    sCommandPointer = nw::gfx::copyCommands6(command, &shaderContext->mGeometryBoolConstants);
}

// Writes the light that is set, turned into the camera's space, into the command list.
void al::LightDirector::sendLight()
{
    s32 lightDir[32];
    s32 m;
    s32 v44;
    s32 v31;
    s32 v36;
    s32 v41;
    field<s32>(lightDir, 0x70) = (s32)al::getSceneCameraViewMtxPtr();
    field<s32>(lightDir, 0x74) = 0;
    field<s32>(lightDir, 0x78) = (s32)&mResFragmentLight;
    data_003F14D4 = 0;
    data_003F14D8 = 0xFF;
    data_003F14DC = 0xFF;
    data_003F14E0 = 0xFF;
    nw::gfx::ResFragmentLight* light = mResFragmentLight;
    s32 lightType = light->mLightKind;
    if (lightType == 0) {
        field<s32>(lightDir, 0x0) = bits(light->mDirection.x);
        field<s32>(lightDir, 0x4) = bits(light->mDirection.y);
        field<s32>(lightDir, 0x8) = bits(light->mDirection.z);
        field<f32>(lightDir, 0xC) = 0.0f;
        al::rotateVector4((sead::Vector4f*)lightDir, *(sead::Matrix34f*)field<s32>(lightDir, 0x70), *(sead::Vector4f*)lightDir);
        f32 x5 = -field<f32>(lightDir, 0x4);
        f32 x6 = -field<f32>(lightDir, 0x8);
        f32 x7 = -field<f32>(lightDir, 0xC);
        field<f32>(lightDir, 0x10) = -field<f32>(lightDir, 0x0);
        field<f32>(lightDir, 0x14) = x5;
        field<f32>(lightDir, 0x18) = x6;
        field<f32>(lightDir, 0x1C) = x7;
        nw::gfx::sendLightPosition(0, (sead::Vector4f*)((s32)lightDir + 16));
        s32 v3 = data_003F14D4;
        data_003F14D4 = field<f32>(lightDir, 0xC) == 0.0f ? v3 | lsl(1, 0) : v3 & ~lsl(1, 0);
        data_003F14DC |= lsl(1, 0);
        data_003F14E0 |= lsl(1, 0);
    } else {
        s32 v4 = 0xFF & ~lsl(1, 0);
        if (lightType == 1) {
            s32 v5 = lsl(1, 0) | 0xFF;
            data_003F14DC = v5;
            nw::gfx::ResFragmentLight* resFragmentLight2 = mResFragmentLight;
            if ((s32)(4 & ~resFragmentLight2->mFlags) == 0) {
                s32 distanceSamplerOffset = resFragmentLight2->mDistanceSamplerOffset;
                s32 v6 = (s32)(distanceSamplerOffset != 0 ? (u8*)resFragmentLight2 + distanceSamplerOffset + 0x118 : NULL);
                if (v6 != 0) {
                    data_003F14E0 = v4;
                    nw::gfx::ResFragmentLight* resFragmentLight3 = mResFragmentLight;
                    s32 distanceSamplerOffset2 = resFragmentLight3->mDistanceSamplerOffset;
                    nw::gfx::ResImageLookupTable* distanceTable = distanceSamplerOffset2 != 0 ? (nw::gfx::ResImageLookupTable*)((u8*)resFragmentLight3 + distanceSamplerOffset2 + 0x118) : NULL;
                    s32 v7 = distanceTable->unk0;
                    if (v7 != (s32)(s32)0x80000000) {
                        if (v7 != 0x40000000) {
                            distanceTable = NULL;
                        } else {
                            s32 commandsSize = distanceTable->mCommandsSize;
                            distanceTable = commandsSize != 0 ? (nw::gfx::ResImageLookupTable*)((u8*)distanceTable + commandsSize + 0xC) : NULL;
                        }
                    }
                    nw::gfx::sendLookupTable(distanceTable, (u8)0xF);
                    u32* p = &mResFragmentLight->mDistanceAttenuationScale;
                    u32 p2 = p[1];
                    u32* sCommandPointer2 = sCommandPointer;
                    sCommandPointer2[2] = *p;
                    sCommandPointer2[3] = 0;
                    *sCommandPointer2 = p2;
                    sCommandPointer2[1] = (s32)(s32)0x8017014A;
                    sCommandPointer = &sCommandPointer2[4];
                    goto L7F;
                }
            }
            data_003F14E0 = v5;
        L7F:;
            nw::gfx::ResFragmentLight* resFragmentLight4 = mResFragmentLight;
            m = bits(resFragmentLight4->mWorldMtx.m[1][3]);
            s32 m2 = bits(resFragmentLight4->mWorldMtx.m[2][3]);
            field<s32>(lightDir, 0x0) = bits(resFragmentLight4->mWorldMtx.m[0][3]);
            field<s32>(lightDir, 0x4) = m;
            field<s32>(lightDir, 0x8) = m2;
            field<f32>(lightDir, 0xC) = 1.0f;
            al::rotateVector4((sead::Vector4f*)lightDir, *(sead::Matrix34f*)field<s32>(lightDir, 0x70), *(sead::Vector4f*)lightDir);
            nw::gfx::sendLightPosition(0, (sead::Vector4f*)lightDir);
            if (field<f32>(lightDir, 0xC) == 0.0f) goto L90;
        } else {
            if (lightType != 2) goto L96;
            data_003F14DC = v4;
            nw::gfx::ResFragmentLight* resFragmentLight5 = mResFragmentLight;
            s32 angleSamplerOffset = resFragmentLight5->mAngleSamplerOffset;
            s32 v12 = (s32)(angleSamplerOffset != 0 ? (u8*)resFragmentLight5 + angleSamplerOffset + 0x11C : NULL);
            s32 v13 = field<s32>(v12, 0x8);
            nw::gfx::ResImageLookupTable* spotTable = v13 != 0 ? (nw::gfx::ResImageLookupTable*)(v12 + v13 + 8) : NULL;
            s32 v14 = spotTable->unk0;
            if (v14 != (s32)(s32)0x80000000) {
                if (v14 != 0x40000000) {
                    spotTable = NULL;
                } else {
                    s32 commandsSize2 = spotTable->mCommandsSize;
                    spotTable = commandsSize2 != 0 ? (nw::gfx::ResImageLookupTable*)((u8*)spotTable + commandsSize2 + 0xC) : NULL;
                }
            }
            nw::gfx::sendLookupTable(spotTable, (u8)7);
            nw::gfx::ResFragmentLight* resFragmentLight6 = mResFragmentLight;
            s32 angleSamplerOffset2 = resFragmentLight6->mAngleSamplerOffset;
            s32 v17 = (s32)(angleSamplerOffset2 != 0 ? (u8*)resFragmentLight6 + angleSamplerOffset2 + 0x11C : NULL);
            s32 v18 = field<s32>(v17, 0x8);
            s32 v19 = v18 != 0 ? v17 + v18 + 8 : 0;
            s32 v20 = field<s32>(v19, 0x0);
            if (v20 != (s32)(s32)0x80000000) {
                if (v20 != 0x40000000) {
                    v19 = 0;
                } else {
                    s32 v21 = field<s32>(v19, 0xC);
                    v19 = v21 != 0 ? v19 + v21 + 0xC : 0;
                }
            }
            u32 sLookupTableAbsRegister2 = sLookupTableAbsRegister;
            sLookupTableAbsRegister = field<u8>(v19, 0x8) != 0 ? (s32)(sLookupTableAbsRegister2 & ~0x200) : (s32)(sLookupTableAbsRegister2 | 0x200);
            nw::gfx::ResFragmentLight* resFragmentLight7 = mResFragmentLight;
            s32 angleSamplerOffset3 = resFragmentLight7->mAngleSamplerOffset;
            sLookupTableInputRegister = sLookupTableInputRegister & ~0x700 | (u32)(field<s32>(angleSamplerOffset3 != 0 ? (u8*)resFragmentLight7 + angleSamplerOffset3 + 0x11C : NULL, 0x0) << 0x18) >> 16;
            nw::gfx::ResFragmentLight* resFragmentLight8 = mResFragmentLight;
            s32 angleSamplerOffset4 = resFragmentLight8->mAngleSamplerOffset;
            sLookupTableScaleRegister = sLookupTableScaleRegister & ~0x700 | (u32)(field<s32>(angleSamplerOffset4 != 0 ? (u8*)resFragmentLight8 + angleSamplerOffset4 + 0x11C : NULL, 0x4) << 0x18) >> 16;
            nw::gfx::ResFragmentLight* resFragmentLight9 = mResFragmentLight;
            if ((s32)(4 & ~resFragmentLight9->mFlags) == 0) {
                s32 distanceSamplerOffset3 = resFragmentLight9->mDistanceSamplerOffset;
                s32 v22 = (s32)(distanceSamplerOffset3 != 0 ? (u8*)resFragmentLight9 + distanceSamplerOffset3 + 0x118 : NULL);
                if (v22 != 0) {
                    data_003F14E0 &= ~lsl(1, 0);
                    nw::gfx::ResFragmentLight* resFragmentLight10 = mResFragmentLight;
                    s32 distanceSamplerOffset4 = resFragmentLight10->mDistanceSamplerOffset;
                    nw::gfx::ResImageLookupTable* spotDistanceTable = distanceSamplerOffset4 != 0 ? (nw::gfx::ResImageLookupTable*)((u8*)resFragmentLight10 + distanceSamplerOffset4 + 0x118) : NULL;
                    s32 v23 = spotDistanceTable->unk0;
                    if (v23 != (s32)(s32)0x80000000) {
                        if (v23 != 0x40000000) {
                            spotDistanceTable = NULL;
                        } else {
                            s32 commandsSize3 = spotDistanceTable->mCommandsSize;
                            spotDistanceTable = commandsSize3 != 0 ? (nw::gfx::ResImageLookupTable*)((u8*)spotDistanceTable + commandsSize3 + 0xC) : NULL;
                        }
                    }
                    nw::gfx::sendLookupTable(spotDistanceTable, (u8)0xF);
                    u32* p3 = &mResFragmentLight->mDistanceAttenuationScale;
                    u32 p33 = *p3;
                    u32 p32 = p3[1];
                    u32* sCommandPointer3 = sCommandPointer;
                    sCommandPointer3[1] = (s32)(s32)0x8017014A;
                    *sCommandPointer3 = p32;
                    sCommandPointer3[2] = p33;
                    sCommandPointer3[3] = 0;
                    sCommandPointer = &sCommandPointer3[4];
                    goto L132;
                }
            }
            data_003F14E0 |= lsl(1, 0);
        L132:;
            nw::gfx::ResFragmentLight* resFragmentLight11 = mResFragmentLight;
            field<s32>(lightDir, 0x38) = bits(resFragmentLight11->mDirection.x);
            field<s32>(lightDir, 0x3C) = bits(resFragmentLight11->mDirection.y);
            field<s32>(lightDir, 0x40) = bits(resFragmentLight11->mDirection.z);
            field<f32>(lightDir, 0x44) = 0.0f;
            al::rotateVector4((sead::Vector4f*)((s32)lightDir + 0x38), *(sead::Matrix34f*)field<s32>(lightDir, 0x70), *(sead::Vector4f*)((s32)lightDir + 0x38));
            nw::gfx::ResFragmentLight* resFragmentLight12 = mResFragmentLight;
            s32 m3 = bits(resFragmentLight12->mWorldMtx.m[1][3]);
            s32 m4 = bits(resFragmentLight12->mWorldMtx.m[2][3]);
            field<s32>(lightDir, 0x28) = bits(resFragmentLight12->mWorldMtx.m[0][3]);
            field<s32>(lightDir, 0x2C) = m3;
            field<s32>(lightDir, 0x30) = m4;
            field<f32>(lightDir, 0x34) = 1.0f;
            al::rotateVector4((sead::Vector4f*)((s32)lightDir + 0x28), *(sead::Matrix34f*)field<s32>(lightDir, 0x70), *(sead::Vector4f*)((s32)lightDir + 0x28));
            f32 x20 = field<f32>(lightDir, 0x40);
            f32 spotDirX = field<f32>(lightDir, 0x38);
            f32 x22 = field<f32>(lightDir, 0x3C);
            field<s32>(lightDir, 0x14) = 0;
            s32 v26 = field<s32>(lightDir, 0x28);
            field<s32>(lightDir, 0x18) = 0;
            s32 v27 = field<s32>(lightDir, 0x2C);
            s32 v28 = v26 & (s32)0x80000000;
            if (v28 != 0) v28 = 0x8000;
            s32 v29 = v26 & 0x7FFFFFFF;
            s32 v30 = (u32)(v26 << 1) >> 0x18;
            field<s32>(lightDir, 0x8) = 0;
            field<s32>(lightDir, 0xC) = 0;
            field<s32>(lightDir, 0x10) = 0;
            field<s32>(lightDir, 0x1C) = 0;
            if (v29 == 0) {
                v31 = (u32)(v26 & 0x7FFFFF) >> 0xD;
            } else {
                v29 = v30 - 0x70;
                v31 = (u32)(v26 & 0x7FFFFF) >> 0xD;
                if (v30 - 0x70 < 0) goto L167;
                if (v29 > 0x1F) {
                    v28 = 0x7C00;
                    goto L167;
                }
            }
            v28 = v31 | v28 | (v29 & 0x1F) << 0xA;
        L167:;
            s32 v32 = (u16)v28;
            s32 v33 = v27 & (s32)0x80000000;
            if (v33 != 0) v33 = 0x8000;
            s32 v34 = v27 & 0x7FFFFFFF;
            s32 v35 = (u32)(v27 << 1) >> 0x18;
            if (v34 == 0) {
                v36 = (u32)(v27 & 0x7FFFFF) >> 0xD;
            } else {
                v34 = v35 - 0x70;
                v36 = (u32)(v27 & 0x7FFFFF) >> 0xD;
                if (v35 - 0x70 < 0) goto L17A;
                if (v34 > 0x1F) {
                    v33 = 0x7C00;
                    goto L17A;
                }
            }
            v33 = v36 | v33 | (v34 & 0x1F) << 0xA;
        L17A:;
            field<s32>(lightDir, 0x8) = v32 | v33 << 16;
            s32 v37 = field<s32>(lightDir, 0x30);
            field<s32>(lightDir, 0xC) = (s32)(s32)0x803F0144;
            s32 v38 = v37 & (s32)0x80000000;
            if (v38 != 0) v38 = 0x8000;
            s32 v39 = (u32)(v37 << 1) >> 0x18;
            s32 v40 = v37 & 0x7FFFFFFF;
            if (v40 == 0) {
                v41 = (u32)(v37 & 0x7FFFFF) >> 0xD;
            } else {
                v40 = v39 - 0x70;
                v41 = (u32)(v37 & 0x7FFFFF) >> 0xD;
                if (v39 - 0x70 < 0) goto L191;
                if (v40 > 0x1F) {
                    v38 = 0x7C00;
                    goto L191;
                }
            }
            v38 = v38 | v41 | (v40 & 0x1F) << 0xA;
        L191:;
            field<s32>(lightDir, 0x10) = (u16)v38;
            f32 x23 = (-spotDirX + 2.0f) * 2048.0f;
            if (x23 < 0.0f) {
                x23 = 0.0f;
            } else if (x23 >= 8192.0f) {
                x23 = 8191.0f;
            }
            f32 x24 = (-x22 + 2.0f) * 2048.0f;
            s32 v42 = toInt(x23 - 4096.0f) & 0x1FFF;
            if (x24 < 0.0f) {
                x24 = 0.0f;
            } else if (x24 >= 8192.0f) {
                x24 = 8191.0f;
            }
            field<s32>(lightDir, 0x14) = v42 | (toInt(x24 - 4096.0f) & 0x1FFF) << 16;
            f32 x25 = (-x20 + 2.0f) * 2048.0f;
            if (x25 < 0.0f) {
                x25 = 0.0f;
            } else if (x25 >= 8192.0f) {
                x25 = 8191.0f;
            }
            field<s32>(lightDir, 0x18) = toInt(x25 - 4096.0f) & 0x1FFF;
            sCommandPointer = nw::gfx::copyCommands6(sCommandPointer, (u32*)((s32)lightDir + 8));
            if (field<f32>(lightDir, 0x34) == 0.0f) goto L90;
        }
        v44 = data_003F14D4 & ~lsl(1, 0);
        goto L95;
    L90:;
        v44 = data_003F14D4 | lsl(1, 0);
    L95:;
        data_003F14D4 = v44;
    }
L96:;
    s32 lightConfig = data_003F14D8 | data_003F14DC << 8 | data_003F14E0 << 0x18;
    u32* sCommandPointer4 = sCommandPointer;
    sCommandPointer4[1] = 0xB01C4;
    *sCommandPointer4 = lightConfig;
    sCommandPointer = &sCommandPointer4[2];
}

s32 al::calcMaterialGroupIndices(nw::gfx::ResModel* resModel, s32* outMeshNum, s32** outGroupIndices)
{
    s32 material;
    s32 meshNum = resModel->mMeshNum;
    void* groupIndices = operator new[](meshNum << 2);
    *outMeshNum = meshNum;
    *outGroupIndices = (s32*)groupIndices;
    if (meshNum > 0) {
        s32 fillPtr = (s32)((u8*)groupIndices + -0x4);
        if ((meshNum & 1) != 0) {
            field<s32>(fillPtr, 0x4) = -1;
            fillPtr += 4;
        }
        s32 fillCount = meshNum >> 1;
        if (fillCount != 0) {
            do {
                field<s32>(fillPtr, 0x4) = -1;
                fillCount--;
                field<s32>(fillPtr, 0x8) = -1;
                fillPtr += 8;
            } while (fillCount != 0);
        }
    }
    s32 groupNum = 0;
    s32 meshIndex = groupNum;
    if (meshNum > 0) {
        do {
            if (field<s32>(groupIndices, meshIndex * 4) < 0) {
                field<s32>(groupIndices, meshIndex * 4) = groupNum;
                s32 meshesOffset = resModel->mMeshesOffset;
                s32 v5 = (s32)(meshesOffset != 0 ? (u8*)resModel + meshesOffset + 0xB8 : NULL);
                s32 v6 = field<s32>(v5, meshIndex * 4);
                s32 mesh = v5 + (meshIndex << 2);
                if (v6 != 0) mesh += v6;
                s32 materialsOffset = resModel->mMaterialsOffset;
                if (v6 == 0) mesh = 0;
                s32 materialIndex = field<s32>(mesh, 0x1C);
                s32 v9 = (s32)(materialsOffset != 0 ? (u8*)resModel + materialsOffset + 0xC0 : NULL);
                if (v9 == 0) {
                    material = 0;
                } else {
                    s32 v11 = v9 + (materialIndex << 4);
                    s32 v12 = field<s32>(v11, 0x28);
                    material = v12 != 0 ? v12 + v11 + 0x28 : 0;
                }
                s32 otherMeshIndex = meshIndex + 1;
                while (otherMeshIndex < meshNum) {
                    s32 meshesOffset2 = resModel->mMeshesOffset;
                    s32 materialsOffset2 = resModel->mMaterialsOffset;
                    s32 v14 = (s32)(meshesOffset2 != 0 ? (u8*)resModel + meshesOffset2 + 0xB8 : NULL);
                    s32 v15 = field<s32>(v14, otherMeshIndex * 4);
                    s32 otherMaterialIndex = field<s32>(v15 != 0 ? v14 + (otherMeshIndex << 2) + v15 : 0, 0x1C);
                    s32 otherMaterial = (s32)(materialsOffset2 != 0 ? (u8*)resModel + materialsOffset2 + 0xC0 : NULL);
                    if (otherMaterial != 0) {
                        s32 v18 = otherMaterial + (otherMaterialIndex << 4);
                        s32 v19 = field<s32>(v18, 0x28);
                        otherMaterial = v19 == 0 ? 0 : v18 + v19 + 0x28;
                    }
                    const char* materialName = (const char*)field<s32>(material, 0xC);
                    s32 v20 = material + 0xC;
                    if (materialName) materialName = &materialName[v20];
                    const char* otherMaterialName = (const char*)field<s32>(otherMaterial, 0xC);
                    s32 v21 = otherMaterial + 0xC;
                    if (otherMaterialName) otherMaterialName = &otherMaterialName[v21];
                    bool isSameMaterial = al::isEqualString(materialName, otherMaterialName);
                    if (isSameMaterial) field<s32>(groupIndices, otherMeshIndex * 4) = groupNum;
                    otherMeshIndex++;
                }
                groupNum++;
            }
            meshIndex++;
        } while (meshIndex < meshNum);
    }
    return groupNum;
}

void nw::gfx::sendLightConstantColor(nw::gfx::Material* material)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    nw::gfx::ResMaterialData* textureCombiner = material->mTextureCombiner;
    al::LightDirector* lightDirector = liveActorKit->mLightDirector;
    s32 stagesOffset = textureCombiner->mFragmentShaderOffset;
    for (s32 i = 0; (u32)i < 6; i++) {
        s32 stage = (s32)(stagesOffset != 0 ? (u8*)textureCombiner + stagesOffset + 0x288 : NULL) + (i * 7 << 2);
        u32* stageCommand = (u32*)(stage + 0x2C);
        if ((u8)field<s32>(stage, 0x2C) == 5) {
            stageCommand[5] = field<s32>(lightDirector, 0x470);
            stageCommand = nw::gfx::copyCommands6(sCommandPointer, &stageCommand[1]);
            sCommandPointer = stageCommand;
        }
    }
}

void al::MaterialDrawGroup::remove(nw::gfx::Model* model, nw::gfx::ResMesh* mesh)
{
    s32 moveCount;
    al::MaterialDrawEntry* entry;
    s32 i = 0;
    s32 entryNum = mEntryNum;
    if (entryNum > 0) {
        al::MaterialDrawEntry** entries = mEntries;
        for (;;) {
            entry = entries[i];
            if (entry->mModel == model && entry->mMesh == mesh) break;
            i++;
            if (entryNum <= i) return;
        }
        s32 v = entryNum - i;
        if (v - 1 > 0) {
            s32 moveOffset = 0;
            if (entryNum - 1 <= i) {
                moveCount = 0;
            } else {
                moveCount = 1 & ~v;
                if (moveCount == 1) {
                    moveOffset = 1;
                    entries[i] = entries[i + 1];
                }
            }
            while (mEntryNum - i - 1 > moveCount) {
                al::MaterialDrawEntry** entries3 = mEntries;
                s32 v4 = i + moveOffset + 1;
                moveCount += 2;
                entries3[i + moveOffset] = entries3[i + moveOffset + 1];
                al::MaterialDrawEntry** entries4 = mEntries;
                moveOffset += 2;
                entries4[v4] = entries4[v4 + 1];
            }
        }
        if (entry->mChangedLightCtrl && mEntryNum - 1 > i) {
            al::MaterialDrawEntry* nextEntry = mEntries[i];
            nextEntry->mChangedLightCtrl = nextEntry->mLightCtrl;
        }
        al::MaterialDrawEntry** entries6 = mEntries;
        s32 lastIndex = mEntryNum - 1;
        mEntryNum = lastIndex;
        entries6[lastIndex] = entry;
    }
}

void al::MaterialDrawGroup::updateLight(al::ActorLightCtrl* lightCtrl)
{
    s32 insertCount;
    al::MaterialDrawEntry* removedEntry;
    s32 removeCount;
    s32 entryNum = mEntryNum;
    s32 i = 0;
    if (entryNum > 0) {
        al::MaterialDrawEntry** entries = mEntries;
        while (entries[i]->mLightCtrl != lightCtrl) {
            i++;
            if (entryNum <= i) return;
        }
        al::MaterialDrawEntry* entry = entries[i];
        s32 j = 0;
        nw::gfx::Model* model = entry->mModel;
        nw::gfx::ResMesh* mesh = entry->mMesh;
        if (entryNum > 0) {
            for (;;) {
                removedEntry = entries[j];
                if (removedEntry->mModel == model && removedEntry->mMesh == mesh) break;
                j++;
                if (entryNum <= j) goto L54;
            }
            s32 v = entryNum - j;
            if (v - 1 > 0) {
                s32 removeOffset = 0;
                if (entryNum - 1 <= j) {
                    removeCount = 0;
                } else {
                    removeCount = 1 & ~v;
                    if (removeCount == 1) {
                        removeOffset = 1;
                        entries[j] = entries[j + 1];
                    }
                }
                while (mEntryNum - j - 1 > removeCount) {
                    al::MaterialDrawEntry** entries4 = mEntries;
                    s32 v4 = j + removeOffset + 1;
                    removeCount += 2;
                    entries4[j + removeOffset] = entries4[j + removeOffset + 1];
                    al::MaterialDrawEntry** entries5 = mEntries;
                    removeOffset += 2;
                    entries5[v4] = entries5[v4 + 1];
                }
            }
            if (removedEntry->mChangedLightCtrl && mEntryNum - 1 > j) {
                al::MaterialDrawEntry* nextEntry = mEntries[j];
                nextEntry->mChangedLightCtrl = nextEntry->mLightCtrl;
            }
            al::MaterialDrawEntry** entries7 = mEntries;
            s32 removeLastIndex = mEntryNum - 1;
            mEntryNum = removeLastIndex;
            entries7[removeLastIndex] = removedEntry;
        }
    L54:;
        s32 insertIndex = mEntryNum;
        nw::gfx::Model* model2 = entry->mModel;
        nw::gfx::ResMesh* mesh2 = entry->mMesh;
        al::ActorMaterialCtrl* materialCtrl = entry->mMaterialCtrl;
        i = 0;
        if (insertIndex > 0) {
            al::MaterialDrawEntry** entries8 = mEntries;
            do {
                al::MaterialDrawEntry* otherEntry = entries8[i];
                if (otherEntry->mModel == model2 && otherEntry->mMesh == mesh2) return;
                i++;
            } while (insertIndex > i);
        }
        s32 isLightChanged = 0;
        if (lightCtrl) {
            if (lightCtrl->mPreviousLight) {
                isLightChanged = 1;
            } else {
                s32 v7 = insertIndex;
                s32 isSameLightFound = 0;
                insertIndex = isSameLightFound;
                if (v7 > 0) {
                    do {
                        al::ActorLightCtrl* changedLightCtrl = mEntries[insertIndex]->mChangedLightCtrl;
                        if (changedLightCtrl) {
                            if (isSameLightFound != 0) goto L83;
                            if (lightCtrl->isSameLight(changedLightCtrl)) isSameLightFound = 1;
                        }
                        insertIndex++;
                    } while (mEntryNum > insertIndex);
                    if (isSameLightFound != 0) goto L82;
                }
                isLightChanged = 1;
            L82:;
                insertIndex = mEntryNum;
            }
        }
    L83:;
        al::MaterialDrawEntry* newEntry = mEntries[mEntryNum];
        newEntry->mLightCtrl = lightCtrl;
        newEntry->mModel = model2;
        newEntry->mMesh = mesh2;
        if ((s8)isLightChanged == 0) {
            newEntry->mChangedLightCtrl = NULL;
        } else {
            newEntry->mChangedLightCtrl = lightCtrl;
        }
        newEntry->mMaterialCtrl = materialCtrl;
        if (materialCtrl) {
            bool isExistCtrl = materialCtrl->isExistCtrl();
            mUpdateFlags = isExistCtrl | mUpdateFlags;
        }
        s32 lastIndex = mEntryNum - 1;
        s32 v12 = lastIndex - insertIndex;
        if (v12 + 1 > 0) {
            s32 insertOffset = 0;
            if (lastIndex + 1 <= insertIndex) {
                insertCount = 0;
            } else {
                insertCount = 1 & ~v12;
                if (insertCount == 1) {
                    al::MaterialDrawEntry** entries10 = mEntries;
                    insertOffset = 1;
                    entries10[lastIndex + 1] = entries10[lastIndex];
                }
            }
            while (v12 + 1 > insertCount) {
                al::MaterialDrawEntry** entries11 = mEntries;
                s32 v15 = lastIndex - (insertOffset + 1);
                insertCount += 2;
                entries11[lastIndex + insertOffset * -1 + 1] = entries11[lastIndex + insertOffset * -1];
                al::MaterialDrawEntry** entries12 = mEntries;
                insertOffset += 2;
                entries12[v15 + 1] = entries12[v15];
            }
        }
        mEntries[insertIndex] = newEntry;
        i = mEntryNum + 1;
        mEntryNum = i;
    }
}

void al::MaterialDrawGroup::add(nw::gfx::Model* model, nw::gfx::ResMesh* mesh, al::ActorLightCtrl* lightCtrl, al::ActorMaterialCtrl* materialCtrl)
{
    s32 insertCount;
    s32 entryNum = mEntryNum;
    s32 i = 0;
    if (entryNum > 0) {
        al::MaterialDrawEntry** entries = mEntries;
        do {
            al::MaterialDrawEntry* entry = entries[i];
            if (entry->mModel == model && entry->mMesh == mesh) return;
            i++;
        } while (entryNum > i);
    }
    s32 isLightChanged = 0;
    if (lightCtrl) {
        if (lightCtrl->mPreviousLight) {
            isLightChanged = 1;
        } else {
            s32 v2 = entryNum;
            s32 isSameLightFound = 0;
            entryNum = isSameLightFound;
            if (v2 > 0) {
                do {
                    al::ActorLightCtrl* changedLightCtrl = mEntries[entryNum]->mChangedLightCtrl;
                    if (changedLightCtrl) {
                        if (isSameLightFound != 0) goto L32;
                        if (lightCtrl->isSameLight(changedLightCtrl)) isSameLightFound = 1;
                    }
                    entryNum++;
                } while (mEntryNum > entryNum);
                if (isSameLightFound != 0) goto L31;
            }
            isLightChanged = 1;
        L31:;
            entryNum = mEntryNum;
        }
    }
L32:;
    al::MaterialDrawEntry* newEntry = mEntries[mEntryNum];
    newEntry->mLightCtrl = lightCtrl;
    newEntry->mModel = model;
    newEntry->mMesh = mesh;
    if ((s8)isLightChanged == 0) {
        newEntry->mChangedLightCtrl = NULL;
    } else {
        newEntry->mChangedLightCtrl = lightCtrl;
    }
    newEntry->mMaterialCtrl = materialCtrl;
    if (materialCtrl) {
        bool isExistCtrl = materialCtrl->isExistCtrl();
        mUpdateFlags = isExistCtrl | mUpdateFlags;
    }
    s32 lastIndex = mEntryNum - 1;
    s32 v7 = lastIndex - entryNum;
    if (v7 + 1 > 0) {
        s32 insertOffset = 0;
        if (lastIndex + 1 <= entryNum) {
            insertCount = 0;
        } else {
            insertCount = 1 & ~v7;
            if (insertCount == 1) {
                al::MaterialDrawEntry** entries4 = mEntries;
                insertOffset = 1;
                entries4[lastIndex + 1] = entries4[lastIndex];
            }
        }
        while (v7 + 1 > insertCount) {
            al::MaterialDrawEntry** entries5 = mEntries;
            s32 v10 = lastIndex - (insertOffset + 1);
            insertCount += 2;
            entries5[lastIndex + insertOffset * -1 + 1] = entries5[lastIndex + insertOffset * -1];
            al::MaterialDrawEntry** entries6 = mEntries;
            insertOffset += 2;
            entries6[v10 + 1] = entries6[v10];
        }
    }
    mEntries[entryNum] = newEntry;
    mEntryNum++;
}

al::MaterialDrawGroup::MaterialDrawGroup(const char* materialName, nw::gfx::Material* material, nw::gfx::ResMesh* mesh, nw::gfx::ResShape* shape, nw::gfx::RenderContext* renderContext, s32 modelNum, s32 meshNum)
{
    mMaxEntryNum = 0;
    mEntryNum = 0;
    mEntries = NULL;
    mUpdateFlags = 0;
    mAnimFlags = 0;
    mMaterialName = materialName;
    mMeshNum = meshNum;
    mRenderContext = renderContext;
    mCommandListCache = NULL;
    mMaterial = material;
    mMesh = mesh;
    mCommandListCache = new al::CommandListCache(0x2000, 2, true, true);
    sGraphics->lockDrawContext();
    clearBoundTextures();
    sLookupTableAbsRegister = 0;
    sLookupTableInputRegister = 0;
    sLookupTableScaleRegister = 0;
    mCommandListCache->beginRecord();
    nw::gfx::sendMaterialWithShader(NULL, mRenderContext->mShaderContext, mMaterial);
    nw::gfx::sendMeshShaderMode(mRenderContext->mShaderContext, mesh, shape);
    mCommandListCache->endRecord();
    sGraphics->unlockDrawContext();
    s32 maxEntryNum = mMeshNum * modelNum;
    mMaxEntryNum = maxEntryNum;
    mEntries = (al::MaterialDrawEntry**)operator new[](maxEntryNum << 2);
    for (s32 i = 0; mMaxEntryNum > i; i++) {
        void* entry = operator new(0x14);
        if (entry) field<s32>(entry, 0x4) = 0;
        field<s32>(entry, 0x0) = 0;
        field<s32>(entry, 0x8) = 0;
        field<s32>(entry, 0xC) = 0;
        field<s32>(entry, 0x10) = 0;
        mEntries[i] = (al::MaterialDrawEntry*)entry;
    }
    if (nw::gfx::isExistTextureProjection(mMaterial)) mUpdateFlags |= 1;
}

al::MaterialDrawGroup::~MaterialDrawGroup()
{
    al::CommandListCache* commandListCache = mCommandListCache;
    if (commandListCache) {
        commandListCache->~CommandListCache();
        operator delete(commandListCache);
    }
}

void al::ExecutorActorModelDraw::createDrawers()
{
    nw::ut::ResDictionary* b54;
    s32 b4c[10];
    const char* r5;
    s32 otherMaterial;
    s32 meshNum;
    s32 groupNum;
    s32 materialAnim;
    s32 memberTarget;
    s32 v54;
    s32 v55;
    const char* p5;
    s32 animFlag;
    bool v62;
    bool v64;
    bool v65;
    bool v66;
    bool v67;
    bool v68;
    bool v69;
    bool v70;
    bool v71;
    bool v72;
    bool v73;
    s32 material;
    s64 q1;
    s32 materialGroupNum = al::calcMaterialGroupIndices(mResModel, &mMeshNum, &mGroupIndices);
    mGroupNum = materialGroupNum;
    mGroups = (al::MaterialDrawGroup**)operator new[](materialGroupNum << 2);
    s32 groupIndex = 0;
    s32 v4 = groupIndex;
    s32 meshIndex = groupIndex;
    if (mResModel->mMeshNum > 0) {
        do {
            if (groupIndex <= mGroupIndices[meshIndex]) {
                nw::gfx::ResModel* resModel = mResModel;
                s32 meshesOffset = resModel->mMeshesOffset;
                s32 v6 = (s32)(meshesOffset != 0 ? (u8*)resModel + meshesOffset + 0xB8 : (u8*)(void*)v4);
                s32 v7 = field<s32>(v6, meshIndex * 4);
                nw::gfx::ResMesh* mesh = v7 != 0 ? (nw::gfx::ResMesh*)(v6 + (meshIndex << 2) + v7) : (nw::gfx::ResMesh*)v4;
                s32 materialsOffset = resModel->mMaterialsOffset;
                s32 materialIndex = mesh->mMaterialIndex;
                s32 v8 = (s32)(materialsOffset != 0 ? (u8*)resModel + materialsOffset + 0xC0 : (u8*)(void*)v4);
                if (v8 == 0) {
                    material = 0;
                } else {
                    s32 v10 = v8 + (materialIndex << 4);
                    s32 v11 = field<s32>(v10, 0x28);
                    material = v11 != 0 ? v11 + v10 + 0x28 : v4;
                }
                s32 shapeIndex = mesh->mShapeIndex;
                field<s32>(b4c, 0x4) = (s32)mModel->mMaterialsBegin[materialIndex];
                s32 shapesOffset = resModel->mShapesOffset;
                s32 v12 = (s32)(shapesOffset != 0 ? (u8*)resModel + shapesOffset + 0xC8 : (u8*)(void*)v4) + (shapeIndex << 2);
                s32 shapeOffset = field<s32>(v12, 0x0);
                field<s32>(b4c, 0x14) = shapeOffset != 0 ? shapeOffset + v12 : v4;
                void* p = operator new(0x2C);
                field<s32>(b4c, 0x0) = (s32)p;
                if (p) {
                    s32 v15 = field<s32>(material, 0xC);
                    nw::gfx::ResModel* resModel2 = mResModel;
                    const char* p2 = (const char*)(material + 0xC);
                    const char* materialName = v15 != 0 ? &p2[v15] : (const char*)v4;
                    s32 sameMaterialMeshNum = 0;
                    s32 otherMeshIndex = sameMaterialMeshNum;
                    if (resModel2->mMeshNum > 0) {
                        do {
                            s32 meshesOffset2 = resModel2->mMeshesOffset;
                            s32 materialsOffset2 = resModel2->mMaterialsOffset;
                            s32 v17 = (s32)(meshesOffset2 != 0 ? (u8*)resModel2 + meshesOffset2 + 0xB8 : (u8*)(void*)v4);
                            s32 v18 = field<s32>(v17, otherMeshIndex * 4);
                            s32 otherMaterialIndex = field<s32>(v18 != 0 ? v17 + (otherMeshIndex << 2) + v18 : v4, 0x1C);
                            s32 v20 = (s32)(materialsOffset2 != 0 ? (u8*)resModel2 + materialsOffset2 + 0xC0 : (u8*)(void*)v4);
                            if (v20 == 0) {
                                otherMaterial = 0;
                            } else {
                                s32 v22 = v20 + (otherMaterialIndex << 4);
                                s32 v23 = field<s32>(v22, 0x28);
                                otherMaterial = v23 != 0 ? v22 + v23 + 0x28 : v4;
                            }
                            s32 v24 = field<s32>(otherMaterial, 0xC);
                            q1 = ((s64 (*)(void*, void*))(bool (*)(const char*, const char*))&al::isEqualString)(v24 != 0 ? (void*)(otherMaterial + v24 + 0xC) : NULL, (void*)materialName);
                            bool isSameMaterial = (s32)q1;
                            p2 = (const char*)(s32)(q1 >> 32);
                            meshNum = resModel2->mMeshNum;
                            if (isSameMaterial) sameMaterialMeshNum++;
                            otherMeshIndex++;
                        } while (meshNum > otherMeshIndex);
                    }
                    s32 v26 = field<s32>(material, 0xC);
                    s32 v27 = material + 0xC;
                    nw::gfx::RenderContext* renderContext = mRenderContext;
                    if (v26 != 0) p2 = (const char*)(v26 + v27);
                    r5 = (const char*)b4c;
                    s32 v28 = mModelNum;
                    s32 v29 = sameMaterialMeshNum;
                    if (v26 == 0) p2 = (const char*)v4;
                    al::MaterialDrawGroup* materialDrawGroup = (al::MaterialDrawGroup*)field<s32>(r5, 0x0);
                    new (materialDrawGroup) al::MaterialDrawGroup(p2, (nw::gfx::Material*)field<s32>(r5, 0x4), mesh, (nw::gfx::ResShape*)field<s32>(b4c, 0x14), renderContext, v28, v29);
                    p = materialDrawGroup;
                }
                mGroups[groupIndex] = (al::MaterialDrawGroup*)p;
                groupIndex++;
            }
            meshIndex++;
        } while (mResModel->mMeshNum > meshIndex);
    }
    s32 k = 0;
    if (mGroupNum - 1 > 0) {
        do {
            groupNum = mGroupNum;
            r5 = (const char*)(k + 1);
            while (groupNum > (s32)r5) {
                al::MaterialDrawGroup** groups = mGroups;
                bool isDrawnAfter = nw::gfx::isMeshDrawnAfter(groups[k]->mMesh, groups[(s32)r5]->mMesh, mResModel, mModel);
                if (isDrawnAfter) {
                    al::MaterialDrawGroup** groups2 = mGroups;
                    al::MaterialDrawGroup* groups22 = groups2[k];
                    groups2[k] = groups2[(s32)r5];
                    mGroups[(s32)r5] = groups22;
                    for (s32 m = 0; mMeshNum > m; m++) {
                        s32* groupIndices = mGroupIndices;
                        s32 groupIndices2 = groupIndices[m];
                        if (groupIndices2 == k) {
                            groupIndices[m] = (s32)r5;
                        } else if ((u32)groupIndices2 == (u32)(s32)r5) {
                            groupIndices[m] = k;
                        }
                    }
                }
                groupNum = mGroupNum;
                r5 = &r5[1];
            }
            k++;
        } while (groupNum - 1 > k);
    }
    nw::gfx::AnimGroup* materialAnimGroup = mModel->mMaterialAnimGroup;
    s32 animIndex = 0;
    for (;;) {
        field<s32>(b4c, 0x8) = animIndex;
        nw::gfx::ResGraphicsFile* resFile = *mResFile;
        s32 v34 = field<s32>(b4c, 0x8);
        if (field<s32>(resFile, 0x6C) <= v34) break;
        s32 v35 = field<s32>(resFile, 0x70);
        s32 v36 = (s32)(v35 != 0 ? (u8*)resFile + v35 + 0x70 : (u8*)(void*)v4);
        if (v36 == 0) {
            materialAnim = 0;
        } else {
            s32 v38 = v36 + (v34 << 4);
            s32 v39 = field<s32>(v38, 0x28);
            materialAnim = v39 != 0 ? v39 + v38 + 0x28 : v4;
        }
        s32 memberNum = field<s32>(materialAnim, 0x18);
        for (s32 n = 0; n < memberNum; n++) {
            s32 v41 = field<s32>(materialAnim, 0x1C);
            s32 animMember = v41 != 0 ? materialAnim + v41 + 0x1C : v4;
            if (animMember != 0) {
                s32 v43 = animMember + (n << 4);
                s32 v44 = field<s32>(v43, 0x28);
                animMember = v44 == 0 ? v4 : v43 + v44 + 0x28;
            }
            s32 v45 = field<s32>(animMember, 0x4);
            s32 v46 = animMember + 4;
            if (v45 != 0) r5 = (const char*)(v45 + v46);
            nw::anim::ResAnimGroup* resAnimGroup = materialAnimGroup->mResAnimGroup;
            if (v45 == 0) r5 = (const char*)v4;
            s32 membersOffset = resAnimGroup->mMembersOffset;
            s32 memberDict = (s32)(membersOffset != 0 ? (u8*)resAnimGroup + membersOffset + 0x14 : (u8*)(void*)v4);
            nw::ut::ResDictionaryNode* resDictionaryNode = (nw::ut::ResDictionaryNode*)memberDict;
            s32 v48 = 0;
            if ((u32)(s32)resDictionaryNode != (u32)v48) {
                resDictionaryNode = (nw::ut::ResDictionaryNode*)r5;
                v48 = 0;
            }
            b54 = (nw::ut::ResDictionary*)memberDict;
            if ((u32)(s32)resDictionaryNode != (u32)v48) {
                nw::ut::ResDictionaryNode* resDictionaryNode2 = nw::ut::findDictionaryNode(&b54, r5, strlen(r5));
                resDictionaryNode = resDictionaryNode2;
                v48 = 0;
                if ((u32)(s32)resDictionaryNode != (u32)v48) {
                    s32 v52 = field<s32>(resDictionaryNode2, 0xC);
                    resDictionaryNode = (nw::ut::ResDictionaryNode*)v52;
                    v48 = 0;
                    memberTarget = (s32)((u32)(s32)resDictionaryNode == (u32)v48 ? (u8*)(void*)v4 : (u8*)resDictionaryNode2 + v52 + 0xC);
                    goto LFA;
                }
            }
            memberTarget = 0;
        LFA:;
            s32 v53 = memberTarget;
            if (v53 != 0) {
                switch (field<s32>(v53, 0x10)) {
                case 1:
                    v54 = field<s32>(memberTarget, 0x1C);
                    v55 = memberTarget + 0x1C;
                    if (v54 != 0) goto L11E;
                    break;
                case 2:
                    v54 = field<s32>(memberTarget, 0x1C);
                    v55 = memberTarget + 0x1C;
                    if (v54 != 0) goto L11E;
                    break;
                case 3:
                    v54 = field<s32>(memberTarget, 0x1C);
                    v55 = memberTarget + 0x1C;
                    if (v54 != 0) goto L11E;
                    break;
                case 4:
                    v54 = field<s32>(memberTarget, 0x1C);
                    v55 = memberTarget + 0x1C;
                    if (v54 != 0) goto L11E;
                    break;
                case 5:
                    v54 = field<s32>(memberTarget, 0x1C);
                    v55 = memberTarget + 0x1C;
                    if (v54 != 0) goto L11E;
                    break;
                case 0: default:
                    p5 = "Unknown";
                    goto L123;
                }
                p5 = (const char*)v4;
                goto L123;
            L11E:;
                p5 = (const char*)(v54 + v55);
            L123:;
                s32 targetGroupIndex = 0;
                if (mGroupNum > 0) {
                    for (;;) {
                        bool isTargetGroup = al::isEqualString(p5, mGroups[targetGroupIndex]->mMaterialName);
                        if (isTargetGroup) break;
                        targetGroupIndex++;
                        if (mGroupNum <= targetGroupIndex) goto L136;
                    }
                    r5 = (const char*)mGroups[targetGroupIndex];
                    goto L138;
                }
            L136:;
                r5 = (const char*)*mGroups;
            L138:;
                s32 v59 = field<s32>(memberTarget, 0x4);
                s32 v60 = memberTarget + 4;
                if (v59 != 0) p5 = (const char*)(v59 + v60);
                s32 memberType = field<s32>(memberTarget, 0x10);
                if (v59 == 0) p5 = NULL;
                switch (memberType) {
                case 1:
                    v62 = al::isEqualSubString(p5, "Constant0");
                    if (v62) {
                        animFlag = 0x30;
                        goto L192;
                    }
                    v64 = al::isEqualSubString(p5, "Constant1");
                    if (v64) {
                        animFlag = 0x50;
                        goto L192;
                    }
                    v65 = al::isEqualSubString(p5, "Constant2");
                    if (v65) {
                        animFlag = 0x90;
                        goto L192;
                    }
                    v66 = al::isEqualSubString(p5, "Constant3");
                    if (v66) {
                        animFlag = 0x110;
                        goto L192;
                    }
                    v67 = al::isEqualSubString(p5, "Constant4");
                    if (v67) {
                        animFlag = 0x210;
                        goto L192;
                    }
                    v68 = al::isEqualSubString(p5, "Constant5");
                    if (v68) {
                        animFlag = 0x410;
                        goto L192;
                    }
                    v69 = al::isEqualSubString(p5, "Emission");
                    if (v69) {
                        animFlag = 0x810;
                        goto L192;
                    }
                    v70 = al::isEqualSubString(p5, "Ambient");
                    if (v70) {
                        animFlag = 0x1010;
                        goto L192;
                    }
                    v71 = al::isEqualSubString(p5, "Diffuse");
                    if (v71) {
                        animFlag = 0x2010;
                        goto L192;
                    }
                    v72 = al::isEqualSubString(p5, "Specular0");
                    if (v72) {
                        animFlag = 0x4010;
                        goto L192;
                    }
                    v73 = al::isEqualSubString(p5, "Specular1");
                    if (v73) {
                        animFlag = 0x8010;
                        goto L192;
                    }
                    break;
                case 2:
                    animFlag = 4;
                    goto L192;
                case 3:
                    animFlag = 2;
                    goto L192;
                case 4:
                    animFlag = 8;
                    goto L192;
                case 5:
                    animFlag = 1;
                    goto L192;
                case 0: default:
                    break;
                }
                animFlag = 0;
            L192:;
                field<s32>(r5, 0x18) = field<s32>(r5, 0x18) | animFlag;
                field<s32>(r5, 0x14) = animFlag | field<s32>(r5, 0x14);
            }
        }
        animIndex = field<s32>(b4c, 0x8) + 1;
    }
}

void al::ExecutorActorModelDraw::removeModel(nw::gfx::Model* model)
{
    for (s32 i = 0; mMeshNum > i; i++) {
        s32 groupIndex = mGroupIndices[i];
        s32* meshes = model->mMeshOffsetsBegin;
        if (meshes == model->mMeshOffsetsEnd) {
            nw::gfx::ResTransformNode* resModel = model->mResource;
            s32 meshesOffset = field<s32>(resModel, 0xB8);
            meshes = meshesOffset != 0 ? (s32*)((u8*)resModel + meshesOffset + 0xB8) : NULL;
        }
        s32 mesh = meshes[i];
        s32* meshEntry = &meshes[i];
        s32 v2 = mesh;
        if (v2 != 0) mesh = (s32)((u8*)meshEntry + mesh);
        al::MaterialDrawGroup** groups = mGroups;
        if (v2 == 0) mesh = 0;
        groups[groupIndex]->remove(model, (nw::gfx::ResMesh*)mesh);
    }
}

void al::ExecutorActorModelDraw::addModelNum()
{
    mModelNum++;
}

void al::ExecutorActorModelDraw::updateLight(al::ActorLightCtrl* lightCtrl)
{
    for (s32 i = 0; mGroupNum > i; i++) {
        mGroups[i]->updateLight(lightCtrl);
    }
}

void al::ExecutorActorModelDraw::addModel(nw::gfx::Model* model, al::ActorLightCtrl* lightCtrl, al::ActorMaterialCtrl* materialCtrl)
{
    for (s32 i = 0; mMeshNum > i; i++) {
        s32 groupIndex = mGroupIndices[i];
        s32* meshes = model->mMeshOffsetsBegin;
        if (meshes == model->mMeshOffsetsEnd) {
            nw::gfx::ResTransformNode* resModel = model->mResource;
            s32 meshesOffset = field<s32>(resModel, 0xB8);
            meshes = meshesOffset != 0 ? (s32*)((u8*)resModel + meshesOffset + 0xB8) : NULL;
        }
        s32 mesh = meshes[i];
        s32* meshEntry = &meshes[i];
        s32 v2 = mesh;
        if (v2 != 0) mesh = (s32)((u8*)meshEntry + mesh);
        al::MaterialDrawGroup** groups = mGroups;
        if (v2 == 0) mesh = 0;
        groups[groupIndex]->add(model, (nw::gfx::ResMesh*)mesh, lightCtrl, materialCtrl);
    }
}

al::ExecutorActorModelDraw::ExecutorActorModelDraw(const char* name)
    : al::ExecutorActorModelDrawBase(name)
{
    mModelNum = 0;
    mGroupNum = 0;
    mGroups = NULL;
    mMeshNum = 0;
    mGroupIndices = NULL;
}

al::ExecutorActorModelDraw::~ExecutorActorModelDraw()
{
    for (s32 i = 0; mGroupNum > i; i++) {
        al::MaterialDrawGroup* groups = mGroups[i];
        if (groups) {
            groups->~MaterialDrawGroup();
            operator delete(groups);
        }
    }
}

bool al::isInvalidFog(bool isForce)
{
    bool isInvalid;
    if (isForce) return false;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::FogDirector* fogDirector = liveActorKit->mFogDirector;
    if (!fogDirector->mIsSuspended) {
        isInvalid = fogDirector->mIsInvalid;
        if (!isInvalid) return isInvalid;
    }
    isInvalid = true;
    return isInvalid;
}

void nw::gfx::sendLookupTable(nw::gfx::ResImageLookupTable* table, s32 tableType)
{
    if (sSentLookupTables[tableType] == table) return;
    sSentLookupTables[tableType] = table;
    void* tableCommands = NULL;
    u32* sCommandPointer2 = sCommandPointer;
    if (tableType != 0x17) {
        *sCommandPointer2 = (tableType + ((u32)tableType >= 7)) * 0x100;
        sCommandPointer2[1] = 0xF01C5;
        sCommandPointer = &sCommandPointer2[2];
    } else {
        *sCommandPointer2 = 0;
        sCommandPointer2[1] = 0xF00E6;
        sCommandPointer = &sCommandPointer2[2];
    }
    s32 commandsOffset = table->mCommandsOffset;
    s32 commandsSize = table->mCommandsSize;
    if (commandsOffset != 0) tableCommands = (u8*)table + commandsOffset + 0x10;
    memcpy(sCommandPointer, tableCommands, commandsSize);
    sCommandPointer = (u32*)((u8*)sCommandPointer + (commandsSize & ~3));
}

void al::rotateVector4(sead::Vector4f* out, const sead::Matrix34f& mtx, const sead::Vector4f& vec)
{
    f32 x = vec.x;
    f32 y = vec.y;
    f32 z = vec.z;
    f32 w = vec.w;
    f32 x2 = mtx.m[1][0] * x + mtx.m[1][1] * y + mtx.m[1][2] * z + mtx.m[1][3] * w;
    f32 x3 = mtx.m[2][0] * x + mtx.m[2][1] * y + mtx.m[2][2] * z + mtx.m[2][3] * w;
    out->x = mtx.m[0][0] * x + mtx.m[0][1] * y + mtx.m[0][2] * z + mtx.m[0][3] * w;
    out->y = x2;
    out->z = x3;
    out->w = w;
}

void nw::gfx::writeMatrixToCommand(f32* command, const sead::Matrix34f& mtx)
{
    f32 m = mtx.m[0][1];
    f32 m4 = mtx.m[0][2];
    f32 m5 = mtx.m[0][3];
    f32 m6 = mtx.m[1][0];
    f32 m7 = mtx.m[1][1];
    f32 m8 = mtx.m[1][2];
    f32 m9 = mtx.m[1][3];
    f32 m10 = mtx.m[2][0];
    f32 m11 = mtx.m[2][1];
    f32 m2 = mtx.m[2][2];
    f32 m3 = mtx.m[2][3];
    command[3] = mtx.m[0][0];
    command[2] = m;
    command[1] = m4;
    *command = m5;
    command[7] = m6;
    command[6] = m7;
    command[5] = m8;
    command[4] = m9;
    command[11] = m10;
    command[10] = m11;
    command[9] = m2;
    command[8] = m3;
}

void nw::gfx::sendLightPosition(s32 lightIndex, sead::Vector4f* position)
{
    s32 mantissaX;
    s32 mantissaY;
    s32 mantissaZ;
    s32 x = bits(position->x);
    s32 y = bits(position->y);
    s32 halfX = x & (s32)0x80000000;
    if (halfX != 0) halfX = 0x8000;
    s32 v2 = x & 0x7FFFFFFF;
    s32 exponentX = (u32)(x << 1) >> 0x18;
    if (v2 == 0) {
        mantissaX = (u32)(x & 0x7FFFFF) >> 0xD;
    } else {
        v2 = exponentX - 0x70;
        mantissaX = (u32)(x & 0x7FFFFF) >> 0xD;
        if (exponentX - 0x70 < 0) goto L17;
        if (v2 > 0x1F) {
            halfX = 0x7C00;
            goto L17;
        }
    }
    halfX = mantissaX | halfX | (v2 & 0x1F) << 0xA;
L17:;
    s32 halfY = y & (s32)0x80000000;
    s32 exponentY = (u32)(y << 1) >> 0x18;
    if (halfY != 0) halfY = 0x8000;
    s32 v7 = y & 0x7FFFFFFF;
    s32 v8 = (u16)halfX;
    if (v7 == 0) {
        mantissaY = (u32)(y & 0x7FFFFF) >> 0xD;
    } else {
        v7 = exponentY - 0x70;
        mantissaY = (u32)(y & 0x7FFFFF) >> 0xD;
        if (exponentY - 0x70 < 0) goto L2A;
        if (v7 > 0x1F) {
            halfY = 0x7C00;
            goto L2A;
        }
    }
    halfY = mantissaY | halfY | (v7 & 0x1F) << 0xA;
L2A:;
    s32 halfXY = v8 | halfY << 16;
    s32 z = bits(position->z);
    s32 halfZ = z & (s32)0x80000000;
    if (halfZ != 0) halfZ = 0x8000;
    s32 exponentZ = (u32)(z << 1) >> 0x18;
    s32 v13 = z & 0x7FFFFFFF;
    if (v13 == 0) {
        mantissaZ = (u32)(z & 0x7FFFFF) >> 0xD;
    } else {
        v13 = exponentZ - 0x70;
        mantissaZ = (u32)(z & 0x7FFFFF) >> 0xD;
        if (exponentZ - 0x70 < 0) goto L3F;
        if (v13 > 0x1F) {
            halfZ = 0x7C00;
            goto L3F;
        }
    }
    halfZ = mantissaZ | halfZ | (v13 & 0x1F) << 0xA;
L3F:;
    u32* sCommandPointer2 = sCommandPointer;
    sCommandPointer2[2] = (u16)halfZ;
    sCommandPointer2[3] = 0;
    *sCommandPointer2 = halfXY;
    sCommandPointer2[1] = (lightIndex << 4) + (s32)(s32)0x801F0144;
    sCommandPointer = &sCommandPointer2[4];
}

void nw::gfx::resetVertexUniforms()
{
    memcpy(sCommandPointer, (void*)data_003F03EC, 0x170);
    sCommandPointer = &sCommandPointer[92];
}

void nw::gfx::sendModelMatrix(nw::gfx::Model* model, nw::gfx::Model** lastModel, bool isUseIdentityMatrix)
{
    u32* nextCommand;
    sead::Matrix34f* normalMtx;
    sead::Matrix34f* matrix34f;
    u32* sCommandPointer2;
    if (*lastModel != model) {
        if (!isUseIdentityMatrix) {
            if (model) {
                nw::ut::internal::RuntimeTypeInfo* typeInfo = model->getRuntimeTypeInfo();
                while (typeInfo != &sSkeletalModelTypeInfo) {
                    typeInfo = typeInfo->mParent;
                    if (!typeInfo) goto L43;
                }
                if (model) {
                    if ((1 & ~field<s32>(field<s32>(field<s32>(model, 0x220), 0x8), 0x28)) == 0) {
                        u32* sCommandPointer3 = sCommandPointer;
                        *sCommandPointer3 = (s32)(s32)0x80000000;
                        sCommandPointer3[1] = 0xF02C0;
                        nw::gfx::writeUniform3x4WithHeader((f32*)&sCommandPointer3[2], model->mWorldMatrix.m[0], 0xBF02C1);
                        nextCommand = &sCommandPointer[16];
                        sCommandPointer = nextCommand;
                    } else {
                        sead::Matrix34f* matrix34f3 = nn::math::MTX34Identity();
                        u32* sCommandPointer4 = sCommandPointer;
                        *sCommandPointer4 = (s32)(s32)0x80000000;
                        sCommandPointer4[1] = 0xF02C0;
                        nw::gfx::writeUniform3x4WithHeader((f32*)&sCommandPointer4[2], matrix34f3->m[0], 0xBF02C1);
                        nextCommand = &sCommandPointer[16];
                        sCommandPointer = nextCommand;
                    }
                    normalMtx = &model->mNormalMtx;
                    goto L35;
                }
            }
        L43:;
            matrix34f = nn::math::MTX34Identity();
            sCommandPointer2 = sCommandPointer;
            *sCommandPointer2 = (s32)(s32)0x80000000;
            sCommandPointer2[1] = 0xF02C0;
            nw::gfx::writeUniform3x4WithHeader((f32*)&sCommandPointer2[2], matrix34f->m[0], 0xBF02C1);
            normalMtx = &model->mNormalMtx;
            nextCommand = &sCommandPointer[16];
            sCommandPointer = nextCommand;
        L35:;
            *nextCommand = (s32)(s32)0x80000003;
            nextCommand[1] = 0xF02C0;
            nw::gfx::writeUniform3x4WithHeader((f32*)&nextCommand[2], normalMtx->m[0], 0xBF02C1);
            sCommandPointer = &sCommandPointer[16];
            *lastModel = model;
            return;
        }
        sead::Matrix34f* matrix34f4 = nn::math::MTX34Identity();
        u32* sCommandPointer5 = sCommandPointer;
        *sCommandPointer5 = (s32)(s32)0x80000000;
        sCommandPointer5[1] = 0xF02C0;
        nw::gfx::writeUniform3x4WithHeader((f32*)&sCommandPointer5[2], matrix34f4->m[0], 0xBF02C1);
        sCommandPointer = &sCommandPointer[16];
    }
}

void nw::gfx::sendMaterial(nw::gfx::Camera* camera, nw::gfx::ShaderContext* shaderContext, nw::gfx::Material* material)
{
    s32 v20;
    f32 x5;
    f32 sViewportNear2;
    s32 v50;
    s32 v57;
    s32 v64;
    f32 x6;
    s32 v9;
    nw::gfx::ResMaterialData* shaderParameter = material->mShaderParameter;
    nw::gfx::sendMaterialShaderParameters(shaderContext, material->mShaderProgram, shaderParameter);
    nw::gfx::ResMaterialData* shadingParameter = material->mShadingParameter;
    al::getLiveActorKit();
    u32 vertexBoolConstants = shaderContext->mVertexBoolConstants;
    s32 v3 = (s32)(1 & ~shadingParameter->mFlags) == 0 ? 1 : 0;
    shaderContext->mVertexBoolConstants = v3 != 0 ? (s32)(vertexBoolConstants | 0x8000) : (s32)(vertexBoolConstants & ~0x8000);
    u32* sCommandPointer2 = sCommandPointer;
    sCommandPointer2[2] = v3;
    sCommandPointer2[3] = 0x1008F;
    *sCommandPointer2 = v3 ^ 1;
    sCommandPointer2[1] = 0x101C6;
    sCommandPointer = &sCommandPointer2[4];
    nw::gfx::ResMaterialData* rasterization = material->mRasterization;
    data_003F147A = (1 & ~field<s32>(rasterization, 0x104)) == 0 ? 1 : 0;
    data_003F14D0 = field<s32>(rasterization, 0x10C);
    if ((data_003F38A4 & 1) == 0 && __cxa_guard_acquire((s32*)&data_003F38A4)) {
        data_00430CE4 = (s32)(s32)0x8017004D;
        data_00430CDC = 0x1006D;
    }
    s32 v4 = data_003F14C4;
    if (v4 == 0) {
        data_00430CD8 = 1;
        data_00430CE0 = sDepthScaleCommand;
        sViewportNear2 = sViewportNear;
        x5 = (sViewportNear2 - sViewportFar) * (f32&)data_003F14D0;
    } else {
        data_00430CE0 = v4;
        data_00430CD8 = 0;
        sViewportNear2 = 0.0f;
        x5 = -(f32&)data_003F14D0;
    }
    if (data_003F147A != 0) {
        if (sDepthFormat - 0x8100 == 0xA5) {
            x6 = 0.000015259022f;
        } else {
            x6 = 5.960465e-8f;
            x5 *= 128.0f;
        }
        sViewportNear2 = sViewportNear2 - x5 * x6;
    }
    s32 v5 = (u32)(bits(sViewportNear2) << 1) >> 0x18;
    s32 v6 = bits(sViewportNear2) & 0x7FFFFF;
    s32 v7 = (bits(sViewportNear2) & (s32)0x80000000) != 0 ? 0x800000 : 0;
    s32 v8 = bits(sViewportNear2) & 0x7FFFFFFF;
    if (v8 == 0) {
        v9 = (u32)v6 >> 7;
    } else {
        v8 = v5 - 64;
        v9 = (u32)v6 >> 7;
        if (v5 - 64 < 0) goto L64;
        if (v8 > 0x7F) {
            v7 = 0x7F0000;
            goto L64;
        }
    }
    v7 = v9 | v7 | (v8 & 0x7F) << 16;
L64:;
    data_00430CE8 = v7;
    u32* p = nw::gfx::copyCommands6(sCommandPointer, (u32*)&data_00430CD8);
    copy<2>(p, (u8*)rasterization + 0x110);
    sCommandPointer = &p[2];
    nw::gfx::sendTextureCoordinators(camera, shaderContext, material->mTextureCoordinator);
    nw::gfx::ResMaterialData* textureMapper = material->mTextureMapper;
    s32 textureEnableBits = 0;
    s32 textureIndex = textureEnableBits;
    s32 v15 = textureEnableBits;
    do {
        s32* p2 = &textureMapper->mTextureMapperOffsets[textureIndex];
        s32 p22 = *p2;
        s32 mapper = (s32)(p22 != 0 ? (u8*)p2 + p22 : (u8*)(void*)v15);
        if (mapper != 0) {
            s32 mapperCommandSize = field<s32>(mapper, 0x48);
            textureEnableBits |= lsl(1, textureIndex);
            memcpy(sCommandPointer, (void*)(mapper + 16), mapperCommandSize);
            sCommandPointer = (u32*)((u8*)sCommandPointer + (mapperCommandSize & ~3));
        }
        textureIndex++;
        v20 = textureIndex;
    } while (v20 < 3);
    u32* sCommandPointer3 = sCommandPointer;
    *sCommandPointer3 = textureEnableBits | 0x10000;
    sCommandPointer3[1] = 0x50080;
    sCommandPointer = &sCommandPointer3[2];
    if ((s32)(1 & ~shaderParameter->mFlags) == 0) {
        nw::gfx::ResMaterialData* fragmentLighting = material->mFragmentLighting;
        s32 fragmentShaderOffset = fragmentLighting->mFragmentShaderOffset;
        nw::gfx::ResFragmentLighting* resFragmentLighting = (nw::gfx::ResFragmentLighting*)((s32)(fragmentShaderOffset != 0 ? (u8*)fragmentLighting + fragmentShaderOffset + 0x288 : (u8*)(void*)v15) + 16);
        al::LiveActorKit* liveActorKit2 = al::getLiveActorKit();
        al::LightDirector* lightDirector = liveActorKit2->mLightDirector;
        s32 bumpTexture = (u8)resFragmentLighting->mBumpTexture;
        s32 bumpMode = (u8)resFragmentLighting->mBumpMode;
        s32 v23 = field<u8>(resFragmentLighting, 0x14);
        s32 layerConfig = resFragmentLighting->mLayerConfig;
        s32 fresnelConfig = resFragmentLighting->mFresnelConfig;
        s32 v24 = v23;
        if (v24 != 0) v23 = 1;
        s32 v25 = v23 - 1 & bumpMode;
        u32 flags = resFragmentLighting->mFlags;
        s32 v26 = (((u32)v24 >= 0) != 0);
        s32 v27 = 1 & ~flags;
        s32 v28 = 2 & ~flags;
        s32 v29 = ((v26 != 0) != 0);
        s32 v30 = 4 & ~flags;
        s32 v31 = (s32)(32 & ~flags) == 0 ? 1 : 0;
        u32* sCommandPointer4 = sCommandPointer;
        sCommandPointer4[3] = 0x401C4;
        *sCommandPointer4 = (u8)fresnelConfig << 2 | (u8)layerConfig << 4 | bumpTexture << 0x16 | (v27 == 0 ? 1 : 0) << 0x1B | bumpMode << 0x1C | ((v25 == 0 ? 1 : 0) ^ 1) << 0x1E | (s32)0x80000400;
        sCommandPointer4[1] = 0xF01C3;
        sCommandPointer4[2] = ((v28 == 0 ? 1 : 0) ^ 1) << 16 | ((v30 == 0 ? 1 : 0) ^ 1) << 0x11 | ((u8)fresnelConfig == 0 ? 1 : 0) << 0x13 | (v31 != 0 ? 0 : 7) << 0x14 | 0x40000;
        sCommandPointer = &sCommandPointer4[4];
        u32 flags2 = resFragmentLighting->mFlags;
        s32 v32 = 8 & ~flags2;
        s32 v33 = v32 == 0 ? 1 : 0;
        nw::gfx::ResFragmentLight* resFragmentLight = lightDirector->mResFragmentLight;
        s32 v34 = (s32)(16 & ~flags2) == 0 ? 1 : 0;
        s32 v35 = (resFragmentLight->mFlags & 2) >> 1;
        s32 v36 = resFragmentLight->mLightKind != 0 && (data_003F14D4 & 1) == 0 ? 0 : 1;
        s32 v37 = v36 == 0 ? v15 : 1;
        if (v35 != 0) v37 |= 2;
        if (v33 != 0) v37 |= 4;
        if (v34 != 0) v37 |= 8;
        sCommandPointer4[4] = v37;
        sCommandPointer4[5] = 0x10149;
        sCommandPointer = &sCommandPointer4[6];
        nw::gfx::ResMaterialData* fragmentLightingTable = material->mFragmentLightingTable;
        nw::gfx::ResFragmentLightingTable* resFragmentLightingTable = (nw::gfx::ResFragmentLightingTable*)v15;
        s32 fragmentShaderOffset2 = fragmentLightingTable->mFragmentShaderOffset;
        s32 v38 = (s32)(fragmentShaderOffset2 != 0 ? (u8*)fragmentLightingTable + fragmentShaderOffset2 + 0x288 : (u8*)resFragmentLightingTable);
        s32 v39 = field<s32>(v38, 0x28);
        if (v39 != 0) resFragmentLightingTable = (nw::gfx::ResFragmentLightingTable*)(v39 + v38 + 0x28);
        nw::gfx::sendLightingLookupTables(resFragmentLighting, resFragmentLightingTable);
    }
    nw::gfx::ResMaterialData* textureCombiner = material->mTextureCombiner;
    s32 fragmentShaderOffset3 = textureCombiner->mFragmentShaderOffset;
    nw::gfx::sendTextureCombiners(fragmentShaderOffset3 != 0 ? (nw::gfx::ResFragmentShader*)((u8*)textureCombiner + fragmentShaderOffset3 + 0x288) : (nw::gfx::ResFragmentShader*)v15, &material->mMaterialColor->mColor, false);
    nw::gfx::ResMaterialData* alphaTest = material->mAlphaTest;
    s32 fragmentShaderOffset4 = alphaTest->mFragmentShaderOffset;
    if (fragmentShaderOffset4 != 0) v15 = (s32)((u8*)alphaTest + fragmentShaderOffset4 + 0x288);
    u32* sCommandPointer5 = sCommandPointer;
    copy<2>(sCommandPointer5, (void*)(v15 + 0xD4));
    sCommandPointer = &sCommandPointer5[2];
    s32 fragmentOperation = (s32)((u8*)material->mFragmentOperation + 0x118);
    s32 v45 = field<s32>(fragmentOperation, 0x0);
    s32 v46 = data_003F1475;
    s32 isDepthTest = (1 & ~v45) == 0 ? 1 : 0;
    s32 v48 = v46;
    s32 v49 = 0;
    if (v48 == v49) v46 = data_003F1477;
    if (v48 == v49) {
        v48 = v46;
        v49 = isDepthTest;
        if (v48 == v49) {
            v50 = 0;
            goto L162;
        }
    }
    v50 = 1;
L162:;
    data_003F1475 = v50;
    (u8&)data_003F1477 = isDepthTest;
    s32 isDepthWrite = (2 & ~v45) == 0 ? 1 : 0;
    s32 v52 = v50 != 0 || data_003F1479 != isDepthWrite ? 1 : 0;
    data_003F1475 = v52;
    (u8&)data_003F1479 = isDepthWrite;
    s32 v53 = fragmentOperation + 64;
    s32 v54 = 0;
    s32 v55 = data_003F147B << 8;
    u32* sCommandPointer6 = sCommandPointer;
    *sCommandPointer6 = data_003F147C << 8 | isDepthWrite << 0xC;
    sCommandPointer6[1] = 0x20107;
    sCommandPointer6[2] = v55;
    sCommandPointer6[3] = 0x20105;
    copy<2>(&sCommandPointer6[4], (void*)(fragmentOperation + 4));
    copy<2>(&sCommandPointer6[6], (void*)(fragmentOperation + 0xC));
    sCommandPointer = &sCommandPointer6[8];
    if (v53 != v54) {
        s32 v56 = data_003F1478;
        if ((field<s32>(fragmentOperation, 0x40) & 1) == 0) {
            v53 = v52;
            v54 = 0;
            if (v53 == v54) {
                v53 = v56;
                v54 = 0;
            }
            v57 = 0;
            if (v53 == v54) goto L195;
        } else {
            v53 = v52;
            v54 = 0;
            v57 = 1;
            if (v53 == v54) {
                v53 = v56;
                v54 = 1;
                if (v53 == v54) {
                    v56 = 0;
                    goto L195;
                }
            }
        }
        v56 = 1;
    L195:;
        data_003F1475 = v56;
        (u8&)data_003F1478 = v57;
        copy<2>(&sCommandPointer6[8], (void*)(fragmentOperation + 64));
        s32 v58 = field<s32>(fragmentOperation, 0x4C);
        sCommandPointer6[10] = field<s32>(fragmentOperation, 0x48);
        sCommandPointer6[11] = v58;
        sCommandPointer = &sCommandPointer6[12];
    }
    s32 v59 = (u8)field<s32>(fragmentOperation, 0x14);
    s32 v60 = data_003F1476;
    if (v59 == 0) {
        if (data_003F1475 == 0 && v60 == 0) goto L1B3;
    } else {
        v59 = 1;
        if (data_003F1475 == 0 && v60 == 1) {
            v60 = 0;
            goto L1B3;
        }
    }
    v60 = 1;
L1B3:;
    data_003F1475 = v60;
    (u8&)data_003F1476 = v59;
    u32* p3 = nw::gfx::copyCommands6(sCommandPointer, (u32*)(fragmentOperation + 0x28));
    sCommandPointer = p3;
    s32 blendMode = field<s32>(fragmentOperation, 0x28) & 3;
    data_003F1474 = blendMode;
    data_003F1475 = 0;
    data_003F149C = 0;
    data_003F14A4 = 0;
    if (blendMode != 0) {
        data_003F149C = 0xF;
        data_003F14A4 = 0xF;
    } else {
        s32 v63 = data_003F147C;
        if (v63 != 0) {
            if ((u8&)data_003F1476 != 0 || v63 != 0xF) data_003F149C = 0xF;
            data_003F14A4 = 0xF;
        }
    }
    data_003F14A8 = 0;
    data_003F14AC = 0;
    if (blendMode == 1) {
        v64 = 3;
    } else {
        if (blendMode != 0) goto L1FE;
        if ((u8&)data_003F1477 != 0) {
            if ((u8&)data_003F1479 == 0) {
                if (data_003F147C != 0) data_003F14A8 = 2;
            } else {
                data_003F14A8 = 2;
                data_003F14AC = 2;
            }
        }
        if ((u8&)data_003F1478 == 0) goto L1FE;
        if (data_003F147B != 0) {
            data_003F14A8 |= 1;
            data_003F14AC |= 1;
            goto L1FE;
        }
        if (data_003F147C == 0) goto L1FE;
        v64 = data_003F14A8 | 1;
    }
    data_003F14A8 = v64;
L1FE:;
    memcpy(p3, (void*)data_003F148C, 0x28);
    sCommandPointer = &sCommandPointer[10];
    nw::gfx::sendFrameBufferFlush();
}

void al::MaterialDrawGroup::draw()
{
    s32 lastModel[2];
    nw::gfx::ResMeshNodeVisibility* meshVisibility;
    al::ActorMaterialCtrl* materialCtrl;
    s32 updateFlags;
    if (mEntryNum > 0) {
        mCommandListCache->use();
        nw::gfx::sendMaterialFog(mMaterial, false);
        field<s32>(lastModel, 0x0) = 0;
        s32 v5 = 0;
        s32 isLightColorSent = 0;
        for (s32 entryIndex = 0; mEntryNum > entryIndex; entryIndex++) {
            al::MaterialDrawEntry* entry = mEntries[entryIndex];
            al::ActorLightCtrl* changedLightCtrl = entry->mChangedLightCtrl;
            nw::gfx::Material* materialsBegin = entry->mModel->mMaterialsBegin[entry->mMesh->mMaterialIndex];
            if (!changedLightCtrl) {
                if (v5 == 0) {
                    nw::gfx::sendMaterialColorsWithLight(materialsBegin);
                    v5 = 1;
                    isLightColorSent = 0;
                }
            } else {
                changedLightCtrl->setAndSendLight();
                if (changedLightCtrl->mLightType == cActorLightType_Terrain) {
                    isLightColorSent = 0;
                } else {
                    nw::gfx::sendLightConstantColor(materialsBegin);
                    isLightColorSent = 1;
                }
                nw::gfx::sendMaterialColorsWithLight(materialsBegin);
                v5 = 1;
            }
            nw::gfx::Model* model = entry->mModel;
            nw::gfx::ResMesh* mesh = entry->mMesh;
            s16 meshVisibilityIndex = mesh->mMeshVisibilityIndex;
            if (meshVisibilityIndex >= 0) {
                nw::gfx::ResMeshNodeVisibility* meshVisibilities = model->mMeshNodeVisibilitiesBegin;
                if (meshVisibilities != model->mMeshNodeVisibilitiesEnd) {
                    meshVisibility = &meshVisibilities[meshVisibilityIndex];
                } else {
                    nw::gfx::ResTransformNode* resource = model->mResource;
                    s32 visibilitiesOffset = field<s32>(resource, 0xD0);
                    meshVisibility = visibilitiesOffset != 0 ? (nw::gfx::ResMeshNodeVisibility*)((u8*)resource + visibilitiesOffset + 0xD0) : NULL;
                    if (meshVisibility) {
                        nw::gfx::ResMeshNodeVisibility* resMeshNodeVisibility2 = &meshVisibility[meshVisibilityIndex * 2];
                        s32 v17 = field<s32>(resMeshNodeVisibility2, 0x28);
                        meshVisibility = v17 == 0 ? NULL : (nw::gfx::ResMeshNodeVisibility*)((u8*)resMeshNodeVisibility2 + v17 + 0x28);
                    }
                }
                if (!meshVisibility->mIsVisible || !mesh->mIsVisible) goto L56;
            } else if (!mesh->mIsVisible) {
                goto L56;
            }
            materialCtrl = entry->mMaterialCtrl;
            if (materialCtrl) materialCtrl->update();
            if ((mUpdateFlags & 1) != 0) {
                nw::gfx::RenderContext* renderContext = mRenderContext;
                nw::gfx::sendMaterialTextureCoordinators(renderContext->mSceneEnvironment.mCamera, renderContext->mShaderContext, materialsBegin);
            }
            if ((mUpdateFlags & 2) != 0) nw::gfx::sendMaterialTextures(materialsBegin);
            updateFlags = mUpdateFlags;
            if ((updateFlags & 16) != 0) nw::gfx::sendMaterialColors(materialsBegin, mAnimFlags | updateFlags, isLightColorSent);
            nw::gfx::drawMesh(entry->mMesh, entry->mModel, mRenderContext->mShaderContext, (nw::gfx::Model**)lastModel, false);
        L56:;
        }
    }
}

void al::ExecutorActorModelDraw::draw()
{
    if (mResModel->mIsVisible && (*mGroups)->mEntryNum > 0) {
        s32* lightTypePtr = mLightTypePtr;
        if (lightTypePtr) al::sendActorLightByType(*(ActorLightType*)lightTypePtr);
        for (s32 i = 0; mGroupNum > i; i++) {
            mGroups[i]->draw();
        }
    }
}

bool al::ActorLightCtrl::isSameLight(al::ActorLightCtrl* other)
{
    return !mPreviousLight && mAreaLight == other->mAreaLight ? 1 : 0;
}

bool al::ActorMaterialCtrl::isExistCtrl()
{
    return field<s32>(this, 0x0) != 0 ? 1 : 0;
}

void al::ActorMaterialCtrl::update()
{
    s32 v = field<s32>(this, 0x0);
    vcall<void>(v, 0x0);
}
