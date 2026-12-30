#include "Library/Cfl/CflShape.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflHiddenDatabaseWrite.hpp"
#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflResourceKind.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/CflTextureFormat.hpp"
#include "Library/Cfl/Coordinate.hpp"
#include "Library/Cfl/HiddenEntry.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Cfl/VertexAttribute.hpp"
#include "Library/Clipping/ClippingDirector.hpp"
#include "Library/Clipping/ClippingFarClipFlag.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/ExpHeap.hpp"
#include "Library/Nn/FndExpHeap.hpp"
#include "Library/Nn/FsFindArchive.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/TextureCollection.hpp"
#include "Library/Nn/TextureNodeType.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Library/Resource/ByamlStringTableIter.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/CalendarTime.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/SeadDirectoryEntry.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern u8 cCflHwWrapModes[3];
extern s32 cCflAttributeSizes[3];
extern s32 cCflDrawBeginCommand[22];
extern s32 cCflDefaultAttribute[4];
extern s32 cCflDrawEndCommand[14];
extern u8 data_003A81C4[];
extern s32 cCflFixedAttributeCommand[6];
extern sead::Vector3f cCflDefaultHeadVector;
extern s32 cCflShapeAttributeSizes[3];
extern u8 cCflTextureHwFormats[14];
extern s32 cCflTextureEnableCommand[6];
extern s32 cCflDrawIndexedCommands[24];
extern s32 cCflDrawShapeCommands[48];
extern bool sIsCommandListSaving;
extern s32 sCommandListSaveOffset;
extern s32 sCommandListSaveRequest;

void al::invalidateClipping(al::LiveActor* actor)
{
    if (actor->mFlags.mIsClipped) actor->endClipped();
    if (actor->mFlags.mIsInvalidClipping) return;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mClippingDirector->mActorHolder->invalidateClipping(actor);
}

