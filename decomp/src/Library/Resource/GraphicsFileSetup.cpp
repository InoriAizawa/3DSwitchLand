#include "Library/Resource/GraphicsFileSetup.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MatrixMake.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nw/MaterialCleanup.hpp"
#include "Library/Nw/MaterialSetup.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/Matrix33f.hpp"
#include "Library/Sead/VectorConstruct.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern f32 data_003A2D40;
extern f32 data_003A2D44;
extern f32 data_003A2D48;
extern f32 data_003A2D4C;
extern s32 data_003DAED0;
extern s32 data_003DAEF8;
extern s32 data_003DAF28;

// The farthest corner of a box around the boxes of all meshes.
f32 al::calcModelBoundingRadius(al::LiveActor* actor)
{
    s32 b1d8[24];
    s32 b178[24];
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    s32 bb8[37];
    sead::Vector3f* r5;
    field<s32>(bb8, 0x90) = (s32)actor->mModelKeeper->mModelCtr;
    s32 i = 0;
    f32 x = 3.40282347e38f;
    f32 x2 = -3.40282347e38f;
    f32 x3 = 0.0f;
    s32 v = field<s32>(field<s32>(bb8, 0x90), 0xC);
    f32 x4 = x;
    f32 x5 = x;
    field<s32>(bb8, 0x44) = v;
    s32 v2 = field<s32>(v, 0xC4);
    f32 x6 = x2;
    f32 x7 = x2;
    field<s32>(bb8, 0x3C) = v2;
    if (v2 > 0) {
        do {
            s32 v3 = field<s32>(bb8, 0x44);
            al::ModelCtr* modelCtr = (al::ModelCtr*)field<s32>(bb8, 0x90);
            s32 v4 = field<s32>(v3, 0xC8);
            s32 v5 = v4 != 0 ? v3 + v4 + 0xC8 : 0;
            s32 v6 = field<s32>(v5, i * 4);
            s32 v7 = v5 + (i << 2);
            if (v6 != 0) v6 += v7;
            s32 v8 = v6;
            s32 v9 = field<s32>(v6, 0x1C);
            s32 v10 = v6 + 0x1C;
            if (v9 != 0) v9 += v10;
            makeMatrix(&matrix, (sead::Matrix33f*)(v9 + 16), (sead::Vector3f*)(v9 + 4));
            s32 v12 = field<s32>(v8, 0x30);
            if (v12 != 0) r5 = (sead::Vector3f*)(v12 + v8 + 0x30);
            s32 v13 = field<s32>(v8, 0x2C);
            if (v12 == 0) r5 = NULL;
            sead::Matrix34f* baseMtxPtr = modelCtr->getBaseMtxPtr();
            if ((u32)((s32)((u8*)r5 + v13 * 4) - (s32)r5 - 4) < 4) {
                s32 x12 = bits(r5->x);
                s32 v14 = (s32)(x12 != 0 ? (u8*)r5 + x12 : NULL);
                if (field<s32>(v14, 0x0) == 1) {
                    s32 v15 = field<s32>(v14, 0x4);
                    nw::gfx::Model* gfxModel = modelCtr->mGfxModel;
                    if (v15 != 0) v15 = v15 + v14 + 4;
                    s32 v16 = field<s32>(v15, 0x0);
                    if (gfxModel) {
                        nw::ut::internal::RuntimeTypeInfo* parent = gfxModel->getRuntimeTypeInfo();
                        do {
                            if (parent == &sSkeletalModelTypeInfo) goto L4F;
                            parent = parent->mParent;
                        } while (parent);
                    }
                    gfxModel = NULL;
                L4F:;
                    s32 v17 = 0;
                    s32 v18 = field<s32>(gfxModel, 0x220);
                    s32 v19 = vcall<s32>(v18, 0x20);
                    if (v16 >= 0) {
                        s32 v21 = field<s32>(v19, 0x4);
                        s32 v22 = (s32)(((s64)0x2AAAAAAB * (field<s32>(v19, 0x8) - v21)) >> 32);
                        if ((v22 >> 3) - (v22 >> 0x1F) > v16) v17 = v21 + v16 * 0x30;
                    }
                    baseMtxPtr = (sead::Matrix34f*)v17;
                }
            }
            al::multMtx(&matrix2, *baseMtxPtr, matrix);
            invertMatrix((sead::Matrix34f*)bb8, ((al::ModelCtr*)field<s32>(bb8, 0x90))->getBaseMtxPtr());
            al::multMtx(&matrix2, *(sead::Matrix34f*)bb8, matrix2);
            constructArray(b1d8, (void*)&constructVector3f, 0xC, 8);
            s32 v27 = field<s32>(v8, 0x1C);
            f32 x33 = x3;
            if (v27 != 0) v27 = v27 + v8 + 0x1C;
            f32 x34 = field<f32>(v27, 0x34) * 0.5f;
            f32 x35 = field<f32>(v27, 0x38) * 0.5f;
            f32 x36 = field<f32>(v27, 0x3C) * 0.5f;
            s32 j = 0;
            field<f32>(b1d8, 0x0) = x33 - x34;
            field<f32>(b1d8, 0x4) = x33 - x35;
            field<f32>(b1d8, 0x8) = x33 - x36;
            field<f32>(b1d8, 0xC) = x33 + x34;
            field<f32>(b1d8, 0x10) = x33 - x35;
            field<f32>(b1d8, 0x14) = x33 - x36;
            field<f32>(b1d8, 0x18) = x33 + x34;
            field<f32>(b1d8, 0x1C) = x33 - x35;
            field<f32>(b1d8, 0x20) = x33 + x36;
            field<f32>(b1d8, 0x24) = x33 - x34;
            field<f32>(b1d8, 0x28) = x33 - x35;
            field<f32>(b1d8, 0x2C) = x33 + x36;
            field<f32>(b1d8, 0x30) = x33 - x34;
            field<f32>(b1d8, 0x34) = x33 + x35;
            field<f32>(b1d8, 0x38) = x33 - x36;
            field<f32>(b1d8, 0x44) = x33 - x36;
            field<f32>(b1d8, 0x3C) = x33 + x34;
            field<f32>(b1d8, 0x40) = x33 + x35;
            field<f32>(b1d8, 0x50) = x33 + x36;
            field<f32>(b1d8, 0x54) = x33 - x34;
            field<f32>(b1d8, 0x48) = x33 + x34;
            field<f32>(b1d8, 0x4C) = x33 + x35;
            field<f32>(b1d8, 0x58) = x33 + x35;
            field<f32>(b1d8, 0x5C) = x33 + x36;
            do {
                r5 = (sead::Vector3f*)((s32)b1d8 + j * 0xC);
                transformVector(r5, &matrix2, r5);
                f32 x41 = r5->x;
                j++;
                f32 y = r5->y;
                if (x > x41) x = x41;
                f32 z = r5->z;
                if (x4 > y) x4 = y;
                f32 x42 = x2;
                if (x5 > z) x5 = z;
                f32 x43 = x6;
                if (!(x42 > x41)) x2 = x41;
                f32 x44 = x7;
                if (!(x43 > y)) x6 = y;
                if (!(x44 > z)) x7 = z;
            } while (j < 8);
            i++;
        } while (i < field<s32>(bb8, 0x3C));
    }
    constructArray(b178, (void*)&constructVector3f, 0xC, 8);
    field<f32>(b178, 0x8) = x5;
    field<f32>(b178, 0xC) = x2;
    field<f32>(b178, 0x0) = x;
    field<f32>(b178, 0x4) = x4;
    f32 x49 = x3;
    field<f32>(b178, 0x10) = x4;
    field<f32>(b178, 0x14) = x5;
    field<f32>(b178, 0x18) = x2;
    field<f32>(b178, 0x1C) = x4;
    field<f32>(b178, 0x20) = x7;
    field<f32>(b178, 0x2C) = x7;
    field<f32>(b178, 0x24) = x;
    field<f32>(b178, 0x28) = x4;
    s32 k = 0;
    field<f32>(b178, 0x30) = x;
    field<f32>(b178, 0x34) = x6;
    field<f32>(b178, 0x38) = x5;
    field<f32>(b178, 0x3C) = x2;
    field<f32>(b178, 0x40) = x6;
    field<f32>(b178, 0x44) = x5;
    field<f32>(b178, 0x48) = x2;
    field<f32>(b178, 0x4C) = x6;
    field<f32>(b178, 0x50) = x7;
    field<f32>(b178, 0x54) = x;
    field<f32>(b178, 0x58) = x6;
    field<f32>(b178, 0x5C) = x7;
    do {
        s32 v29 = (s32)b178 + k * 0xC;
        k++;
        f32 x50 = field<f32>(v29, 0x0) - x49;
        f32 x51 = field<f32>(v29, 0x4) - x49;
        f32 x52 = field<f32>(v29, 0x8) - x49;
        f32 x53 = __builtin_sqrtf(x50 * x50 + x51 * x51 + x52 * x52);
        if (x3 < x53) x3 = x53;
    } while (k < 8);
    return x3;
}

// Sends the textures and meshes to the memory area, and gives materials without a shader the one called "FastShader".
s32 al::setupGraphicsFile(const char* name, nw::gfx::ResGraphicsFile* file, al::LayoutAllocator* allocator, u32 memoryArea, nw::gfx::ResGraphicsFile* shaderFile)
{
    s32 b50;
    nw::gfx::ResPrimitive* b4c;
    s32 b48[5];
    s32 r10;
    nw::ut::ResDictionary** r5;
    s32 v67;
    s32 v69;
    s32 v72;
    nw::gfx::ResGraphicsFileData* data = file->mData;
    s32 texturesOffset = data->mTexturesOffset;
    s32* p = &data->mTexturesOffset;
    if (texturesOffset != 0) p = (s32*)((u8*)p + texturesOffset);
    nw::gfx::ResGraphicsFileData* data2 = file->mData;
    if (texturesOffset == 0) p = NULL;
    if (p) p = &p[7];
    s32* p2 = &p[data2->mTextureNum * 4];
    nw::gfx::ResGraphicsFileData* data3 = file->mData;
    s32 texturesOffset2 = data3->mTexturesOffset;
    s32 v = (s32)(texturesOffset2 != 0 ? (u8*)data3 + texturesOffset2 + 0x28 : NULL);
    if (v != 0) v += 0x1C;
    while ((u32)v != (u32)(s32)p2) {
        s32 v2 = field<s32>(v, 0xC);
        s32 v3 = v + 0xC;
        v += 16;
        s32 v4 = v2 != 0 ? v3 + v2 : 0;
        s32 v5 = field<s32>(v4, 0x0);
        if (v5 == 0x20000009 || v5 - 16 == 0x20000001) field<s32>(v4, 0x30) = memoryArea | 0x2000000;
    }
    nw::gfx::ResGraphicsFileData* data4 = file->mData;
    s32 modelsOffset = data4->mModelsOffset;
    s32* p3 = &data4->mModelsOffset;
    if (modelsOffset != 0) p3 = (s32*)((u8*)p3 + modelsOffset);
    nw::gfx::ResGraphicsFileData* data5 = file->mData;
    if (modelsOffset == 0) p3 = NULL;
    if (p3) p3 = &p3[7];
    b50 = (s32)&p3[data5->mModelNum * 4];
    nw::gfx::ResGraphicsFileData* data6 = file->mData;
    s32 modelsOffset2 = data6->mModelsOffset;
    s32 v6 = (s32)(modelsOffset2 != 0 ? (u8*)data6 + modelsOffset2 + 0x20 : NULL);
    if (v6 != 0) r10 = v6 + 0x1C;
    s32 v7 = b50;
    if (v6 == 0) r10 = 0;
    if (r10 != v7) {
        do {
            s32 v8 = field<s32>(r10, 0xC);
            s32 v9 = v8 != 0 ? r10 + v8 + 0xC : 0;
            s32 v10 = field<s32>(v9, 0xC8);
            s32 v11 = (v10 != 0 ? v9 + v10 + 0xC8 : 0) + (field<s32>(v9, 0xC4) << 2);
            s32 v12 = field<s32>(r10, 0xC);
            s32 v13 = v12 != 0 ? r10 + v12 + 0xC : 0;
            s32 v14 = field<s32>(v13, 0xC8);
            s32 v15 = v14 != 0 ? v14 + v13 + 0xC8 : 0;
            while (v15 != v11) {
                s32 v16 = field<s32>(v15, 0x0);
                s32 v17 = v16 != 0 ? v16 + v15 : 0;
                s32 v18 = field<s32>(v17, 0x30);
                r5 = (nw::ut::ResDictionary**)((v18 != 0 ? v17 + v18 + 0x30 : 0) + (field<s32>(v17, 0x2C) << 2));
                s32 v19 = field<s32>(v15, 0x0);
                s32 v20 = v19 != 0 ? v19 + v15 : 0;
                s32 v21 = field<s32>(v20, 0x30);
                s32 v22 = v21 != 0 ? v21 + v20 + 0x30 : 0;
                while ((u32)v22 != (u32)(s32)r5) {
                    s32 v23 = field<s32>(v22, 0x0);
                    s32 v24 = v23 != 0 ? v23 + v22 : 0;
                    s32 v25 = field<s32>(v24, 0x10);
                    s32 v26 = (v25 != 0 ? v24 + v25 + 16 : 0) + (field<s32>(v24, 0xC) << 2);
                    s32 v27 = field<s32>(v22, 0x0);
                    s32 v28 = v27 != 0 ? v27 + v22 : 0;
                    s32 v29 = field<s32>(v28, 0x10);
                    s32 v30 = v29 != 0 ? v29 + v28 + 16 : 0;
                    while (v30 != v26) {
                        s32 v31 = field<s32>(v30, 0x0);
                        s32 v32 = v31 != 0 ? v31 + v30 : 0;
                        s32 v33 = field<s32>(v32, 0x4);
                        s32 v34 = (v33 != 0 ? v32 + v33 + 4 : 0) + (field<s32>(v32, 0x0) << 2);
                        s32 v35 = field<s32>(v30, 0x0);
                        s32 v36 = v35 != 0 ? v35 + v30 : 0;
                        s32 v37 = field<s32>(v36, 0x4);
                        s32 v38 = v37 != 0 ? v36 + v37 + 4 : 0;
                        while (v38 != v34) {
                            s32 v39 = field<s32>(v38, 0x0);
                            s32 v40 = v39 != 0 ? v39 + v38 : 0;
                            v38 += 4;
                            field<s32>(v40, 0x14) = memoryArea | 0x2000000;
                        }
                        v30 += 4;
                    }
                    v22 += 4;
                }
                v15 += 4;
            }
            r10 += 16;
        } while (r10 != b50);
    }
    nw::gfx::ResGraphicsFileData* data7 = file->mData;
    s32 modelsOffset3 = data7->mModelsOffset;
    s32* p4 = &data7->mModelsOffset;
    if (modelsOffset3 != 0) p4 = (s32*)((u8*)p4 + modelsOffset3);
    nw::gfx::ResGraphicsFileData* data8 = file->mData;
    if (modelsOffset3 == 0) p4 = NULL;
    if (p4) p4 = &p4[7];
    s32* p5 = &p4[data8->mModelNum * 4];
    nw::gfx::ResGraphicsFileData* data9 = file->mData;
    s32 modelsOffset4 = data9->mModelsOffset;
    s32 v41 = (s32)(modelsOffset4 != 0 ? (u8*)data9 + modelsOffset4 + 0x20 : NULL);
    s32 v42 = v41 != 0 ? v41 + 0x1C : 0;
    if ((u32)v42 != (u32)(s32)p5) {
        r5 = (nw::ut::ResDictionary**)0x10000001;
        do {
            s32 v43 = field<s32>(v42, 0xC);
            s32 v44 = v43 != 0 ? v42 + v43 + 0xC : 0;
            s32 v45 = field<s32>(v44, 0xC8);
            s32 v46 = (v45 != 0 ? v44 + v45 + 0xC8 : 0) + (field<s32>(v44, 0xC4) << 2);
            s32 v47 = field<s32>(v42, 0xC);
            s32 v48 = v47 != 0 ? v47 + v42 + 0xC : 0;
            s32 v49 = field<s32>(v48, 0xC8);
            s32 v50 = v49 != 0 ? v49 + v48 + 0xC8 : 0;
            while (v50 != v46) {
                s32 v51 = field<s32>(v50, 0x0);
                s32 v52 = v51 != 0 ? v51 + v50 : 0;
                if (v52 != 0 && ((s32)r5 & ~field<s32>(v52, 0x0)) != 0) v52 = 0;
                if (v52 != 0) {
                    s32 v53 = field<s32>(v52, 0x3C);
                    s32 v54 = v52 + 0x3C;
                    if (v53 != 0) v54 += v53;
                    s32 v55 = field<s32>(v52, 0x38);
                    if (v53 == 0) v54 = 0;
                    s32 v56 = v54 + (v55 << 2);
                    s32 v57 = field<s32>(v52, 0x3C);
                    s32 v58 = v57 != 0 ? v52 + v57 + 0x3C : 0;
                    while (v58 != v56) {
                        s32 v59 = field<s32>(v58, 0x0);
                        s32 v60 = v59 != 0 ? v59 + v58 : 0;
                        if (v60 != 0 && (field<s32>(v60, 0x0) & 0x40000000) == 0) v60 = 0;
                        v58 += 4;
                        if (v60 != 0) field<s32>(v60, 0x10) = memoryArea | 0x2000000;
                    }
                }
                v50 += 4;
            }
            v42 += 16;
        } while ((u32)v42 != (u32)(s32)p5);
    }
    sGraphics->lockDrawContext();
    if (shaderFile && file->mData->mModelNum > 0) {
        r5 = (nw::ut::ResDictionary**)&b50;
        nw::gfx::ResGraphicsFileData* data10 = shaderFile->mData;
        s32 shadersOffset = data10->mShadersOffset;
        s32 v63 = (s32)(shadersOffset != 0 ? (u8*)data10 + shadersOffset + 0x40 : NULL);
        b50 = v63;
        if (v63 != 0) {
            nw::ut::ResDictionaryNode* resDictionaryNode = nw::ut::findDictionaryNode(r5, "FastShader", strlen("FastShader"));
            if (resDictionaryNode) {
                s32 v66 = field<s32>(resDictionaryNode, 0xC);
                if (v66 != 0) {
                    v67 = (s32)((u8*)resDictionaryNode + v66 + 0xC);
                    goto L12A;
                }
            }
        }
        v67 = 0;
    L12A:;
        nw::gfx::ResGraphicsFileData* data11 = file->mData;
        if (data11->mModelNum > 0) {
            s32 modelsOffset5 = data11->mModelsOffset;
            s32 v68 = (s32)(modelsOffset5 != 0 ? (u8*)data11 + modelsOffset5 + 0x20 : NULL);
            if (v68 == 0) {
                v69 = 0;
            } else {
                v69 = field<s32>(v68, 0x28);
                if (v69 != 0) v69 = v69 + v68 + 0x28;
            }
            for (s32 i = 0; field<s32>(v69, 0xBC) > i; i++) {
                s32 v70 = field<s32>(v69, 0xC0);
                s32 v71 = v70 != 0 ? v69 + v70 + 0xC0 : 0;
                if (v71 == 0) {
                    v72 = 0;
                } else {
                    s32 v73 = v71 + (i << 4);
                    s32 v74 = field<s32>(v73, 0x28);
                    v72 = v74 != 0 ? v74 + v73 + 0x28 : 0;
                }
                s32 v75 = field<s32>(v72, 0x284);
                s32 v76 = v75 != 0 ? v72 + v75 + 0x284 : 0;
                if (v76 != 0) {
                    s32 v77 = v75 != 0 ? v75 + v72 + 0x284 : 0;
                    s32 v78 = field<s32>(v77, 0x1C);
                    s32 v79 = v78 != 0 ? v77 + v78 + 0x1C : 0;
                    if (v79 == 0) {
                        if (v67 != 0) {
                            field<s32>(v77, 0x1C) = v67 - (v77 + 0x1C);
                        } else {
                            field<s32>(v77, 0x1C) = 0;
                        }
                    }
                }
            }
        }
        file->setup((nw::os::IAllocator*)allocator, shaderFile->mData);
    }
    b50 = file->setup((nw::os::IAllocator*)allocator, file->mData);
    nw::gfx::ResGraphicsFileData* data12 = file->mData;
    if (data12->mModelNum > 0) {
        s32 modelsOffset6 = data12->mModelsOffset;
        s32* p6 = &data12->mModelsOffset;
        if (modelsOffset6 != 0) p6 = (s32*)((u8*)p6 + modelsOffset6);
        nw::gfx::ResGraphicsFileData* data13 = file->mData;
        if (modelsOffset6 == 0) p6 = NULL;
        if (p6) p6 = &p6[7];
        s32* p7 = &p6[data13->mModelNum * 4];
        nw::gfx::ResGraphicsFileData* data14 = file->mData;
        s32 modelsOffset7 = data14->mModelsOffset;
        s32 v83 = (s32)(modelsOffset7 != 0 ? (u8*)data14 + modelsOffset7 + 0x20 : NULL);
        s32 v84 = v83 != 0 ? v83 + 0x1C : 0;
        while ((u32)v84 != (u32)(s32)p7) {
            s32 v85 = field<s32>(v84, 0xC);
            s32 v86 = v85 != 0 ? v84 + v85 + 0xC : 0;
            s32 v87 = field<s32>(v86, 0xC0);
            s32 v88 = field<s32>(v86, 0xBC);
            s32 v89 = v87 != 0 ? v86 + v87 + 0xC0 : 0;
            if (v89 != 0) v89 += 0x1C;
            s32 v90 = v89 + (v88 << 4);
            s32 v91 = field<s32>(v84, 0xC);
            s32 v92 = v91 != 0 ? v84 + v91 + 0xC : 0;
            s32 v93 = field<s32>(v92, 0xC0);
            s32 v94 = v93 != 0 ? v92 + v93 + 0xC0 : 0;
            s32 v95 = v94 != 0 ? v94 + 0x1C : 0;
            while (v95 != v90) {
                s32 v96 = v95;
                s32 v97 = field<s32>(v95, 0xC);
                s32 v98 = v97 != 0 ? v97 + v95 + 0xC : 0;
                s32 v99 = field<s32>(v98, 0x284);
                r5 = v99 != 0 ? (nw::ut::ResDictionary**)(v98 + v99 + 0x284) : NULL;
                if (r5) {
                    f32 x13 = data_003A2D44;
                    f32 x14 = data_003A2D48;
                    f32 x15 = data_003A2D4C;
                    s32 v100 = field<s32>(v98, 0x168);
                    (f32&)b48[0] = data_003A2D40;
                    (f32&)b48[1] = x13;
                    (f32&)b48[2] = x14;
                    (f32&)b48[3] = x15;
                    r5 = (nw::ut::ResDictionary**)b48[v100];
                    field<s32>(v98, 0x28C) = (s32)r5;
                }
                v95 = v96 + 16;
            }
            v84 += 16;
        }
        nw::gfx::ResGraphicsFileData* data15 = file->mData;
        s32 j = 0;
        s32 modelsOffset8 = data15->mModelsOffset;
        s32 v101 = (s32)(modelsOffset8 != 0 ? (u8*)data15 + modelsOffset8 + 0x20 : NULL);
        if (v101 != 0) v101 += 0x1C;
        s32 v102 = field<s32>(v101, 0xC);
        s32 v103 = v102 != 0 ? v102 + v101 + 0xC : 0;
        if (field<s32>(v103, 0xB4) > 0) {
            do {
                s32 v104 = field<s32>(v103, 0xB8);
                s32 v105 = v104 != 0 ? v103 + v104 + 0xB8 : 0;
                s32 v106 = field<s32>(v105, j * 4);
                s32 v107 = v105 + (j << 2);
                if (v106 != 0) r5 = (nw::ut::ResDictionary**)(v106 + v107);
                s32 v108 = field<s32>(v103, 0xC8);
                if (v106 == 0) r5 = NULL;
                nw::ut::ResDictionary* r52 = r5[6];
                s32 v109 = v108 != 0 ? v103 + v108 + 0xC8 : 0;
                s32 v110 = field<s32>(v109, (s32)r52 * 4);
                s32 v111 = v110 != 0 ? v109 + ((s32)r52 << 2) + v110 : 0;
                s32 v112 = field<s32>(v111, 0x30);
                s32 v113 = v112 != 0 ? v112 + v111 + 0x30 : 0;
                s32 v114 = v113 + (field<s32>(v111, 0x2C) << 2);
                while (v113 != v114) {
                    s32 v115 = field<s32>(v113, 0x0);
                    s32 v116 = v115 != 0 ? v115 + v113 : 0;
                    s32 v117 = field<s32>(v116, 0x10);
                    s32 v118 = (v117 != 0 ? v116 + v117 + 16 : 0) + ((s32)r5[10] << 2);
                    s32 v119 = field<s32>(v118, 0x0);
                    s32 v120 = v119 != 0 ? v118 + v119 : 0;
                    b4c = (nw::gfx::ResPrimitive*)v120;
                    if ((field<s32>(v120, 0x10) & 1) == 0) nw::gfx::writePrimitiveCommands(&b4c, false);
                    v113 += 4;
                }
                j++;
            } while (field<s32>(v103, 0xB4) > j);
        }
    }
    sGraphics->unlockDrawContext();
    return b50;
}