bool al::isNerve(al::LiveActor* actor, al::Nerve* nerve)
{
    s32 v;
    if ((u32)actor->getNerveKeeper()->getCurrentNerve() == (u32)(s32)nerve) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

void nn::fnd::ExpHeap::initialize(s32 address, s32 size, s32 options)
{
    if (!nn::fnd::createExpHeap(&mHead, address, size, (u16)options)) nn::dbg::breakAsPanic();
    mAllocCount = 0;
}

void cfl::readFileAsync(cfl::FileAccessor* file, void* buffer, s32 size, s32 position, s32 callback)
{
    if (cfl::isInitialized()) {
        cfl::getManager()->mIsBusy = true;
        cfl::getManager()->mResult = cCflResult_Busy;
    }
    file->mState = 0;
    file->mCallback = callback;
    file->mBuffer = buffer;
    file->mBufferSize = size;
    file->mPosition = position;
    file->unk10 = 0;
    file->mStep = (s32)&cfl::stepReadFile;
    cfl::stepReadFile(file);
}

void cfl::closeFileAsync(cfl::FileAccessor* file, s32 callback)
{
    file->mCallback = callback;
    file->mState = 0;
    file->mPosition = 0;
    file->mBuffer = NULL;
    file->mBufferSize = 0;
    file->unk10 = 0;
    file->mStep = (s32)&cfl::stepCloseFile;
    cfl::stepCloseFile(file);
}

void cfl::initShape(cfl::CharModelWork* work, CflResourceKind kind, s32 index, sead::Vector3f* offset, f32 scaleX, f32 scaleY, bool isFlip, u8* maskUsage)
{
    void* b88[3];
    s32 attributeOffsets[3];
    s32 attributeData[3];
    s32 attributeSizes[3];
    s32 b58[9];
    f32 x2;
    f32 x3;
    f32 x5;
    void* resource;
    f32 x4;
    f32 x6;
    f32 x7;
    s32 cellIndex;
    s32 column;
    s32 v = index;
    field<f32>(b58, 0x1C) = scaleX;
    field<f32>(b58, 0x20) = scaleY;
    cfl::Shape* shape = &work->mShapes[kind];
    s32 resourceSize = cfl::readResource(NULL, kind, index);
    if (resourceSize <= 0) {
        resource = NULL;
    } else {
        void* p2 = cfl::allocate(resourceSize, 32);
        resource = p2;
        cfl::readResource(p2, kind, v);
    }
    field<s32>(b58, 0x10) = (s32)resource;
    if (!resource) {
        shape->mPrimitiveNum = 0;
        return;
    }
    void* data = resource;
    if (kind == cCflResourceKind_FacelineShape) {
        void* p4 = data;
        s32 i = 0;
        do {
            void* p5 = p4;
            s32 v7 = (s32)((u8*)work + i * 4 + 0x4E4);
            field<u8>(b58, 0x8) = field<u8>(p4, 0x0);
            i++;
            field<u8>(b58, 0x9) = field<u8>(p5, 0x1);
            p4 = (u8*)p4 + 0x4;
            field<u8>(b58, 0xA) = field<u8>(p5, 0x2);
            field<u8>(b58, 0xB) = field<u8>(p5, 0x3);
            field<f32>(v7, 0x0) = field<f32>(b58, 0x8);
        } while (i < 3);
        s32 v8 = (s32)((u8*)data + 0xC);
        s32 v9 = v8;
        s32 j = 0;
        do {
            s32 v10 = v9;
            s32 v11 = (s32)((u8*)work + j * 4 + 0x4F0);
            field<u8>(b58, 0x8) = field<u8>(v9, 0x0);
            j++;
            field<u8>(b58, 0x9) = field<u8>(v10, 0x1);
            v9 += 4;
            field<u8>(b58, 0xA) = field<u8>(v10, 0x2);
            field<u8>(b58, 0xB) = field<u8>(v10, 0x3);
            field<f32>(v11, 0x0) = field<f32>(b58, 0x8);
        } while (j < 3);
        s32 v12 = v8 + 0xC;
        s32 k = 0;
        do {
            s32 v13 = v12;
            s32 v14 = (s32)((u8*)work + k * 4 + 0x4FC);
            field<u8>(b58, 0x8) = field<u8>(v12, 0x0);
            k++;
            field<u8>(b58, 0x9) = field<u8>(v13, 0x1);
            v12 += 4;
            field<u8>(b58, 0xA) = field<u8>(v13, 0x2);
            field<u8>(b58, 0xB) = field<u8>(v13, 0x3);
            field<f32>(v14, 0x0) = field<f32>(b58, 0x8);
        } while (k < 3);
        data = (void*)(v8 + 0x18);
        work->mHatTranslate = work->mHairTranslate;
        work->mHeadFrontTranslate = *&cCflDefaultHeadVector;
        work->mHeadSideTranslate = *&cCflDefaultHeadVector;
        work->mHeadTopTranslate = *&cCflDefaultHeadVector;
        work->mHeadFrontRotate = *&cCflDefaultHeadVector;
        work->mHeadSideRotate = *&cCflDefaultHeadVector;
        work->mHeadTopRotate = *&cCflDefaultHeadVector;
    }
    if (kind == cCflResourceKind_HairShape) {
        void* p6 = data;
        s32 m = 0;
        do {
            void* p7 = p6;
            s32 v15 = (s32)((u8*)work + m * 4 + 0x514);
            field<u8>(b58, 0x8) = field<u8>(p6, 0x0);
            m++;
            field<u8>(b58, 0x9) = field<u8>(p7, 0x1);
            p6 = (u8*)p6 + 0x4;
            field<u8>(b58, 0xA) = field<u8>(p7, 0x2);
            field<u8>(b58, 0xB) = field<u8>(p7, 0x3);
            field<f32>(v15, 0x0) = field<f32>(b58, 0x8);
        } while (m < 0x12);
        data = (u8*)data + 0x48;
    }
    s32 vertexData = (s32)((u8*)data + 0x8);
    u16 indexInfo = field<u16>(data, 0x6);
    u16 positionNum = field<u16>(data, 0x0);
    u16 normalNum = field<u16>(data, 0x2);
    u16 texCoordNum = field<u16>(data, 0x4);
    field<s32>(b58, 0xC) = (u32)(indexInfo & 0x8000) >> 0xF;
    shape->mPrimitiveNum = indexInfo & ~0x8000;
    shape->mIndexType = field<s32>(b58, 0xC) == 0 ? 0x1401 : 0x1403;
    if ((indexInfo & ~0x8000) > 0) {
        s32 v21 = 8;
        if (kind != v21) v21 = 7;
        f32 scaleZ = (scaleX + scaleY) * 0.5f;
        if (kind == v21 && (work->mModelFlags & 8) != 0 && scaleZ > 1.1f) scaleZ = 1.1f;
        if (offset) {
            x2 = offset->x;
            x3 = offset->y;
            x5 = offset->z;
        }
        field<s32>(b58, 0x0) = positionNum;
        field<s32>(b58, 0x4) = normalNum;
        field<s32>(b58, 0x8) = texCoordNum;
        copy<3>(attributeSizes, (void*)cCflShapeAttributeSizes);
        attributeData[0] = 0;
        attributeData[1] = 0;
        attributeData[2] = 0;
        attributeOffsets[0] = 0;
        attributeOffsets[1] = 0;
        attributeOffsets[2] = 0;
        shape->mVertexType = 0x1402;
        shape->mVertexStride = 0;
        if (offset) {
            x4 = x2 * 256.0f;
            x6 = x3 * 256.0f;
            x7 = x5 * 256.0f;
        } else {
            x4 = 0.0f;
            x6 = 0.0f;
            x7 = 0.0f;
        }
        b88[2] = (void*)vertexData;
        if (field<s32>(b58, 0x0) >= 2) {
            s32 attributeSizes2 = attributeSizes[0];
            attributeOffsets[0] = 0;
            attributeData[0] = vertexData;
            shape->mVertexStride = attributeSizes2 << 1;
        }
        if (field<s32>(b58, 0x4) >= 2) {
            attributeData[1] = vertexData;
            s32 vertexStride = shape->mVertexStride;
            s32 attributeSizes3 = attributeSizes[1];
            attributeOffsets[1] = vertexStride;
            shape->mVertexStride = vertexStride + (attributeSizes3 << 1);
        }
        if (field<s32>(b58, 0x8) >= 2) {
            attributeData[2] = vertexData;
            s32 vertexStride2 = shape->mVertexStride;
            s32 attributeSizes4 = attributeSizes[2];
            attributeOffsets[2] = vertexStride2;
            shape->mVertexStride = vertexStride2 + (attributeSizes4 << 1);
        }
        s32 vertexNum = positionNum <= normalNum ? normalNum : positionNum;
        if (texCoordNum > vertexNum) vertexNum = texCoordNum;
        b88[1] = (void*)vertexNum;
        void* restData = (void*)(vertexNum * shape->mVertexStride + vertexData);
        s32 n = 0;
        if (field<s32>(b58, 0x0) == 1) {
            s32 attributeSizes5 = attributeSizes[0];
            attributeData[0] = (s32)restData;
            restData = (u8*)restData + attributeSizes5 * 2;
        }
        if (field<s32>(b58, 0x4) == 1) {
            s32 attributeSizes6 = attributeSizes[1];
            attributeData[1] = (s32)restData;
            restData = (u8*)restData + attributeSizes6 * 2;
        }
        s32 attributeSizes7 = field<s32>(b58, 0x8);
        s32 v23 = attributeSizes7;
        if (v23 == 1) {
            attributeSizes7 = attributeSizes[2];
            attributeData[2] = (s32)restData;
        }
        s32 attributeOffsets2 = attributeOffsets[0];
        if (v23 == 1) restData = (u8*)restData + attributeSizes7 * 2;
        s32 position = attributeData[0] + (attributeOffsets2 & ~1);
        if (positionNum > 0) {
            do {
                n++;
                if (isFlip) field<u16>(position, 0x0) = -field<u16>(position, 0x0);
                s32 v25 = (s16)toInt(x4 + (f32)field<s16>(position, 0x0) * scaleX);
                field<u16>(position, 0x0) = v25;
                s32 v26 = (s16)toInt(x6 + (f32)field<s16>(position, 0x2) * scaleY);
                field<u16>(position, 0x2) = v26;
                s32 v27 = (s16)toInt(x7 + (f32)field<s16>(position, 0x4) * scaleZ);
                field<u16>(position, 0x4) = v27;
                bool isFlipY = sCflCoordinate.mIsFlipY;
                if (sCflCoordinate.mIsFlipX) v25 = -v25;
                bool isFlipZ = sCflCoordinate.mIsFlipZ;
                if (isFlipY) v26 = -v26;
                s32 v28 = (s16)v25;
                u8 indexX = sCflCoordinate.mIndexX;
                s32 v29 = (s16)v26;
                if (isFlipZ) v27 = -v27;
                field<u16>(position, indexX * 2) = v28;
                field<u16>(position, sCflCoordinate.mIndexY * 2) = v29;
                field<u16>(position, sCflCoordinate.mIndexZ * 2) = v27;
                position = position + (shape->mVertexStride & ~1);
            } while (n < positionNum);
        }
        s32 normal = attributeData[1] + (attributeOffsets[1] & ~1);
        s32 normalIndex = 0;
        if (normalNum > 0) {
            do {
                normalIndex++;
                if (isFlip) field<u16>(normal, 0x0) = -field<u16>(normal, 0x0);
                s32 v32 = field<s16>(normal, 0x0);
                s32 v33 = normal + (sCflCoordinate.mIndexX << 1);
                if (sCflCoordinate.mIsFlipX) v32 = -v32;
                s32 v34 = (s16)v32;
                s32 v35 = field<s16>(normal, 0x2);
                if (sCflCoordinate.mIsFlipY) v35 = -v35;
                s32 v36 = (s16)v35;
                bool v37 = sCflCoordinate.mIsFlipZ;
                s32 v38 = field<s16>(normal, 0x4);
                field<u16>(v33, 0x0) = v34;
                u8 indexY = sCflCoordinate.mIndexY;
                if (v37) v38 = -v38;
                field<u16>(normal, indexY * 2) = v36;
                field<u16>(normal, sCflCoordinate.mIndexZ * 2) = v38;
                normal = normal + (shape->mVertexStride & ~1);
            } while (normalIndex < normalNum);
        }
        for (s32 v39 = 0; v39 < 3; v39++) {
            if (shape->mVertexType == 0x1406) attributeOffsets[v39] <<= 1;
            s32 attributeSizes8 = attributeSizes[v39];
            cfl::VertexAttribute* vertexAttribute = &shape->mAttributes[v39];
            s32 attributeOffsets3 = attributeOffsets[v39];
            s32 v40 = field<s32>(b58, v39 * 4);
            s32 attributeData2 = attributeData[v39];
            vertexAttribute->mSize = attributeSizes8;
            if (v40 >= 2) {
                vertexAttribute->mOffset = attributeOffsets3;
            } else {
                vertexAttribute->mOffset = -1;
                vertexAttribute->mValue.x = 0.0f;
                vertexAttribute->mValue.y = 0.0f;
                vertexAttribute->mValue.z = 0.0f;
                if (v40 == 1) {
                    s32 v41 = 0;
                    if (attributeSizes8 > 0) {
                        do {
                            v = (v & ~0xFF | field<u8>(attributeData2, 0x0)) & ~0xFF00 | field<u8>(attributeData2, 0x1) << 8 & 0xFF00;
                            s32 v42 = (s32)((u8*)vertexAttribute + v41 * 4);
                            v41++;
                            field<f32>(v42, 0x8) = (f32)(s16)v;
                            attributeData2 += 2;
                        } while (v41 < attributeSizes8);
                    }
                }
            }
        }
        shape->mVertexBuffer = 0;
        s32 vertexStride3 = shape->mVertexStride;
        if (vertexStride3 != 0) {
            if (shape->mVertexType == 0x1406) {
                shape->mVertexStride = vertexStride3 << 1;
                void* p9 = cfl::allocate((vertexStride3 << 1) * (s32)b88[1], 4);
                s32 v44 = (u32)(shape->mVertexStride * (s32)b88[1]) >> 2;
                s32 v45 = (s32)b88[2];
                if (v44 > 0) {
                    s32 v46 = v45 - 2;
                    s32 v47 = (s32)((u8*)p9 + -0x4);
                    if ((v44 & 1) != 0) {
                        s16 v48 = field<s16>(v46, 0x2);
                        v46 += 2;
                        v47 += 4;
                        field<f32>(v47, 0x0) = (f32)v48;
                    }
                    s16 v49 = field<s16>(v46, 0x2);
                    s32 v50 = v44 >> 1;
                    if (v50 != 0) {
                        do {
                            s16 v51 = field<s16>(v46, 0x4);
                            v46 += 4;
                            v50--;
                            field<f32>(v47, 0x4) = (f32)v49;
                            v49 = field<s16>(v46, 0x2);
                            v47 += 8;
                            field<f32>(v47, 0x0) = (f32)v51;
                        } while (v50 != 0);
                    }
                }
                b88[2] = p9;
            }
            s32 vertexBufferSize = shape->mVertexStride * (s32)b88[1];
            s32 memoryArea = work->mMemoryArea;
            shape->mVertexBuffer = (s32)&shape->mVertexBuffer;
            shape->mOwnsVertices = 1;
            shape->mVertexMemoryArea = memoryArea;
            nngxGetAllocator((void**)b88, NULL);
            void* p10 = (void*)((s32 (*)(s32, s32, s32, s32))b88[0])(memoryArea, 0x102, (s32)&shape->mVertexBuffer, vertexBufferSize);
            shape->mVertices = (s32)p10;
            void* p11 = b88[2];
            if (!p11) {
                if (memoryArea != 0x10000) goto L20B;
            } else {
                if (memoryArea != 0x10000) {
                    flushDataCache(b88[2], vertexBufferSize);
                    nngxAddVramDmaCommand(b88[2], (void*)shape->mVertices, vertexBufferSize);
                    goto L20B;
                }
                memcpy(p10, p11, vertexBufferSize);
            }
            flushDataCache((void*)shape->mVertices, vertexBufferSize);
        L20B:;
            if (work->mMemoryArea != 0x10000) {
                nngxSplitDrawCmdlist();
                glGetError();
                nngxRunCmdlist();
                nngxWaitCmdlistDone();
                nngxClearCmdlist();
                glGetError();
            }
            if (shape->mVertexType == 0x1406) cfl::deallocate(b88[2]);
        }
        s32 v77 = 0;
        s32 v78 = v77;
        if (shape->mPrimitiveNum > 0) {
            do {
                s32 primitive = (s32)((u8*)shape + v78 * 8);
                v78++;
                field<u16>(primitive, 0x6C) = field<u16>(restData, 0x0);
                u16 v80 = field<u16>(restData, 0x2);
                restData = (u8*)restData + 0x4;
                field<u16>(primitive, 0x6E) = v80;
                field<u16>(primitive, 0x70) = v77;
                v77 += (u16)v80;
            } while (shape->mPrimitiveNum > v78);
        }
        if (kind == cCflResourceKind_MaskShape && shape->mPrimitiveNum == 1 && maskUsage && (work->mModelFlags & 0x10000000) == 0) {
            b88[0] = (void*)shape->mPrimitives;
            u16 indexNum = shape->mPrimitives[0].mIndexNum;
            v77 = 0;
            s32 indexSize = field<s32>(b58, 0xC) == 0 ? 1 : 2;
            void* triangle = restData;
            void* keptTriangles = restData;
            s32 triangleIndex = v77;
            s32 triangleCells = (s32)((u8*)restData + indexNum * indexSize);
            s32 triangleSize = indexSize * 3;
            s32 triangleNum = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)indexNum)) >> 32) >> 1;
            if (triangleNum > 0) {
                do {
                    s32 v86 = triangleCells + (triangleIndex << 1);
                    u8 columnRange = field<u8>(v86, 0x0);
                    u8 rowRange = field<u8>(v86, 0x1);
                    s32 row = rowRange >> 4;
                    s32 rowEnd = (rowRange & 0xF) + 1;
                    if (row < rowEnd) {
                        s32 columnEnd = (columnRange & 0xF) + 1;
                        for (;;) {
                            cellIndex = (columnRange >> 4) + (row << 4);
                            column = columnRange >> 4;
                            if ((s32)(columnRange >> 4) < columnEnd) {
                                for (;;) {
                                    u8 maskUsage2 = maskUsage[cellIndex];
                                    cellIndex++;
                                    if (maskUsage2 != 0) break;
                                    column++;
                                    if (column >= columnEnd) goto L2A3;
                                }
                                if (keptTriangles != triangle) {
                                L26D:;
                                    memcpy(keptTriangles, triangle, triangleSize);
                                }
                                v77 += 3;
                                keptTriangles = (u8*)keptTriangles + triangleSize;
                                goto L274;
                            }
                        L2A3:;
                            row++;
                            if (row >= rowEnd) goto L274;
                        }
                        if (keptTriangles != triangle) goto L26D;
                        v77 += 3;
                        keptTriangles = (u8*)keptTriangles + triangleSize;
                    }
                L274:;
                    triangleIndex++;
                    triangle = (u8*)triangle + triangleSize;
                } while (triangleIndex < triangleNum);
                if (v77 != 0) goto L27D;
            }
            v77 = 3;
        L27D:;
            field<u16>(b88[0], 0x2) = v77;
        }
        s32 indexBufferSize = v77 * (field<s32>(b58, 0xC) == 0 ? 1 : 2);
        s32 memoryArea2 = work->mMemoryArea;
        shape->mOwnsIndices = 1;
        shape->mIndexMemoryArea = memoryArea2;
        shape->mIndexBuffer = (s32)&shape->mIndexBuffer;
        nngxGetAllocator((void**)b88, NULL);
        void* p14 = (void*)((s32 (*)(s32, s32, s32, s32))b88[0])(memoryArea2, 0x102, (s32)&shape->mIndexBuffer, indexBufferSize);
        shape->mIndices = (s32)p14;
        if (!restData) {
            if (memoryArea2 != 0x10000) goto L2B6;
        } else {
            if (memoryArea2 != 0x10000) {
                flushDataCache(restData, indexBufferSize);
                nngxAddVramDmaCommand(restData, (void*)shape->mIndices, indexBufferSize);
                goto L2B6;
            }
            memcpy(p14, restData, indexBufferSize);
        }
        flushDataCache((void*)shape->mIndices, indexBufferSize);
    L2B6:;
        if (work->mMemoryArea != 0x10000) {
            nngxSplitDrawCmdlist();
            glGetError();
            nngxRunCmdlist();
            nngxWaitCmdlistDone();
            nngxClearCmdlist();
            glGetError();
        }
    }
    cfl::deallocate((void*)field<s32>(b58, 0x10));
}

s32 nn::fs::createDirectory(const char16* path)
{
    s32 pathInfo[3];
    char16 letter;
    const char16* p = path;
    void* archive = nn::fs::findArchive(path);
    if (!archive) return (s32)(s32)0xC8804465;
    do {
        letter = *p;
        p = &p[1];
    } while (letter != 0x3A);
    field<s32>(pathInfo, 0x0) = 4;
    field<s32>(pathInfo, 0x4) = (s32)p;
    field<s32>(pathInfo, 0x8) = (al::getStringLength(p) + 1) * 2;
    return vcall<s32>(archive, 0x1C, (s32)pathInfo);
}

void nngxStopCmdlistSave(s32* bufferOffset, s32* bufferSize, s32* requestIndex, s32* requestNum)
{
    sIsCommandListSaving = false;
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    u32* sCommandPointer2 = sCommandPointer;
    s32 v = (s32)((u8*)sCommandPointer2 + -(s32)sBoundCommandList2->mBuffer);
    sBoundCommandList2->mUsedBufferSize = v;
    u32* p = (u32*)(v & 8);
    u32* p2 = NULL;
    if (p != p2) {
        p = sCommandPointer2;
        p2 = sCommandBufferEnd;
    }
    if (p < p2) {
        *sCommandPointer2 = 0;
        sCommandPointer2[1] = 0x8025E;
        sCommandPointer = &sCommandPointer2[2];
    }
    *bufferOffset = sCommandListSaveOffset;
    *bufferSize = (s32)((u8*)sCommandPointer + -(s32)sBoundCommandList->mBuffer - sCommandListSaveOffset);
    *requestIndex = sCommandListSaveRequest;
    *requestNum = sBoundCommandList->mRequestNum - sCommandListSaveRequest;
}