// The model's first two materials become black with an alpha of 0.3.
void al::initShadowVolumeMaterial(al::ModelKeeper* modelKeeper)
{
    nw::gfx::ResMaterial resFront;
    nw::gfx::ResMaterial resBack;
    S_0025C74C_C* resModel = modelKeeper->mModelCtr->unkC;
    s32 v = field<s32>(resModel, 0xC0);
    s32 frontMaterial = (s32)(v != 0 ? (u8*)resModel + v + 0xC0 : NULL);
    if (frontMaterial != 0) {
        s32 v3 = field<s32>(frontMaterial, 0x28);
        frontMaterial = v3 == 0 ? 0 : frontMaterial + v3 + 0x28;
    }
    resFront.mData = (nw::gfx::ResMaterialData*)frontMaterial;
    s32 backMaterial = (s32)(v != 0 ? (u8*)resModel + v + 0xC0 : NULL);
    if (backMaterial != 0) {
        s32 v5 = field<s32>(backMaterial, 0x38);
        backMaterial = v5 == 0 ? 0 : backMaterial + v5 + 0x38;
    }
    resBack.mData = (nw::gfx::ResMaterialData*)backMaterial;
    al::initShadowVolumeMaterialFront(&resFront);
    al::initShadowVolumeMaterialBack(&resBack);
    s32 i = 0;
    S_0025C74C_C* resModel2 = modelKeeper->mModelCtr->unkC;
    s32 materialNum = field<s32>(resModel2, 0xBC);
    if (materialNum > 0) {
        do {
            s32 v11 = field<s32>(resModel2, 0xC0);
            s32 material = (s32)(v11 != 0 ? (u8*)resModel2 + v11 + 0xC0 : NULL);
            if (material != 0) {
                s32 v13 = material + (i << 4);
                s32 v14 = field<s32>(v13, 0x28);
                material = v14 == 0 ? 0 : v13 + v14 + 0x28;
            }
            i++;
            field<s32>(material, 0x18) |= 16;
            field<s32>(material, 0x29C) = 0;
        } while (i < materialNum);
    }
}

void al::initShadowVolumeMaterialBack(nw::gfx::ResMaterial* material)
{
    nw::gfx::ResBlendOperationData* b10;
    s32 v = (s32)((u8*)material->mData + 0x104);
    nw::gfx::ResMaterialData* data = material->mData;
    b10 = (nw::gfx::ResBlendOperationData*)((u8*)data + 0x12C);
    field<s32>(v, 0x4) = 0;
    field<s32>(v, 0xC) = field<s32>(v, 0xC) & ~3 | data_003DAED0 & 3;
    field<s32>(data, 0x118) = 1;
    field<s32>(data, 0x11C) = field<s32>(data, 0x11C) & ~0x70 | 0x61;
    field<s32>(data, 0x124) = field<s32>(data, 0x124) & ~0x3000000 | (u32)(data_003DAEF8 << 0x1E) >> 6;
    field<s32>(data, 0x158) = field<s32>(data, 0x158) & ~0x70 | 0x11;
    field<s32>(data, 0x160) = field<s32>(data, 0x160) & (-0x778) | 0x400;
    s32 v2 = (s32)b10;
    field<s32>(v2, 0x0) = 3;
    field<s32>(v2, 0x14) = field<s32>(v2, 0x14) & ~0x100 | (u32)(data_003DAF28 << 0x1F) >> 0x17;
    s32 v3 = (s32)b10;
    field<s32>(v3, 0x20) = field<s32>(v3, 0x20) & ~0xF | 6;
    nw::gfx::setBlendColor(&b10, 0.0f, 0.0f, 0.0f, 0.3f);
    s32 v6 = (s32)b10;
    field<s32>(v6, 0x1C) &= ~0xF0000;
    field<s32>(b10, 0x1C) = field<s32>(b10, 0x1C) & ~0xF00007 | 0x100000;
    s32 v7 = (s32)b10;
    field<s32>(v7, 0x1C) &= ~0xF000000;
    field<s32>(b10, 0x1C) = field<s32>(b10, 0x1C) & 0xFFFF8FF | 0x10000000;
    material->mData->mRasterizationHash = 0;
    material->mData->mFragmentOperationHash = 0;
}