void cfl::drawShape(cfl::Shape* shape, cfl::Shader* shader)
{
    s32 b1178[24];
    u32 packedValue[3];
    f32 fixedValue[4];
    s32 setupCommands[48];
    s32 b58[3];
    s32 attributeMap[2];
    s32 formatCommand[2];
    s32 b3c[4];
    if (shape->mPrimitiveNum != 0) {
        s32 vertexAddress = nngxGetPhysicalAddr((void*)shape->mVertices);
        s32 lowAddress = nngxGetPhysicalAddr((void*)shape->mIndices);
        b3c[3] = lowAddress;
        s32 vertexBuffer = shape->mVertexBuffer;
        if (vertexBuffer != 0 && (u32)lowAddress > (u32)vertexAddress) lowAddress = vertexAddress;
        s32 baseAddress = lowAddress & ~0xF;
        b3c[0] = shader->mPositionInput;
        b3c[1] = shader->mNormalInput;
        b3c[2] = shader->mTexCoordInput;
        field<s32>(formatCommand, 0x0) = 0;
        field<s32>(formatCommand, 0x4) = 0;
        field<s32>(attributeMap, 0x0) = shader->mAttributeMapLow;
        field<s32>(attributeMap, 0x4) = shader->mAttributeMapHigh;
        b58[2] = vertexBuffer == 0 ? 0 : vertexAddress - baseAddress;
        s32 i = 0;
        b58[0] = i;
        b58[1] = i;
        s32 attributeIndex = i;
        do {
            cfl::VertexAttribute* vertexAttribute = &shape->mAttributes[i];
            s32 v7 = vertexAttribute->mOffset + 1;
            if (v7 != 0) v7 = 1;
            if (v7 != 0) {
                s32 size = vertexAttribute->mSize;
                s32 v8 = attributeIndex + ((u32)(attributeIndex >> 0x1F) >> 0x1D);
                s32 v9 = (s32)formatCommand + (v8 >> 3 << 2);
                s32 v10 = (attributeIndex - (v8 & ~7)) * 4;
                field<s32>(v9, 0x0) = field<s32>(v9, 0x0) | lsl(shape->mVertexType != 0x1402 ? (size != 2 ? 0xB : 7) : (size != 2 ? 0xA : 6), v10);
                s32 v11 = (s32)attributeMap + (v8 >> 3 << 2);
                field<s32>(v11, 0x0) |= lsl(b3c[i], v10);
                s32 v12 = b58[(v8 >> 3)] | lsl(attributeIndex, v10);
                attributeIndex++;
                b58[(v8 >> 3)] = v12;
            }
            i++;
        } while (i < 3);
        if (attributeIndex != 0) b58[1] = attributeIndex << 0x1C | shape->mVertexStride << 16 | b58[1];
        s32 fixedIndex = attributeIndex;
        for (s32 j = 0; j < 3; j++) {
            s32 v14 = shape->mAttributes[j].mOffset + 1;
            if (v14 != 0) v14 = 1;
            if (v14 == 0) {
                field<s32>(formatCommand, 0x4) = field<s32>(formatCommand, 0x4) | lsl(1, attributeIndex + 16);
                s32 v15 = attributeIndex + ((u32)(attributeIndex >> 0x1F) >> 0x1D);
                s32 v16 = (s32)attributeMap + (v15 >> 3 << 2);
                s32 v17 = (attributeIndex - (v15 & ~7)) * 4;
                attributeIndex++;
                field<s32>(v16, 0x0) |= lsl(b3c[j], v17);
            }
        }
        s32 attributeNum = shader->mAttributeNum;
        if (attributeNum - 3 > 0) {
            s32 v18 = field<s32>(formatCommand, 0x4);
            if ((((-3) ^ attributeNum) & 1) != 0) {
                s32 v19 = attributeIndex + 16;
                attributeIndex++;
                v18 |= lsl(1, v19);
            }
            s32 v20 = attributeNum - 3 >> 1;
            if (v20 != 0) {
                do {
                    v18 = v18 | lsl(1, attributeIndex + 16) | lsl(1, attributeIndex + 0x11);
                    v20--;
                    attributeIndex += 2;
                } while (v20 != 0);
            }
            field<s32>(formatCommand, 0x4) = v18;
        }
        field<s32>(formatCommand, 0x4) = field<s32>(formatCommand, 0x4) | (attributeNum << 0x1C) + (s32)(s32)0xF0000000;
        memcpy(setupCommands, (void*)cCflDrawShapeCommands, 0xC0);
        field<s32>(setupCommands, 0x0) = attributeNum - 1 & 0xF | (s32)0xA0000000;
        field<s32>(setupCommands, 0x8) = shader->mAttributeNum - 1 & 0xF;
        field<s32>(setupCommands, 0x10) = (u32)baseAddress >> 4 << 1;
        field<s32>(setupCommands, 0x18) = field<s32>(formatCommand, 0x0);
        field<s32>(setupCommands, 0x1C) = field<s32>(formatCommand, 0x4);
        field<s32>(setupCommands, 0x20) = b58[2];
        field<s32>(setupCommands, 0x24) = b58[0];
        field<s32>(setupCommands, 0x28) = b58[1];
        field<s32>(setupCommands, 0xB0) = field<s32>(attributeMap, 0x0);
        field<s32>(setupCommands, 0xB8) = field<s32>(attributeMap, 0x4);
        nngxAddCmdlist(setupCommands, 0xC0, true);
        for (s32 k = 0; k < 3; k++) {
            cfl::VertexAttribute* vertexAttribute2 = &shape->mAttributes[k];
            s32 v24 = vertexAttribute2->mOffset + 1;
            if (v24 != 0) v24 = 1;
            if (v24 == 0) {
                f32 y = vertexAttribute2->mValue.y;
                f32 z = vertexAttribute2->mValue.z;
                fixedValue[0] = vertexAttribute2->mValue.x;
                fixedValue[1] = y;
                fixedValue[2] = z;
                fixedValue[3] = 1.0f;
                cfl::packFloat24((u32*)packedValue, (f32*)fixedValue);
                copy<6>((void*)((s32)b1178 + 0x2C), (void*)cCflFixedAttributeCommand);
                s32 packedValue2 = packedValue[0];
                field<s32>(b1178, 0x2C) = fixedIndex;
                field<s32>(b1178, 0x34) = packedValue2;
                field<s32>(b1178, 0x38) = packedValue[1];
                field<s32>(b1178, 0x3C) = packedValue[2];
                nngxAddCmdlist((void*)((s32)b1178 + 0x2C), 0x18, true);
                fixedIndex++;
            }
        }
        s32 m = 0;
        if (shape->mPrimitiveNum > 0) {
            s32 indexOffset = b3c[3] - baseAddress;
            do {
                s32 primitive = (s32)((u8*)shape + m * 8);
                s32 indexType = shape->mIndexType;
                u16 primitiveMode = field<u16>(primitive, 0x6C);
                memcpy(b1178, (void*)cCflDrawIndexedCommands, 0x60);
                field<s32>(b1178, 0x0) = primitiveMode != 4 ? 0 : 0x100;
                field<s32>(b1178, 0x8) = field<u16>(primitive, 0x6C) != 4 ? 0 : 0x100;
                field<s32>(b1178, 0x10) = (primitiveMode == 5 ? 1 : (primitiveMode != 6 ? 3 : 2)) << 8;
                field<s32>(b1178, 0x20) = (s32)(indexType != 0x1403 ? NULL : (void*)(s32)0x80000000) | field<u16>(primitive, 0x70) + indexOffset;
                field<s32>(b1178, 0x28) = field<u16>(primitive, 0x6E);
                nngxAddCmdlist(b1178, 0x60, true);
                m++;
            } while (shape->mPrimitiveNum > m);
        }
    }
}