void al::initShadowVolumeMaterialFront(nw::gfx::ResMaterial* material)
{
    nw::gfx::ResBlendOperationData* b10;
    s32 v = (s32)((u8*)material->mData + 0x104);
    nw::gfx::ResMaterialData* data = material->mData;
    b10 = (nw::gfx::ResBlendOperationData*)((u8*)data + 0x12C);
    field<s32>(v, 0x4) = 0;
    field<s32>(v, 0xC) = field<s32>(v, 0xC) & ~3 | data_003DAED0 & 3;
    field<s32>(data, 0x118) = 1;
    field<s32>(data, 0x11C) = field<s32>(data, 0x11C) & ~0x70 | 0x61;
    field<s32>(data, 0x124) = field<s32>(data, 0x124) & ~0x3000000 | (u32)(data_003DAEF8 << 0x1E) >> 6;
    field<s32>(data, 0x158) = field<s32>(data, 0x158) & ~0x70 | 0x11;
    field<s32>(data, 0x160) = field<s32>(data, 0x160) & (-0x778) | 0x300;
    s32 v2 = (s32)b10;
    field<s32>(v2, 0x0) = 3;
    field<s32>(v2, 0x14) = field<s32>(v2, 0x14) & ~0x100 | (u32)(data_003DAF28 << 0x1F) >> 0x17;
    s32 v3 = (s32)b10;
    field<s32>(v3, 0x20) = field<s32>(v3, 0x20) & ~0xF | 6;
    nw::gfx::setBlendColor(&b10, 0.0f, 0.0f, 0.0f, 0.3f);
    s32 v6 = (s32)b10;
    field<s32>(v6, 0x1C) &= ~0xF0000;
    field<s32>(b10, 0x1C) = field<s32>(b10, 0x1C) & ~0xF00007 | 0x100000;
    s32 v7 = (s32)b10;
    field<s32>(v7, 0x1C) &= ~0xF000000;
    field<s32>(b10, 0x1C) = field<s32>(b10, 0x1C) & 0xFFFF8FF | 0x10000000;
    material->mData->mRasterizationHash = 0;
    material->mData->mFragmentOperationHash = 0;
}