s32 cfl::bindTexture(cfl::CharModel* model, cfl::Texture* texture, s32 commandAddress)
{
    s32 command[7];
    cfl::CharModelWork* work = model->mWork;
    copy<4>(command, (void*)data_003A7E30);
    nngxAddCmdlist(command, 16, true);
    nngxGetCmdlistParameteri(0x202, (s32*)((s32)command + 0xC));
    s32 commandStart = commandAddress + (field<s32>(command, 0xC) & ~3);
    field<s32>(command, 0x14) = -1;
    field<s32>(command, 0x10) = -1;
    field<s32>(command, 0x0) = (s32)command + 16;
    field<s32>(command, 0x18) = -1;
    cfl::setTexture(texture, &sCflShader, model->mTextureFilter, (s32*)((s32)command + 0x18), (s32*)((s32)command + 0x14), (s32*)field<s32>(command, 0x0));
    s32 v8 = field<s32>(command, 0x18);
    s32 addressPlace = v8 != -1 ? v8 & ~3 : 0;
    s32 v10 = field<s32>(command, 0x14);
    if (v8 != -1) addressPlace += commandStart;
    if (v10 != -1 && texture->mMipNum >= 2) {
        s32 mipFilterCommandNum = work->mMipFilterCommandNum;
        work->mMipFilterCommandNum = mipFilterCommandNum + 1;
        work->mMipFilterCommands[mipFilterCommandNum] = (u32*)((v10 & ~3) + commandStart);
    }
    s32 v11 = field<s32>(command, 0x10);
    if (v11 != -1) {
        s32 textureEnableCommandNum = work->mTextureEnableCommandNum;
        work->mTextureEnableCommandNum = textureEnableCommandNum + 1;
        work->mTextureEnableCommands[textureEnableCommandNum] = (u32*)((v11 & ~3) + commandStart);
    }
    return addressPlace;
}

void nngxSetCommandGenerationMode(s32 mode)
{
    s32 v;
    nngx::ContextState* sContextState2 = sContextState;
    if (mode == 0x800) {
        v = 0;
    } else {
        if (mode - 0x800 != 1) return;
        v = 1;
    }
    sContextState2->mIsUpdateForced = v;
}

void nngxGetCommandGenerationMode(s32* mode)
{
    *mode = sContextState->mIsUpdateForced ? 0x801 : 0x800;
}

void nngxStartCmdlistSave()
{
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    u32* sCommandPointer2 = sCommandPointer;
    s32 v = (s32)((u8*)sCommandPointer2 + -(s32)sBoundCommandList2->mBuffer);
    sBoundCommandList2->mUsedBufferSize = v;
    u32* p = (u32*)(v & 8);
    u32* p2 = NULL;
    if (p != p2) {
        p = sCommandPointer2;
        p2 = sCommandBufferEnd;
    }
    if (p < p2) {
        *sCommandPointer2 = 0;
        sCommandPointer2[1] = 0x8025E;
        sCommandPointer = &sCommandPointer2[2];
    }
    sIsCommandListSaving = true;
    nngx::CommandList* sBoundCommandList3 = sBoundCommandList;
    sCommandListSaveOffset = (s32)((u8*)sCommandPointer + -(s32)sBoundCommandList3->mBuffer);
    sCommandListSaveRequest = sBoundCommandList3->mRequestNum;
}

void nngxStopCmdlist()
{
    nngx::CommandList* sRunningCommandList2 = sRunningCommandList;
    if (!sRunningCommandList2) return;
    nn::gxlow::disableInterrupts();
    bool sIsCommandListBusy2 = sIsCommandListBusy;
    if (!sIsCommandListBusy2) {
        sIsCommandListRunning = sIsCommandListBusy2;
    } else {
        field<u8>(sRunningCommandList2->mRequests, sRunningCommandList2->mStartedRequestNum * 28 - 0x1A) = 1;
        sIsCommandListStopped = true;
    }
    nn::gxlow::enableInterrupts();
}

void nn::fnd::DateTime::getParameters(nn::fnd::DateTimeParameters* parameters, nn::fnd::DateTime* dateTime)
{
    s32 b28;
    s32 b24;
    s32 b20;
    s32 v = field<s32>(dateTime, 0x0);
    s32 v2 = field<s32>(dateTime, 0x4) + ((u32)(v + 0x7CFC8400) < (u32)0x7CFC8400) + 0x395F;
    s32 v3 = (s32)(join(v + 0x7CFC8400, v2) % join(0x5265C00, 0));
    s32 v4 = (s32)(join(v + 0x7CFC8400, v2) / join(0x5265C00, 0)) - 0xB2407;
    nn::fnd::convertDaysToDate(&b20, &b24, &b28, v4);
    s32 v5 = (s32)((join(0, v4 + 6) + (s64)(s32)(s32)0x92492493 * (v4 + 6)) >> 32);
    s32 v6 = (v5 >> 2) - (v5 >> 0x1F);
    s32 v7 = v6 - (v6 << 3) + v4 + 0xD;
    s32 v8 = (s32)((join(0, v7) + (s64)(s32)(s32)0x92492493 * v7) >> 32);
    s32 v9 = (v8 >> 2) - (v8 >> 0x1F);
    s32 v10 = (s32)(((s64)0x4A90BE59 * v3) >> 32);
    s32 v11 = ((((u8)b24 | 0 & ~0xFF) & ~0xFF00 | b28 << 8 & 0xFF00) & ~0xFF0000 | (v9 - (v9 << 3) + v7) * 0x10000 & 0xFF0000) & 0xFFFFFF | ((v10 >> 0x14) - (v10 >> 0x1F)) * 0x1000000;
    parameters->mYear = b20;
    field<s32>(parameters, 0x4) = v11;
    s32 v12 = (s32)(((s64)0x45E7B273 * v3) >> 32);
    s32 v13 = (v12 >> 0xE) - (v12 >> 0x1F);
    s32 v14 = (s32)((join(0, v13) + (s64)(s32)(s32)0x88888889 * v13) >> 32);
    s32 v15 = (v14 >> 5) - (v14 >> 0x1F);
    s32 v16 = (s32)(((s64)0x10624DD3 * v3) >> 32);
    s32 v17 = (v16 >> 6) - (v16 >> 0x1F);
    s32 v18 = (s32)((join(0, v17) + (s64)(s32)(s32)0x88888889 * v17) >> 32);
    s32 v19 = (v18 >> 5) - (v18 >> 0x1F);
    s32 v20 = (s32)(((s64)0x10624DD3 * v3) >> 32);
    field<s32>(parameters, 0x8) = (u16)((0 & ~0xFF | (u8)(v13 + (v15 - (v15 << 4) << 2))) & ~0xFF00 | (v17 + (v19 - (v19 << 4) << 2)) * 0x100 & 0xFF00) | (v3 + (((v20 >> 6) - (v20 >> 0x1F)) * (-0x7D) << 3)) * 0x10000;
}

void cfl::suspend(s32 kind)
{
    cfl::Manager* sCflManager2 = sCflManager;
    if (sCflManager2) sCflManager2->mSuspendFlags |= lsl(1, kind);
}

void cfl::writeFileAsync(cfl::FileAccessor* file, void* buffer, s32 size, s32 position, bool isFlush, s32 callback)
{
    if (cfl::isInitialized()) {
        cfl::getManager()->mIsBusy = true;
        cfl::getManager()->mResult = cCflResult_Busy;
    }
    file->mIsFlush = isFlush;
    file->mState = 0;
    file->mCallback = callback;
    file->mBuffer = buffer;
    file->mBufferSize = size;
    file->mPosition = position;
    file->unk10 = 0;
    file->mStep = (s32)&cfl::stepWriteFile;
    cfl::stepWriteFile(file);
}

void nn::math::MTX34Mult(sead::Matrix34f* out, sead::Matrix34f* a, sead::Matrix34f* b)
{
    f32 m = b->m[0][0];
    f32 m2 = b->m[0][1];
    f32 m3 = b->m[0][2];
    f32 m4 = b->m[0][3];
    f32 m5 = a->m[0][0];
    f32 m6 = a->m[1][0];
    f32 m7 = a->m[2][0];
    f32 m8 = b->m[1][0];
    f32 m9 = b->m[1][1];
    f32 m10 = b->m[1][2];
    f32 m11 = b->m[1][3];
    f32 m12 = a->m[0][1];
    f32 m13 = b->m[2][0];
    f32 m14 = b->m[2][1];
    f32 m15 = b->m[2][2];
    f32 m16 = b->m[2][3];
    f32 m17 = a->m[1][1];
    f32 m18 = a->m[2][1];
    f32 m19 = a->m[0][2];
    f32 m20 = a->m[1][2];
    f32 x = a->m[0][3] + m4 * m5 + m11 * m12 + m16 * m19;
    f32 m21 = a->m[2][2];
    f32 x2 = a->m[1][3] + m4 * m6 + m11 * m17 + m16 * m20;
    f32 x3 = a->m[2][3] + m4 * m7 + m11 * m18 + m16 * m21;
    out->m[0][0] = m * m5 + m8 * m12 + m13 * m19;
    out->m[0][1] = m2 * m5 + m9 * m12 + m14 * m19;
    out->m[0][2] = m3 * m5 + m10 * m12 + m15 * m19;
    out->m[0][3] = x;
    out->m[1][0] = m * m6 + m8 * m17 + m13 * m20;
    out->m[1][1] = m2 * m6 + m9 * m17 + m14 * m20;
    out->m[1][2] = m3 * m6 + m10 * m17 + m15 * m20;
    out->m[1][3] = x2;
    out->m[2][0] = m * m7 + m8 * m18 + m13 * m21;
    out->m[2][1] = m2 * m7 + m9 * m18 + m14 * m21;
    out->m[2][2] = m3 * m7 + m10 * m18 + m15 * m21;
    out->m[2][3] = x3;
}

void nngxAddVramDmaCommand(void* source, void* destination, s32 size)
{
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    nngx::CommandRequest* commandRequest = &sBoundCommandList2->mRequests[sBoundCommandList2->mRequestNum];
    commandRequest->mType = cCommandRequestType_Dma;
    commandRequest->mArgs[0] = (s32)source;
    commandRequest->mArgs[1] = (s32)destination;
    commandRequest->mArgs[2] = size;
    nn::gxlow::disableInterrupts();
    sBoundCommandList2->mRequestNum++;
    if (sRunningCommandList == sBoundCommandList2 && sIsCommandListRunning && !sIsCommandListBusy) {
        sIsCommandListBusy = true;
        nngx::runNextRequest();
    }
    nn::gxlow::enableInterrupts();
}

CflResult cfl::recreateDatabase(s32 callback)
{
    s32 path[135];
    CflResult v = cCflResult_NotInitialized;
    if (cfl::isInitialized()) {
        cfl::Database* sCflDatabase2 = sCflDatabase;
        if (sCflDatabase2) {
            nn::fs::checkInitialized();
            mbstowcs((const char16*)path, "$CFLDB:/CFL_OldDB.dat", 0x10E);
            s32 deleteResult = nn::fs::deleteFile((const char16*)path);
            if ((deleteResult >> 0x1F) + 1 == 0 && (s32)((u32)(deleteResult & 0x3FC00) >> 0xA) == 0x11) {
            }
            cfl::Manager* manager = cfl::getManager();
            manager->mSuspendFlags &= 4;
            sCflDatabase2->mMagic = 0x474F4643;
            sCflDatabase2->mFlags = sCflDatabase2->mFlags & 0x1FF | 0x100;
            field<u8>(sCflDatabase2, 0x4) = 0;
            __aeabi_memclr((void*)sCflDatabase2->mOfficialData, 0x23F0);
            sCflDatabase2->mHiddenMagic = 0x45484643;
            sCflDatabase2->mHiddenHead = -1;
            s32 i = 0;
            sCflDatabase2->mHiddenTail = -1;
            do {
                cfl::HiddenEntry* hiddenEntry = &sCflDatabase2->mHiddenEntries[i];
                __aeabi_memclr(hiddenEntry, 0xE);
                i++;
                hiddenEntry->mNext |= 0x7FFF;
                hiddenEntry->mPrev |= 0x7FFF;
            } while (i < 0xBB8);
            __aeabi_memclr((u8*)sCflDatabase2 + 0xC810, 0xE);
            cfl::setCrc16(0, sCflDatabase2, 0xC820);
            __aeabi_memclr(&sCflDatabase2->mRecentMagic, 0x1CA0);
            sCflDatabase2->mRecentMagic = 0x41524643;
            cfl::setCrc16(0, &sCflDatabase2->mRecentMagic, 0x1CA0);
            sCflDatabase2->mRecreateCallback = callback;
            sCflDatabase2->mRecreateEndCallback = (s32)&cfl::onDatabaseRecreated;
            if (cfl::isInitialized()) {
                cfl::getManager()->mIsBusy = true;
                cfl::getManager()->mResult = cCflResult_Busy;
            }
            sCflDatabase->mDirectoryCallback = (s32)&cfl::deleteOldFile;
            cfl::FileAccessor* sCflDatabaseFile2 = sCflDatabaseFile;
            sCflDatabaseFile2->mIsWrite = true;
            sCflDatabaseFile2->mIsFlush = true;
            sCflDatabaseFile2->mCallback = (s32)&cfl::callDirectoryCallback;
            sCflDatabaseFile2->mState = 0;
            sCflDatabaseFile2->mPosition = 0;
            sCflDatabaseFile2->mBuffer = NULL;
            sCflDatabaseFile2->mBufferSize = 0;
            sCflDatabaseFile2->unk10 = 0;
            sCflDatabaseFile2->mStep = (s32)&cfl::stepCreateDirectory;
            cfl::stepCreateDirectory(sCflDatabaseFile2);
            v = cfl::getResult();
        }
    }
    return v;
}

// Writes the vertices as fixed attributes into the command list: mode 5 is a strip, 6 a fan and anything else triangles.
void cfl::drawPrimitive(cfl::Shader* shader, s32 mode, s32 indexNum, u8* indices, f32* positions, f32* normals, f32* texCoords)
{
    s32 bf8[4];
    s32 endCommand[15];
    s32 beginCommand[24];
    s32 sizes[3];
    f32* arrays[3];
    arrays[2] = texCoords;
    arrays[1] = normals;
    arrays[0] = positions;
    s32 normalInput = shader->mNormalInput;
    s32 positionInput = shader->mPositionInput;
    s32 texCoordInput = shader->mTexCoordInput;
    copy<3>(sizes, (void*)cCflAttributeSizes);
    s32 i = 0;
    field<s32>(beginCommand, 0x58) = 0;
    field<s32>(beginCommand, 0x5C) = i;
    if (arrays[0]) {
        i = 1;
        field<s32>(beginCommand, 0x58) |= positionInput;
    }
    if (arrays[1]) {
        s32 v = i << 2;
        i++;
        field<s32>(beginCommand, 0x58) |= lsl(normalInput, v);
    }
    if (arrays[2]) {
        s32 v2 = i << 2;
        i++;
        field<s32>(beginCommand, 0x58) = lsl(texCoordInput, v2) | field<s32>(beginCommand, 0x58);
    }
    memcpy(beginCommand, (void*)cCflDrawBeginCommand, 0x58);
    s32 v4 = i - 1 & 0xF;
    field<s32>(beginCommand, 0x8) = v4;
    s32 v5 = field<s32>(beginCommand, 0x58);
    field<s32>(beginCommand, 0x0) = v4 | (s32)0xA0000000;
    field<s32>(beginCommand, 0x10) = v5;
    field<s32>(beginCommand, 0x18) = field<s32>(beginCommand, 0x5C);
    field<s32>(beginCommand, 0x30) = (mode == 5 ? 1 : (mode != 6 ? 0 : 2)) << 8;
    nngxAddCmdlist(beginCommand, 0x58, true);
    void* commandPointer = cfl::allocate(indexNum * 0x30, 4);
    field<s32>(endCommand, 0x38) = (s32)commandPointer;
    for (s32 j = 0; j < indexNum; j++) {
        u8 indices2 = indices[j];
        for (s32 k = 0; k < 3; k++) {
            s32 array = (s32)arrays[k];
            if (array != 0) {
                s32 arraySize = sizes[k];
                copy<4>(bf8, (void*)cCflDefaultAttribute);
                s32 element = array + (indices2 * arraySize << 2);
                f32 x = field<f32>(element, 0x0);
                field<f32>(bf8, 0x0) = x;
                f32 x2 = field<f32>(element, 0x4);
                field<f32>(bf8, 0x4) = x2;
                f32 x3 = arraySize != 3 ? 0.0f : field<f32>(element, 0x8);
                s32 v10 = bits(x) & 0x7FFFFFFF;
                if (v10 != 0) v10 = (s32)((u32)(bits(x) << 1) >> 0x18) - 64;
                s32 v11 = v10 < 0 ? (s32)((u32)bits(x) >> 0x1F << 0x17) : (s32)((u32)(bits(x) << 9) >> 16 | v10 << 16 | (u32)bits(x) >> 0x1F << 0x17);
                s32 v12 = bits(x2) & 0x7FFFFFFF;
                if (v12 != 0) v12 = (s32)((u32)(bits(x2) << 1) >> 0x18) - 64;
                s32 v13 = v12 < 0 ? (s32)((u32)bits(x2) >> 0x1F << 0x17) : (s32)((u32)(bits(x2) << 9) >> 16 | v12 << 16 | (u32)bits(x2) >> 0x1F << 0x17);
                s32 v14 = bits(x3) & 0x7FFFFFFF;
                if (v14 != 0) v14 = (s32)((u32)(bits(x3) << 1) >> 0x18) - 64;
                s32 v15 = v14 < 0 ? (s32)((u32)bits(x3) >> 0x1F << 0x17) : (s32)((u32)(bits(x3) << 9) >> 16 | v14 << 16 | (u32)bits(x3) >> 0x1F << 0x17);
                s32 v16 = field<s32>(bf8, 0xC);
                s32 v17 = v16 & 0x7FFFFFFF;
                if (v17 != 0) v17 = (s32)((u32)(v16 << 1) >> 0x18) - 64;
                field<s32>(commandPointer, 0x0) = (v17 < 0 ? (s32)((u32)v16 >> 0x1F << 0x17) : (s32)((u32)(v16 << 9) >> 16 | v17 << 16 | (u32)v16 >> 0x1F << 0x17)) << 8 | (u32)v15 >> 16;
                field<s32>(commandPointer, 0x4) = (s32)(s32)0x802F0233;
                field<s32>(commandPointer, 0x8) = v15 << 16 | (u32)v13 >> 8;
                field<s32>(commandPointer, 0xC) = v11 | v13 << 0x18;
                commandPointer = (u8*)commandPointer + 0x10;
            }
        }
    }
    nngxAddCmdlist((void*)field<s32>(endCommand, 0x38), (s32)((u8*)commandPointer + -field<s32>(endCommand, 0x38)), true);
    cfl::deallocate((void*)field<s32>(endCommand, 0x38));
    copy<12>(endCommand, (void*)cCflDrawEndCommand);
    copy<2>((void*)((s32)endCommand + 0x30), (void*)data_003A81C4);
    nngxAddCmdlist(endCommand, 0x38, true);
}

// The last three arguments receive where in the written commands the texture's address, its filter and the texture switches lie.
void cfl::setTexture(cfl::Texture* texture, cfl::Shader* shader, s32 filter, s32* addressOffset, s32* filterOffset, s32* enableOffset)
{
    s32 texCoordCommand[18];
    if (texture->mId != 0) {
        s32 textureUnit = shader->mTextureUnit;
        if (texture->mMipNum < 2) filter = 0x2601;
        s32 physicalAddress = nngxGetPhysicalAddr((void*)texture->mData);
        field<s32>(texCoordCommand, 0x30) = 0;
        field<s32>(texCoordCommand, 0x34) = 0;
        field<s32>(texCoordCommand, 0x38) = 0;
        field<s32>(texCoordCommand, 0x3C) = 0;
        field<s32>(texCoordCommand, 0x40) = 0;
        field<s32>(texCoordCommand, 0x44) = 0;
        field<s32>(texCoordCommand, 0x34) = (s32)&sDirectoryEntries[75].mName.mBuffer[(textureUnit - 0x8000 != 0x4C0 ? 0 : 5) * 1048576 + 164] | (textureUnit - 0x8400 == 0xC1 ? 0x91 : (textureUnit - 0x84C1 == 1 ? 0x99 : 0x81)) | (s32)0x800F0000;
        field<s32>(texCoordCommand, 0x38) = texture->mTextureHeight | texture->mTextureWidth << 16;
        field<s32>(texCoordCommand, 0x3C) = (filter - 0x2700 == 2 || filter == 0x2703 ? 1 : 0) << 0x18 | cCflHwWrapModes[texture->mWrapS] << 0xC | cCflHwWrapModes[texture->mWrapT] << 8 | (texture->mFormat != cCflTextureFormat_ETC1 ? 0 : 2) << 4 | (filter - 0x2600 != 1 && filter - 0x2700 != 1 && filter != 0x2703 ? 0 : 1) << 2 | 2;
        s32 mipNum = texture->mMipNum;
        field<s32>(texCoordCommand, 0x44) = (u32)physicalAddress >> 3;
        field<s32>(texCoordCommand, 0x40) = (mipNum < 2 ? 0 : mipNum - 1) << 16;
        nngxAddCmdlist((void*)((s32)texCoordCommand + 0x30), 0x18, true);
        if (addressOffset) *addressOffset = 0x14;
        if (filterOffset) *filterOffset = 0xC;
        if (shader->mTextureUnit == 0x84C0) {
            field<s32>(texCoordCommand, 0x0) = 0;
            field<s32>(texCoordCommand, 0x4) = 0;
            field<s32>(texCoordCommand, 0x8) = 0;
            field<s32>(texCoordCommand, 0xC) = 0;
            field<s32>(texCoordCommand, 0x10) = 0;
            field<s32>(texCoordCommand, 0x14) = 0;
            nngxAddCmdlist(texCoordCommand, 0x18, true);
        }
        s32 v7 = shader->mTextureUnit - 0x84C1;
        copy<6>((void*)((s32)texCoordCommand + 0x18), (void*)cCflTextureEnableCommand);
        field<s32>(texCoordCommand, 0x18) = cCflTextureHwFormats[texture->mFormat];
        s32 v8 = shader->mTextureUnit - 0x84C1;
        field<s32>(texCoordCommand, 0x1C) = (v8 == 0 ? 0x96 : (v8 == 1 ? 0x9E : 0x8E)) | 0xF0000;
        field<s32>(texCoordCommand, 0x20) = v7 == 0 ? 2 : (v7 == 1 ? 4 : 1);
        nngxAddCmdlist((void*)((s32)texCoordCommand + 0x18), 0x18, true);
        if (enableOffset) {
            *enableOffset = 32;
            if (shader->mTextureUnit == 0x84C0) *enableOffset = 0x38;
        }
    } else {
        copy<4>((void*)((s32)texCoordCommand + 0x38), (void*)cCflDisableTextureCommand);
        nngxAddCmdlist((void*)((s32)texCoordCommand + 0x38), 16, true);
    }
}

void glDeleteTextures(s32 num, s32* textures)
{
    void* sNngxDeallocator2;
    s32 id;
    void* sNngxDeallocator9;
    nngx::ContextState* sContextState2 = sContextState;
    for (s32 i = 0; i < num; i++) {
        s32 textures2 = textures[i];
        if (textures2 != 0) {
            nngx::TextureNode* textureNode = NULL;
            nngx::TextureState* sTextureState2 = sTextureState;
            nngx::TextureNode* nodes = sTextureState2->mNodes[(textures2 & 0x1FF)];
            if (nodes) {
                for (;;) {
                    id = nodes->mId;
                    if ((u32)id >= (u32)textures2) break;
                    textureNode = nodes;
                    nodes = nodes->mNext;
                    if (!nodes) goto L144;
                }
                if (nodes && id == textures2) {
                    void* object = nodes->mObject;
                    if (object) {
                        TextureNodeType type = nodes->mType;
                        if (type == cTextureNodeType_2D) {
                            if (sContextState2->mTextureBindings2D[0] == textures2) {
                                sContextState2->mTextureBindings2D[0] = 0;
                                nngx::TextureNode* boundCollection = sTextureState2->mBoundCollection;
                                (!boundCollection ? sTextureState2->mDefaultCollection : (nngx::TextureCollection*)boundCollection->mObject)->mTextures2D[0] = 0;
                                sTextureState2->mBoundTextures2D[0] = NULL;
                                if (sContextState2->mIsTexture2DEnabled[0]) sContextState2->mDirtyFlags |= 0x400;
                            }
                            if (sContextState2->mTextureBindings2D[1] == textures[i]) {
                                sContextState2->mTextureBindings2D[1] = 0;
                                nngx::TextureNode* boundCollection2 = sTextureState2->mBoundCollection;
                                (!boundCollection2 ? sTextureState2->mDefaultCollection : (nngx::TextureCollection*)boundCollection2->mObject)->mTextures2D[1] = 0;
                                sTextureState2->mBoundTextures2D[1] = NULL;
                                if (sContextState2->mIsTexture2DEnabled[1]) sContextState2->mDirtyFlags |= 0x800;
                            }
                            if (sContextState2->mTextureBindings2D[2] == textures[i]) {
                                sContextState2->mTextureBindings2D[2] = 0;
                                nngx::TextureNode* boundCollection3 = sTextureState2->mBoundCollection;
                                (!boundCollection3 ? sTextureState2->mDefaultCollection : (nngx::TextureCollection*)boundCollection3->mObject)->mTextures2D[2] = 0;
                                sTextureState2->mBoundTextures2D[2] = NULL;
                                if (sContextState2->mIsTexture2DEnabled[2]) sContextState2->mDirtyFlags |= 0x1000;
                            }
                            void* object2 = nodes->mObject;
                            nngx::detachTextureImage((nngx::TextureImage*)((u8*)object2 + 0x34));
                            nngx::freeTextureImage(field<s32>(object2, 0x2C), (nngx::TextureImage*)((u8*)object2 + 0x34));
                            sNngxDeallocator2 = sNngxDeallocator;
                            if (!sNngxDeallocator2) goto LBE;
                            object = object2;
                        } else if (type == cTextureNodeType_Cube) {
                            if (sContextState2->mTextureBindingsCube[0] == textures2) {
                                sContextState2->mTextureBindingsCube[0] = 0;
                                nngx::TextureNode* boundCollection4 = sTextureState2->mBoundCollection;
                                (!boundCollection4 ? sTextureState2->mDefaultCollection : (nngx::TextureCollection*)boundCollection4->mObject)->mTexturesCube[0] = 0;
                                sTextureState2->mBoundTexturesCube[0] = NULL;
                                if (sContextState2->mIsTextureCubeEnabled[0]) sContextState2->mDirtyFlags |= 0x400;
                            }
                            if (sContextState2->mTextureBindingsCube[1] == textures[i]) {
                                sContextState2->mTextureBindingsCube[1] = 0;
                                nngx::TextureNode* boundCollection5 = sTextureState2->mBoundCollection;
                                (!boundCollection5 ? sTextureState2->mDefaultCollection : (nngx::TextureCollection*)boundCollection5->mObject)->mTexturesCube[1] = 0;
                                sTextureState2->mBoundTexturesCube[1] = NULL;
                                if (sContextState2->mIsTextureCubeEnabled[1]) sContextState2->mDirtyFlags |= 0x800;
                            }
                            if (sContextState2->mTextureBindingsCube[2] == textures[i]) {
                                sContextState2->mTextureBindingsCube[2] = 0;
                                nngx::TextureNode* boundCollection6 = sTextureState2->mBoundCollection;
                                (!boundCollection6 ? sTextureState2->mDefaultCollection : (nngx::TextureCollection*)boundCollection6->mObject)->mTexturesCube[2] = 0;
                                sTextureState2->mBoundTexturesCube[2] = NULL;
                                if (sContextState2->mIsTextureCubeEnabled[2]) sContextState2->mDirtyFlags |= 0x1000;
                            }
                            void* object3 = nodes->mObject;
                            for (s32 j = 0; j < 6; j++) {
                                s32 v4 = (s32)((u8*)object3 + j * 68);
                                nngx::detachTextureImage((nngx::TextureImage*)(v4 + 0x34));
                                nngx::freeTextureImage(field<s32>(object3, 0x2C), (nngx::TextureImage*)(v4 + 0x34));
                            }
                            sNngxDeallocator2 = sNngxDeallocator;
                            if (!sNngxDeallocator2) goto LBE;
                            object = object3;
                        } else {
                            if (type != cTextureNodeType_Collection) {
                                if (type != cTextureNodeType_Lut) goto L12B;
                                s32 k = 0;
                                s32 v10 = k;
                                do {
                                    s32 v11 = (s32)((u8*)sContextState2 + k * 4);
                                    if (field<s32>(v11, 0x74) == textures[i]) {
                                        field<s32>(v11, 0x74) = v10;
                                        nngx::TextureNode* boundCollection7 = sTextureState2->mBoundCollection;
                                        if (boundCollection7) {
                                            field<s32>(boundCollection7->mObject, k * 4 + 0x1C) = v10;
                                        } else {
                                            sTextureState2->mDefaultCollection->mLuts[k] = v10;
                                        }
                                        sTextureState2->mBoundLuts[k] = (nngx::TextureNode*)v10;
                                    }
                                    k++;
                                } while (k < 32);
                                for (s32 m = 0; m < 0x21; m++) {
                                    s32 v12 = (s32)((u8*)sContextState2 + m * 4);
                                    if (field<s32>(v12, 0x10C) == textures[i]) {
                                        field<s32>(v12, 0x10C) = v10;
                                        field<s32>(v12, 0x190) = v10;
                                        sContextState2->mDirtyFlags |= 0x4000;
                                    }
                                }
                                void* object4 = nodes->mObject;
                                s32 v13 = field<s32>(object4, 0x804);
                                if (v13 != 0) {
                                    void* sNngxDeallocator3 = sNngxDeallocator;
                                    if (sNngxDeallocator3) ((void (*)(s32, s32, s32, s32))sNngxDeallocator3)(0x10000, 0x100, 0, v13);
                                }
                                s32 v16 = field<s32>(object4, 0x808);
                                if (v16 != 0) {
                                    void* sNngxDeallocator4 = sNngxDeallocator;
                                    if (sNngxDeallocator4) ((void (*)(s32, s32, s32, s32))sNngxDeallocator4)(0x10000, 0x100, 0, v16);
                                }
                                s32 v19 = field<s32>(object4, 0x80C);
                                if (v19 != 0) {
                                    void* sNngxDeallocator5 = sNngxDeallocator;
                                    if (sNngxDeallocator5) ((void (*)(s32, s32, s32, s32))sNngxDeallocator5)(0x10000, 0x100, 0, v19);
                                }
                                s32 v22 = field<s32>(object4, 0x810);
                                if (v22 != 0) {
                                    void* sNngxDeallocator6 = sNngxDeallocator;
                                    if (sNngxDeallocator6) ((void (*)(s32, s32, s32, s32))sNngxDeallocator6)(0x10000, 0x100, 0, v22);
                                }
                                s32 v25 = field<s32>(object4, 0x814);
                                if (v25 != 0) {
                                    void* sNngxDeallocator7 = sNngxDeallocator;
                                    if (sNngxDeallocator7) ((void (*)(s32, s32, s32, s32))sNngxDeallocator7)(0x10000, 0x100, 0, v25);
                                }
                                s32 v28 = field<s32>(object4, 0x818);
                                if (v28 != 0) {
                                    void* sNngxDeallocator8 = sNngxDeallocator;
                                    if (!sNngxDeallocator8) goto L12A;
                                    ((void (*)(s32, s32, s32, s32))sNngxDeallocator8)(0x10000, 0x100, 0, v28);
                                }
                                sNngxDeallocator9 = sNngxDeallocator;
                                if (sNngxDeallocator9) ((void (*)(s32, s32, s32, s32))sNngxDeallocator9)(0x10000, 0x100, 0, (s32)object4);
                            L12A:;
                                nodes->mObject = (void*)v10;
                                goto L12B;
                            }
                            if (sContextState2->mTextureCollectionBinding == textures2) {
                                sTextureState2->mDeletedCollection = textures2;
                                goto L144;
                            }
                            sNngxDeallocator2 = sNngxDeallocator;
                            if (!sNngxDeallocator2) goto LBE;
                        }
                        ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(0x10000, 0x100, 0, (s32)object);
                    LBE:;
                        nodes->mObject = NULL;
                    }
                L12B:;
                    s32 textures3 = textures[i];
                    if ((u32)textures3 < (u32)sNextTextureId) sNextTextureId = textures3;
                    if (textureNode) {
                        textureNode->mNext = nodes->mNext;
                    } else {
                        s32 v33 = (s32)((u8*)sTextureState + (textures3 & 0x1FF) * 4);
                        field<s32>(v33, 0x10) = field<s32>(field<s32>(v33, 0x10), 0xC);
                    }
                    void* sNngxDeallocator10 = sNngxDeallocator;
                    if (sNngxDeallocator10) ((void (*)(s32, s32, s32, s32))sNngxDeallocator10)(0x10000, 0x100, 0, (s32)nodes);
                }
            }
        }
    L144:;
    }
}
