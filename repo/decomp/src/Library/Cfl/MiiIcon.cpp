#include "Library/Cfl/MiiIcon.hpp"

#include "Library/Cfl/AuthorID.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflCombiner.hpp"
#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflResourceKind.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/CflWrap.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Cfl/MiiDataCore.hpp"
#include "Library/Cfl/MiiDataOfficial.hpp"
#include "Library/Cfl/MiiIconBase.hpp"
#include "Library/Cfl/S_003D7C0C.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/CfgRegion.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/ListEntry.hpp"
#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxShader.hpp"
#include "Library/Nn/Program.hpp"
#include "Library/Nn/ProgramState.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Nn/Uniform.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RomFileStream.hpp"
#include "Library/Rail/RailRiderIsReachedStart.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Types.hpp"

extern u8 data_003A7A5E[];
extern u8 data_003A7A80[];
extern s32 data_003A7A94;
extern s32 data_003A7AA4;
extern s32 data_003A7AAC;
extern s32 data_003A7AB4;
extern s32 data_003A7B08;
extern s32 sCflHairColors[8];
extern s32 sCflGlassColors[6];
extern u8 data_003A7D70[];
extern u8 data_003A7E10[];
extern u8 data_003A7E20[];
extern u8 data_003A8080[];
extern u8 data_003A80A0[];
extern u8 data_003A8110[];
extern u8 data_003A81E4[];
extern s32 data_003A8244[];
extern s32 data_003A825C[];
extern s32 data_003A8270[];
extern s32 sCflFavoriteColors[12];
extern u8 data_003A834C[];
extern u8 data_003A838A[];
extern u8 data_003A83A4[];
extern u8 data_003A84E4[];
extern u8 data_003A84F4[];
extern u8 data_003A850C[];
extern u8 data_003A851C[];
extern u8 data_003A8524[];
extern u8 data_003A8534[];
extern u8 data_003A854C[];
extern u8 data_003A8558[];
extern u8 data_003A8564[];
extern s32 sCflReplacementColor;
extern u8 data_003EF074[];
extern u8 data_003EF078[];
extern u8 data_003EF084[];
extern u8 data_003EF0BC[];
extern u8 data_003EF0F4[];
extern s32 data_004244C0;
extern s32 data_004244C4;
extern s32 data_004244C8;
extern s32 data_004244CC;
extern s32 data_004244E0;
extern s32 data_004244E4;
extern s32 data_004244E8;
extern s32 data_004244EC;
extern s32 data_004244F0;
extern s32 data_004244F4;
extern s32 data_004244F8;

// Frees what cfl::initCharModel made.
void cfl::deleteCharModel(cfl::CharModel* model)
{
    s32 b34[4];
    cfl::CharModelWork* work = model->mWork;
    copy<4>(b34, (void*)cCflDisableTextureCommand);
    nngxAddCmdlist(b34, 16, true);
    if (work->mOpaqueCommands.mCommandList != 0) {
        nngxDeleteCmdlists(1, &work->mOpaqueCommands.mCommandList);
        work->mOpaqueCommands.mCommandList = 0;
    }
    if (work->mTranslucentCommands.mCommandList != 0) {
        nngxDeleteCmdlists(1, &work->mTranslucentCommands.mCommandList);
        work->mTranslucentCommands.mCommandList = 0;
    }
    cfl::deleteTexture(&work->mFacelineTexture);
    cfl::deleteTexture(&work->mGlassesTexture);
    cfl::deleteTexture(&work->mNoselineTexture);
    cfl::deleteTexture(&work->mCapTexture);
    s32 i = 8;
    do {
        cfl::Shape* shape = &work->mShapes[i];
        if (shape->mPrimitiveNum != 0) {
            s32 vertexBuffer = shape->mVertexBuffer;
            if (vertexBuffer != 0) {
                if (shape->mOwnsVertices != 0) {
                    s32 vertexMemoryArea = shape->mVertexMemoryArea;
                    field<s32>(b34, 0xC) = shape->mVertices;
                    nngxGetAllocator(NULL, (void**)((s32)b34 + 8));
                    ((void (*)(s32, s32, s32, s32))field<s32>(b34, 0x8))(vertexMemoryArea, 0x102, vertexBuffer, field<s32>(b34, 0xC));
                }
                shape->mVertexBuffer = 0;
                shape->mOwnsVertices = 0;
            }
            s32 indexBuffer = shape->mIndexBuffer;
            if (indexBuffer != 0) {
                if (shape->mOwnsIndices != 0) {
                    s32 indexMemoryArea = shape->mIndexMemoryArea;
                    field<s32>(b34, 0xC) = shape->mIndices;
                    nngxGetAllocator(NULL, (void**)((s32)b34 + 8));
                    ((void (*)(s32, s32, s32, s32))field<s32>(b34, 0x8))(indexMemoryArea, 0x102, indexBuffer, field<s32>(b34, 0xC));
                }
                shape->mIndexBuffer = 0;
                shape->mOwnsIndices = 0;
            }
            shape->mPrimitiveNum = 0;
        }
        i--;
    } while (i >= 0);
    s32 j = 0xF;
    s32 v21 = j + 0xF2;
    do {
        cfl::Texture* maskTextures = model->mMaskTextures[j];
        if (maskTextures) {
            s32 texture = maskTextures->mId;
            if (texture != 0) {
                if (maskTextures->mOwnsMemory != 0) {
                    s32 data = maskTextures->mData;
                    s32 memoryArea = maskTextures->mMemoryArea;
                    nngxGetAllocator(NULL, (void**)((s32)b34 + 0xC));
                    ((void (*)(s32, s32, s32, s32))field<s32>(b34, 0xC))(memoryArea, v21, texture, data);
                }
                maskTextures->mId = 0;
                maskTextures->mWidth = 0;
                maskTextures->mHeight = 0;
                maskTextures->mOwnsMemory = 0;
            }
        }
        j--;
    } while (j >= 0);
}

bool cfl::isResourceOnMemory()
{
    bool isOnMemory = false;
    if (cfl::isInitialized()) {
        cfl::ResourceInfo* resourceInfo = (cfl::ResourceInfo*)cfl::isInitialized();
        if (resourceInfo) resourceInfo = &cfl::getManager()->mResource;
        if (resourceInfo) isOnMemory = resourceInfo->mIsOnMemory;
    }
    return isOnMemory;
}

CflResult cfl::loadResource(void* buffer)
{
    s32 path[128];
    s32 b40[2];
    s32 b38;
    nn::fs::FileInputStream fileInputStream;
    s32 result = 3;
    if (cfl::mountResource() == cCflResult_Success) {
        fileInputStream.mFile.mFile = 0;
        fileInputStream.mFile.mPositionLow = 0;
        fileInputStream.mFile.mPositionHigh = 0;
        fileInputStream.mFile.mSizeLow = 0;
        fileInputStream.mFile.mSizeHigh = 0;
        S_003D7C0C* s_003D7C0C = data_003D7C0C;
        field<s32>(&fileInputStream, 0x0) = (s32)s_003D7C0C;
        field<s32>(&fileInputStream, field<s32>(s_003D7C0C, -0x30)) = data_003D7C18;
        s32 pathLength = mbstowcs(NULL, "$CFLRES:/CFL_Res.dat", 0) + 1;
        if ((u32)pathLength > 0x106) pathLength = 0x106;
        mbstowcs((const char16*)path, "$CFLRES:/CFL_Res.dat", pathLength);
        fileInputStream.mFile.mSizeLow = 0;
        fileInputStream.mFile.mSizeHigh = 0;
        fileInputStream.mFile.mPositionLow = 0;
        fileInputStream.mFile.mPositionHigh = 0;
        s32 v7 = fileInputStream.mFile.tryOpen((const char16*)path, 1);
        s32 v9 = v7;
        if ((v7 >> 0x1F) + 1 != 0) {
            s32 v10 = fileInputStream.mFile.tryGetSize((s64*)b40);
            if ((s32)((u32)v10 >> 0x1F) != 0) nn::applet::handleFailedResult(v10);
            s32 size = field<s32>(b40, 0x0);
            s32 v15 = fileInputStream.mFile.tryRead(&b38, buffer, size);
            v9 = v15;
            if ((v15 >> 0x1F) + 1 == 0) {
                if ((fileInputStream.mFile.mFile & ~1) == 0) goto L48;
            } else {
                s32 readSize = b38;
                if (readSize == size) {
                    result = 0;
                    if ((fileInputStream.mFile.mFile & ~1) == 0) goto L48;
                } else if ((fileInputStream.mFile.mFile & ~1) == 0) {
                    goto L48;
                }
            }
            nn::fs::closeFile((void*)(fileInputStream.mFile.mFile & ~1));
            fileInputStream.mFile.mFile = 0;
        }
    L48:;
        s32 v20 = (u32)v9 >> 0x1E & 1;
        s32 v21 = (u32)v9 >> 0x1F;
        s32 v22 = v9;
        if (v21 != 0) nn::applet::handleFailedResult(v22);
        if ((fileInputStream.mFile.mFile & ~1) != 0) {
            nn::fs::closeFile((void*)(fileInputStream.mFile.mFile & ~1));
            fileInputStream.mFile.mFile = 0;
        }
    }
    return (CflResult)result;
}

CflResult cfl::makeIcon(s32 texture, CflDataSource source, void* data, s32 index, s32 expression, cfl::IconDesc* desc)
{
    cfl::CharInfo charInfo;
    CflResult result = cfl::getCharInfo(&charInfo, source, data, index);
    if (result == cCflResult_Success) {
        if (!cfl::isResourceOnMemory()) return cCflResult_NotInitialized;
        s32 isReplaced = cfl::replaceRestrictedMii(&charInfo);
        cfl::renderIcon(texture, &charInfo, expression, desc);
        if (isReplaced == 0 && source != cCflDataSource_Official && source != cCflDataSource_Default) cfl::addRecentMii(&charInfo);
    }
    return result;
}

CflResult cfl::drawIcon(s32 texture, cfl::CharModel* model, s32 expression, cfl::IconDesc* desc)
{
    s32 b174[84];
    s32 backgroundColor;
    if (!model || !model->mMaskTextures[expression]) return cCflResult_InvalidParam;
    if (texture == 0) {
        glGetTexParameteriv(0xDE1, 0x6790, (s32*)((s32)b174 + 0x2C));
        texture = field<s32>(b174, 0x2C);
    }
    s32 format = desc->mFormat;
    u16 width = desc->mWidth;
    u16 height = desc->mHeight;
    s32 address = (u32)nngxGetPhysicalAddr((void*)texture) >> 3;
    copy<4>((void*)((s32)b174 + 16), (void*)cCflRenderTargetCommand);
    copy<4>((void*)((s32)b174 + 32), (void*)data_003A8110);
    field<s32>(b174, 0x18) = address;
    field<s32>(b174, 0x10) = (format - 0x8000 != 0x58 ? 0 : 2) | (format - 0x8000 == 0x56 ? 4 : (format - 0x8056 == 1 ? 2 : (format - 0x8056 == 2 ? 0 : 3))) << 16;
    s32 v5 = (height << 0xC) - 0x1000 | width | 0x1000000;
    field<s32>(b174, 0x20) = v5;
    field<s32>(b174, 0x28) = v5;
    nngxAddCmdlist((void*)((s32)b174 + 16), 32, true);
    cfl::setViewport(desc->mWidth, desc->mHeight);
    s32 backgroundType = desc->mBackgroundType;
    if (backgroundType != 2) {
        if (backgroundType == 1) {
            backgroundColor = desc->mBackgroundColor;
        } else {
            s32 favoriteColor = model->mWork->mCharInfo.mFavoriteColor;
            if (favoriteColor > 0xB) favoriteColor = 0xB;
            backgroundColor = sCflFavoriteColors[favoriteColor];
        }
        cfl::drawBackground(desc->mWidth, desc->mHeight, backgroundColor & 0xFFFFFF, true);
    }
    cfl::makeIconCamera((sead::Matrix44f*)((s32)b174 + 0x110), (sead::Matrix34f*)((s32)b174 + 0xE0), desc->mWidth, desc->mHeight);
    cfl::setProjectionMatrix((sead::Matrix44f*)((s32)b174 + 0x110));
    memcpy((void*)((s32)b174 + 0x30), model, 0xB0);
    s32 prevExpression = field<s32>(b174, 0x90);
    s32 maskTexture = field<s32>(b174, expression * 4 + 0xA0);
    if (maskTexture != 0 && prevExpression != expression) {
        s32 work = field<s32>(b174, 0x9C);
        if (field<s32>(work, 0x734) != 0) field<s32>(field<s32>(work, 0x734), 0x0) = (u32)nngxGetPhysicalAddr((void*)field<s32>(maskTexture, 0x28)) >> 3;
        field<s32>(b174, 0x90) = expression;
    }
    if (sCflNormalRegister == sCflPositionRegister) {
        cfl::setModelMatrix((cfl::CharModel*)((s32)b174 + 0x30), (sead::Matrix34f*)((s32)b174 + 0xE0), (sead::Matrix34f*)((s32)b174 + 0xE0));
    } else {
        nn::math::MTX34Inverse((sead::Matrix34f*)b174, (sead::Matrix34f*)((s32)b174 + 0xE0));
        nn::math::MTX34Transpose((sead::Matrix34f*)b174, (sead::Matrix34f*)b174);
        cfl::setModelMatrix((cfl::CharModel*)((s32)b174 + 0x30), (sead::Matrix34f*)((s32)b174 + 0xE0), (sead::Matrix34f*)b174);
    }
    s32 v25 = (s32)desc & ~0xFF | field<u8>(desc, 0x10);
    cfl::setTextureMatrix((sead::Matrix34f*)data_003A80A0, true);
    nngxAddCmdlist((void*)data_003A7D70, 0xA0, true);
    nngxAddCmdlist((u8)v25 != 0 ? (void*)data_003A7E20 : (void*)data_003A7E10, 16, true);
    s32 callback = desc->mCallback;
    if (callback != 0) ((void (*)(s32))callback)(desc->mCallbackArg);
    if (!desc->mIsOnlyTranslucent) {
        cfl::setModelViewMatrix((sead::Matrix34f*)((s32)b174 + 0x30), (sead::Matrix34f*)((s32)b174 + 0x60), true);
        s32 v36 = field<s32>(b174, 0x9C);
        u8 v37 = field<u8>(v36, 0x6A0);
        s32 v38 = field<s32>(v36, 0x6A8);
        field<s32>(b174, 0x0) = 0;
        field<s32>(b174, 0x4) = v37;
        nngxUseSavedCmdlist(field<s32>(v36, 0x694), 0, field<s32>(v36, 0x69C), field<s32>(v36, 0x6A4), v38, field<s32>(b174, 0x0), field<s32>(b174, 0x4));
        glGetError();
        glGetError();
    }
    cfl::setModelViewMatrix((sead::Matrix34f*)((s32)b174 + 0x30), (sead::Matrix34f*)((s32)b174 + 0x60), true);
    s32 v47 = field<s32>(b174, 0x9C);
    u8 v48 = field<u8>(v47, 0x6BC);
    s32 v49 = field<s32>(v47, 0x6C4);
    field<s32>(b174, 0x0) = 0;
    field<s32>(b174, 0x4) = v48;
    nngxUseSavedCmdlist(field<s32>(v47, 0x6B0), 0, field<s32>(v47, 0x6B8), field<s32>(v47, 0x6C0), v49, field<s32>(b174, 0x0), field<s32>(b174, 0x4));
    glGetError();
    glGetError();
    cfl::Manager* manager = cfl::getManager();
    if (manager->mDrawEndCallback != 0) {
        cfl::Manager* manager2 = cfl::getManager();
        ((void (*)())manager2->mDrawEndCallback)();
    }
    s32 prevMaskTexture = field<s32>(b174, prevExpression * 4 + 0xA0);
    if (prevMaskTexture != 0 && field<s32>(b174, 0x90) != prevExpression) {
        s32 v59 = field<s32>(b174, 0x9C);
        if (field<s32>(v59, 0x734) != 0) field<s32>(field<s32>(v59, 0x734), 0x0) = (u32)nngxGetPhysicalAddr((void*)field<s32>(prevMaskTexture, 0x28)) >> 3;
        field<s32>(b174, 0x90) = prevExpression;
    }
    return cCflResult_Success;
}

CflResult cfl::getUnwrappedStoreData(cfl::StoreData* data, cfl::UnwrapWork* work, s32 packIndex, s32 index)
{
    s32 result;
    s32 v;
    if (data) {
        v = packIndex;
        result = 2;
        if (!work) return (CflResult)result;
    } else {
        v = packIndex;
        result = 2;
        if (!data) return (CflResult)result;
    }
    result = 1;
    if (cfl::isInitialized()) {
        s32 v3 = v + ((u32)(v >> 0x1F) >> 0x1B);
        result = 8;
        if ((s32)(work->mFinishedFlags[(v3 >> 5)] & lsl(1, v - (v3 & ~0x1F))) != 0) {
            u8 numPerPack = work->mNumPerPack;
            u16 v4 = work->mOwnIndex;
            s32 v5 = v;
            s32 slot = 0;
            if (v4 != v5) {
                if (v4 <= (u32)v5) v = (u16)(v - 1);
                slot = v;
            }
            s32 packAddress = (numPerPack * 0x60 + 0x18) * slot + work->mBuffer;
            void* storeData = (void*)(packAddress + index * 0x60 + 0x18);
            s32 v8 = index + ((u32)(index >> 0x1F) >> 0x1B);
            if ((field<s32>(packAddress, (v8 >> 5) * 4 + 0x4) & lsl(1, index - (v8 & ~0x1F))) != 0 && cfl::isStoreDataValid((cfl::StoreData*)storeData)) {
                memcpy(data, storeData, 0x60);
                result = 0;
            }
        }
    }
    return (CflResult)result;
}

// Miis are 256 times as large as the units they are shown in.
sead::Matrix34f* cfl::setModelMatrix(cfl::CharModel* model, sead::Matrix34f* modelMatrix, sead::Matrix34f* normalMatrix)
{
    nn::math::MTX34Copy(&model->mModelMatrix, modelMatrix);
    nn::math::MTX34Copy(&model->mNormalMatrix, normalMatrix);
    model->mModelMatrix.m[0][0] *= 0.00390625f;
    model->mNormalMatrix.m[0][0] *= 0.00390625f;
    model->mModelMatrix.m[0][1] *= 0.00390625f;
    model->mNormalMatrix.m[0][1] *= 0.00390625f;
    model->mModelMatrix.m[0][2] *= 0.00390625f;
    model->mNormalMatrix.m[0][2] *= 0.00390625f;
    model->mModelMatrix.m[1][0] *= 0.00390625f;
    model->mNormalMatrix.m[1][0] *= 0.00390625f;
    model->mModelMatrix.m[1][1] *= 0.00390625f;
    model->mNormalMatrix.m[1][1] *= 0.00390625f;
    model->mModelMatrix.m[1][2] *= 0.00390625f;
    model->mNormalMatrix.m[1][2] *= 0.00390625f;
    model->mModelMatrix.m[2][0] *= 0.00390625f;
    model->mNormalMatrix.m[2][0] *= 0.00390625f;
    model->mModelMatrix.m[2][1] *= 0.00390625f;
    model->mNormalMatrix.m[2][1] *= 0.00390625f;
    model->mModelMatrix.m[2][2] *= 0.00390625f;
    model->mNormalMatrix.m[2][2] *= 0.00390625f;
    return &model->mNormalMatrix;
}

s32 cfl::setShader(s32 program, s32 projectionUniform, s32 positionUniform, s32 normalUniform, s32 textureUniform, s32 a5, s32 positionAttribute, s32 normalAttribute, s32 texCoordAttribute, s32 textureUnit)
{
    s32 b3048;
    s32 b2048;
    s32 b1048;
    s32 b54;
    s32 b50;
    s32 b4c;
    s32 b48;
    s32 b44;
    s32 b40;
    s32 b3c;
    s32 b38;
    sCflShader.mProjectionUniform = projectionUniform;
    sCflShader.mPositionUniform = positionUniform;
    sCflShader.mProgram = program;
    sCflShader.mNormalUniform = normalUniform;
    sCflShader.mTextureUniform = textureUniform;
    data_004244C0 = positionAttribute;
    data_004244C4 = normalAttribute;
    data_004244C8 = texCoordAttribute;
    b38 = 0;
    b3c = 0;
    b40 = 0;
    b44 = 0;
    getUniformRegister(projectionUniform, &b48, &b4c, &b38, &b50, &b54);
    getUniformRegister(positionUniform, &b1048, &b4c, &b3c, &b50, &b54);
    getUniformRegister(normalUniform, &b2048, &b4c, &b40, &b50, &b54);
    getUniformRegister(textureUniform, &b3048, &b4c, &b44, &b50, &b54);
    s32 v = getVertexAttributeRegister(program, positionAttribute);
    s32 v2 = getVertexAttributeRegister(program, normalAttribute);
    s32 vertexAttributeRegister = getVertexAttributeRegister(program, texCoordAttribute);
    s32 v3 = b3c;
    s32 v4 = b44;
    s32 v5 = b40;
    sCflProjectionRegister = b38;
    sCflPositionRegister = v3;
    sCflNormalRegister = v5;
    sCflTextureRegister = v4;
    sIsCflUniformReversed = a5;
    data_004244EC = vertexAttributeRegister;
    data_004244F0 = 0;
    data_004244E0 = 3;
    data_004244E4 = v;
    data_004244E8 = v2;
    data_004244CC = textureUnit;
    data_004244F4 = 0;
    if (textureUnit - 0x8000 == 0x4C0) {
        data_004244F8 = 3;
        return textureUnit;
    }
    s32 v6 = textureUnit - 0x8400 != 0xC1 ? 5 : 4;
    data_004244F8 = v6;
    return v6;
}

CflResult cfl::unwrap(cfl::UnwrapWork* work, cfl::WrappedPack* pack, s32 packIndex)
{
    CflResult v = cfl::unwrapAsync(work, pack, packIndex, true);
    if (v != cCflResult_Busy) return v;
    return cfl::waitAsync();
}

// Encrypts a Mii for sending; its favorite flag stays here.
CflResult cfl::wrap(cfl::WrappedPack* pack, s32 index, CflDataSource source, void* data, s32 dataIndex)
{
    cfl::StoreData storeData;
    cfl::MiiDataOfficial miiDataOfficial;
    cfl::CharInfo charInfo;
    CflResult result = cCflResult_InvalidParam;
    if (pack && pack->mNum > (u32)index && (source == cCflDataSource_Official || source == cCflDataSource_Default || source == cCflDataSource_StoreDataOfficial || source == cCflDataSource_StoreData)) {
        s32 v2 = index + ((u32)(index >> 0x1F) >> 0x1B);
        s32 flagWord = (s32)((u8*)pack + (v2 >> 5) * 4);
        s32 flag = lsl(1, index - (v2 & ~0x1F));
        field<s32>(flagWord, 0x4) &= ~flag;
        if (!cfl::isInitialized()) {
            result = cCflResult_NotInitialized;
        } else {
            result = cfl::getCharInfo(&charInfo, source, data, dataIndex);
            if (result == cCflResult_Success) {
                cfl::packCharInfo(&miiDataOfficial, &miiDataOfficial.mCreatorName[0], &charInfo, true);
                miiDataOfficial.mPersonal &= ~0x4000;
                if (&storeData != &miiDataOfficial) memcpy(&storeData, &miiDataOfficial, 0x5C);
                field<u16>(&storeData, 0x5C) = 0;
                cfl::setCrc16(0, &storeData, 0x60);
                cfl::encryptStoreData((u8*)pack + index * 112 + 0x18, &storeData);
                field<s32>(flagWord, 0x4) |= flag;
            }
        }
    }
    return result;
}

void cfl::addRecentMii(cfl::CharInfo* charInfo)
{
    cfl::MiiDataCore miiDataCore;
    cfl::packCharInfo(&miiDataCore, NULL, charInfo, false);
    cfl::addRecentMiiData(&miiDataCore);
}

bool cfl::addRecentMiiData(cfl::MiiDataCore* data)
{
    cfl::CreateID createID;
    s32 dataIndex;
    s32 orderIndex;
    s32 isFailed = 1;
    bool v3 = cfl::isInitialized();
    if (v3) {
        cfl::Database* sCflDatabase2 = sCflDatabase;
        if (sCflDatabase2) {
            s32 isReady = 0;
            bool v5 = cfl::isSuspended(1);
            if (!v5 && !cfl::isSuspended(0)) isReady = 1;
            if (isReady != 0) {
                bool v7 = cfl::isCreateIDValid(&data->mCreateID);
                if (v7 && cfl::isNormalMii(&data->mCreateID) && !cfl::isAuthorIDEmpty(&data->mAuthorID) && !cfl::isOwnAuthorID(&data->mAuthorID)) {
                    s32 isDefaultMii = 0;
                    if (&data->mCreateID) {
                        s32 i = 0;
                        for (;;) {
                            cfl::getDefaultMiiCreateID(&createID, i, 0, 0);
                            bool v12 = cfl::isCreateIDEqual(&createID, &data->mCreateID);
                            if (v12) break;
                            i++;
                            if (i >= 6) goto L39;
                        }
                        isDefaultMii = 1;
                    }
                L39:;
                    if (isDefaultMii == 0 && !cfl::findOfficialMii(NULL, &data->mCreateID)) {
                        for (s32 j = 0; sCflDatabase2->mRecentNum > j; j++) {
                            dataIndex = sCflDatabase2->mRecentOrder[j];
                            bool v14 = cfl::isCreateIDEqual(&sCflDatabase2->mRecentData[dataIndex].mCreateID, &data->mCreateID);
                            if (v14) goto L57;
                        }
                        dataIndex = -1;
                    L57:;
                        if (dataIndex == -1) {
                            if (sCflDatabase2->mRecentNum < 0x64) {
                                for (dataIndex = 0; dataIndex < 0x64; dataIndex++) {
                                    bool v16 = cfl::isCreateIDEmpty(&sCflDatabase2->mRecentData[dataIndex].mCreateID);
                                    if (v16) goto L69;
                                }
                            }
                            dataIndex = -1;
                        L69:;
                            if (dataIndex == -1) {
                                s32 recentNum = sCflDatabase2->mRecentNum;
                                dataIndex = sCflDatabase2->mRecentOrder[0];
                                if (recentNum > 0) {
                                    sCflDatabase2->mRecentNum = recentNum - 1;
                                    if (recentNum - 1 > 0) {
                                        u8* p = &sCflDatabase2->mRecentOrder[0];
                                        s32 v18 = (s32)((u8*)sCflDatabase2 + 0xC827);
                                        if ((recentNum - 1 & 1) != 0) {
                                            u8 p2 = p[1];
                                            p = &p[1];
                                            field<u8>(v18, 0x1) = p2;
                                            v18++;
                                        }
                                        s32 recentNum2 = sCflDatabase2->mRecentNum;
                                        u8 p3 = p[1];
                                        s32 v19 = recentNum2 >> 1;
                                        if (v19 != 0) {
                                            do {
                                                u8 p4 = p[2];
                                                p = &p[2];
                                                field<u8>(v18, 0x1) = p3;
                                                p3 = p[1];
                                                v19--;
                                                field<u8>(v18, 0x2) = p4;
                                                v18 += 2;
                                            } while (v19 != 0);
                                        }
                                    }
                                    sCflDatabase2->mRecentOrder[sCflDatabase2->mRecentNum] = 0;
                                }
                            }
                        }
                        memcpy(&sCflDatabase2->mRecentData[dataIndex], data, 0x48);
                        s32 recentNum3 = sCflDatabase2->mRecentNum;
                        s32 v21 = recentNum3 <= 0 ? 0 : recentNum3 & 1;
                        for (orderIndex = 0; orderIndex < v21; orderIndex++) {
                            if (sCflDatabase2->mRecentOrder[orderIndex] == dataIndex) goto LA9;
                        }
                        orderIndex = v21;
                        if (recentNum3 > v21) {
                            for (;;) {
                                s32 v22 = (s32)((u8*)sCflDatabase2 + orderIndex + 0xC820);
                                if (field<u8>(v22, 0x8) == dataIndex) goto LA9;
                                if (field<u8>(v22, 0x9) == dataIndex) break;
                                orderIndex += 2;
                                if (recentNum3 <= orderIndex) goto LA8;
                            }
                            orderIndex++;
                            goto LA9;
                        }
                    LA8:;
                        orderIndex = -1;
                    LA9:;
                        if (orderIndex == -1) {
                            if (recentNum3 < 0x64) goto LDF;
                            sCflDatabase2->mRecentNum = recentNum3 - 1;
                            if (recentNum3 - 1 > 0) {
                                u8* p6 = &sCflDatabase2->mRecentOrder[0];
                                s32 v23 = (s32)((u8*)sCflDatabase2 + 0xC827);
                                if ((recentNum3 - 1 & 1) != 0) {
                                    u8 p62 = p6[1];
                                    p6 = &p6[1];
                                    field<u8>(v23, 0x1) = p62;
                                    v23++;
                                }
                                s32 recentNum4 = sCflDatabase2->mRecentNum;
                                u8 p63 = p6[1];
                                s32 v24 = recentNum4 >> 1;
                                if (v24 != 0) {
                                    do {
                                        u8 p64 = p6[2];
                                        p6 = &p6[2];
                                        field<u8>(v23, 0x1) = p63;
                                        p63 = p6[1];
                                        v24--;
                                        field<u8>(v23, 0x2) = p64;
                                        v23 += 2;
                                    } while (v24 != 0);
                                }
                            }
                        } else {
                            if (orderIndex < 0 || recentNum3 <= orderIndex) goto LDF;
                            s32 moveNum = recentNum3 - orderIndex - 1;
                            sCflDatabase2->mRecentNum = recentNum3 - 1;
                            if (moveNum > 0) {
                                s32 v26 = (s32)((u8*)sCflDatabase2 + orderIndex + 0xC820);
                                s32 v27 = v26 + 8;
                                s32 v28 = v26 + 7;
                                if ((moveNum & 1) != 0) {
                                    u8 v29 = field<u8>(v27, 0x1);
                                    v27++;
                                    field<u8>(v28, 0x1) = v29;
                                    v28++;
                                }
                                u8 v30 = field<u8>(v27, 0x1);
                                s32 v31 = sCflDatabase2->mRecentNum - orderIndex;
                                s32 v32 = v31 >> 1;
                                if (v32 != 0) {
                                    do {
                                        u8 v33 = field<u8>(v27, 0x2);
                                        v27 += 2;
                                        field<u8>(v28, 0x1) = v30;
                                        v30 = field<u8>(v27, 0x1);
                                        v32--;
                                        field<u8>(v28, 0x2) = v33;
                                        v28 += 2;
                                    } while (v32 != 0);
                                }
                            }
                        }
                        sCflDatabase2->mRecentOrder[sCflDatabase2->mRecentNum] = 0;
                    LDF:;
                        sCflDatabase2->mRecentOrder[sCflDatabase2->mRecentNum] = dataIndex;
                        sCflDatabase2->mRecentNum++;
                        sCflDatabase2->mIsRecentChanged = true;
                    }
                }
                isFailed = 0;
            }
        }
    }
    return isFailed;
}

void cfl::getDefaultMiiCreateID(cfl::CreateID* id, s32 index, s32 a2, s32 a3)
{
    if (index >= 6) return;
    memcpy(id, (void*)data_003A7A5E, 0xA);
    field<u8>(id, 0x3) = index;
}

s32 cfl::countBits16(s32 bits)
{
    s32 i = 0;
    s32 v = i;
    s32 j = 16;
    do {
        if ((bits & lsl(1, v)) != 0) i++;
        j--;
        v++;
    } while (j != 0);
    return i;
}

void cfl::makeIconCamera(sead::Matrix44f* projection, sead::Matrix34f* view, s32 width, s32 height)
{
    f32 b40;
    f32 b3c;
    sead::Vector3f target;
    sead::Vector3f up;
    sead::Vector3f eye;
    f32 aspect = (f32)width / (f32)height;
    f32 halfHeight = 43.2f;
    if (width < height) halfHeight = halfHeight / aspect;
    nw::math::SinCosFIdx(&b3c, &b40, atan2F(halfHeight, 500.0f) * 360.0f * 0.15915494f * 2.0f * 2.0f * 3.1415927f * 0.0027777778f * 0.5f * 40.743664f);
    f32 scale = b40 / b3c;
    projection->m[1] = 0.0f;
    projection->m[2] = 0.0f;
    projection->m[3] = 0.0f;
    projection->m[4] = 0.0f;
    projection->m[6] = 0.0f;
    projection->m[7] = 0.0f;
    projection->m[8] = 0.0f;
    projection->m[9] = 0.0f;
    projection->m[12] = 0.0f;
    projection->m[13] = 0.0f;
    projection->m[14] = -1.0f;
    projection->m[15] = 0.0f;
    projection->m[0] = scale / aspect;
    projection->m[5] = scale;
    projection->m[10] = 3.5f;
    projection->m[11] = 1750.0f;
    copy<3>(&eye, (void*)data_003A854C);
    copy<3>(&up, (void*)data_003A8558);
    copy<3>(&target, (void*)data_003A8564);
    cfl::convertCoordinate(&eye);
    cfl::convertCoordinate(&up);
    cfl::convertCoordinate(&target);
    f32 x19 = eye.x;
    f32 y = eye.y;
    f32 directionX = x19 - target.x;
    f32 z = eye.z;
    f32 directionY = y - target.y;
    f32 y2 = up.y;
    f32 z2 = up.z;
    f32 directionZ = z - target.z;
    f32 x23 = up.x;
    f32 directionScale = 1.0f / __builtin_sqrtf(directionX * directionX + directionY * directionY + directionZ * directionZ);
    f32 rightX = y2 * (directionZ * directionScale) - z2 * (directionY * directionScale);
    f32 rightY = z2 * (directionX * directionScale) - x23 * (directionZ * directionScale);
    f32 rightZ = x23 * (directionY * directionScale) - y2 * (directionX * directionScale);
    f32 rightScale = 1.0f / __builtin_sqrtf(rightX * rightX + rightY * rightY + rightZ * rightZ);
    view->m[0][0] = rightX * rightScale;
    view->m[0][1] = rightY * rightScale;
    view->m[0][2] = rightZ * rightScale;
    f32 upX = directionY * directionScale * (rightZ * rightScale) - directionZ * directionScale * (rightY * rightScale);
    f32 upY = directionZ * directionScale * (rightX * rightScale) - directionX * directionScale * (rightZ * rightScale);
    f32 upZ = directionX * directionScale * (rightY * rightScale) - directionY * directionScale * (rightX * rightScale);
    view->m[1][0] = upX;
    view->m[1][1] = upY;
    view->m[1][2] = upZ;
    view->m[2][0] = directionX * directionScale;
    view->m[2][1] = directionY * directionScale;
    view->m[2][2] = directionZ * directionScale;
    view->m[0][3] = -(z * (rightZ * rightScale) + (x19 * (rightX * rightScale) + y * (rightY * rightScale)));
    view->m[1][3] = -(z * upZ + (x19 * upX + y * upY));
    view->m[2][3] = -(z * (directionZ * directionScale) + (x19 * (directionX * directionScale) + y * (directionY * directionScale)));
}

void cfl::initCharModel(cfl::CharModel* model, cfl::CharInfo* charInfo, s32 memoryArea, cfl::CharModelWork* work, s32 resolution, s32 expressionFlags, s32 modelFlags)
{
    s32 b134[64];
    s32 textureSize;
    nngxAddCmdlist((void*)data_003A7E50, 0x30, true);
    nngxAddCmdlist((void*)data_003A7E80, 0x30, true);
    model->unk64 = 0;
    model->mTextureFilter = 0x2701;
    model->mWork = work;
    memcpy(&work->mCharInfo, charInfo, 0x120);
    work->mMemoryArea = memoryArea;
    work->unk680 = work;
    work->mExpressionFlags = expressionFlags;
    work->mModelFlags = modelFlags;
    s32 textureMemory = (s32)((u8*)work + 0x780);
    s32 i = 0;
    work->mResolution = resolution;
    for (s32 j = 16; j != 0; j--) {
        s32 v7 = expressionFlags & lsl(1, i);
        f32* p2 = &model->mModelMatrix.m[0][i];
        i++;
        if (v7 == 0) {
            p2[28] = 0.0f;
        } else {
            p2[28] = flt(textureMemory);
            textureMemory += 0x34;
        }
    }
    if (resolution != 0x100) {
        if (resolution > 0x100) {
            if (resolution == 0x1E0) goto L43;
            if (resolution == 0x200) {
                textureSize = 0x200;
                goto L40;
            }
            if (resolution == 0x400) {
                textureSize = 0x400;
                goto L40;
            }
        } else if (resolution != 64 && resolution != 0x60 && (resolution == 128 || resolution == 0xE0)) {
            textureSize = 128;
            goto L40;
        }
        textureSize = 64;
        goto L40;
    }
L43:;
    textureSize = 0x100;
L40:;
    s32 isExpressionFound = 0;
    s32 expression = isExpressionFound;
    do {
        if ((expressionFlags & lsl(1, expression)) != 0) {
            cfl::initTexture(model->mMaskTextures[expression], textureSize, textureSize, 1, 0, 0, 0xA, NULL, 0x10000, false);
            if (isExpressionFound == 0) {
                isExpressionFound = 1;
                model->mExpression = expression;
            }
        }
        expression++;
    } while (expression < 16);
    cfl::drawMaskTextures((u8*)b134, charInfo, model, resolution);
    cfl::initShapes(work, (u8*)b134);
    cfl::makeDrawCommands(model);
}

bool cfl::isOwnAuthorID(cfl::AuthorID* id)
{
    cfl::AuthorID* authorID = cfl::getOwnAuthorID();
    if (id->mValue[0] != authorID->mValue[0] || id->mValue[1] != authorID->mValue[1] || id->mValue[2] != authorID->mValue[2] || id->mValue[3] != authorID->mValue[3]) return false;
    return true;
}

bool cfl::isAuthorIDEmpty(cfl::AuthorID* id)
{
    if (!id || id->mValue[0] != 0 || id->mValue[1] != 0 || id->mValue[2] != 0 || id->mValue[3] != 0) return false;
    return true;
}

void cfl::renderIcon(s32 texture, cfl::CharInfo* charInfo, s32 expression, cfl::IconDesc* desc)
{
    s32 bd4[45];
    s32 resolution;
    s32 targetTexture = texture;
    if (targetTexture == 0) {
        glGetTexParameteriv(0xDE1, 0x6790, (s32*)bd4);
        targetTexture = bd4[0];
    }
    if ((desc->mWidth > 128 || desc->mHeight > 128) && cfl::isLargeIcon()) {
        resolution = 0x100;
    } else {
        resolution = desc->mWidth > 64 || desc->mHeight > 64 ? 128 : 64;
    }
    bool v5 = cfl::isHighResolution();
    if (v5) {
        if ((desc->mWidth > 0x200 || desc->mHeight > 0x200) && cfl::isLargeIcon()) {
            resolution = 0x400;
        } else if (desc->mWidth > 0x100 || desc->mHeight > 0x100) {
            resolution = 0x200;
        }
    }
    s32 textureNum = cfl::countBits16(lsl(1, expression));
    void* workBuffer = cfl::allocate((textureNum * 0x34 + 0x1F & ~0x1F) + 0x780, 32);
    cfl::initCharModel((cfl::CharModel*)&bd4[1], charInfo, 0x10000, (cfl::CharModelWork*)workBuffer, resolution, lsl(1, expression), 0x10000000);
    s32 v11 = bd4[expression + 29];
    if (v11 != 0 && bd4[25] != expression) {
        s32 v12 = bd4[28];
        if (field<s32>(v12, 0x734) != 0) field<s32>(field<s32>(v12, 0x734), 0x0) = (u32)nngxGetPhysicalAddr((void*)field<s32>(v11, 0x28)) >> 3;
        bd4[25] = expression;
    }
    cfl::drawIcon(targetTexture, (cfl::CharModel*)&bd4[1], expression, desc);
    nngxSplitDrawCmdlist();
    glGetError();
    nngxRunCmdlist();
    nngxWaitCmdlistDone();
    nngxClearCmdlist();
    glGetError();
    cfl::deleteCharModel((cfl::CharModel*)&bd4[1]);
    cfl::deallocate(workBuffer);
}

CflResult cfl::mountDatabase()
{
    if (!sIsCflDatabaseMounted) {
        s32 v = nn::fs::mountSharedExtSaveData("$CFLDB:");
        if ((v & (s32)0x80000000) < 0) {
            if ((s32)((u32)v >> 0x1F) != 0) nn::applet::handleFailedResult(v);
            return cCflResult_FileError;
        }
        sIsCflDatabaseMounted = true;
    }
    return cCflResult_Success;
}

// Miis from blocked users and special ones from other regions look like a default Mii instead.
// A Mii may be bound to the consoles of one region.
static bool isUsableInRegion(s32 regionMove)
{
    enum { cRegionMove_All = 0, cRegionMove_Japan = 1, cRegionMove_America = 2, cRegionMove_Europe = 3 };
    enum { cRegion_Japan = 0, cRegion_America = 1, cRegion_Europe = 2 };

    if (regionMove == cRegionMove_All) return true;
    const s32 region = nn::cfg::getRegion();
    switch (regionMove) {
    case cRegionMove_Japan:
        return region == cRegion_Japan;
    case cRegionMove_America:
        return region == cRegion_America;
    case cRegionMove_Europe:
        return region == cRegion_Europe;
    }
    return true;
}

static bool isBlocked(const cfl::AuthorID* id)
{
    if (cfl::isOwnAuthorID((cfl::AuthorID*)id)) return false;
    cfl::AuthorID authorID;
    cfl::copyAuthorID(&authorID, (cfl::AuthorID*)id);
    return nn::ubl::isInBlockList(*(const s32*)&authorID.mValue[0], *(const s32*)&authorID.mValue[2]);
}

// Puts a default Mii without a name of its own in the place of one that may not be shown: special ones, and those of blocked players.
bool cfl::replaceRestrictedMii(cfl::CharInfo* charInfo)
{
    enum { cGender_Female = 1 };

    const bool isSpecial = cfl::isCreateIDValid(&charInfo->mCreateID) && !cfl::isNormalMii(&charInfo->mCreateID);
    if (isSpecial || !isBlocked(&charInfo->mAuthorID)) {
        if (!isSpecial) return false;
        if (sIsSpecialMiiAllowed && isUsableInRegion(charInfo->mRegionMove)) return false;
    }

    const u8 isFavorite = charInfo->mIsFavorite;
    const s32 roomIndex = charInfo->mRoomIndex;
    const s32 positionInRoom = charInfo->mPositionInRoom;
    cfl::CreateID createID = charInfo->mCreateID;
    cfl::AuthorID authorID = charInfo->mAuthorID;

    s32 index = ((const u8*)&createID)[3] % 3;                              // three of each gender
    if (charInfo->mGender == cGender_Female) index += 3;
    cfl::MiiDataOfficial* mii = cfl::getDefaultMii((cfl::DefaultMiiList*)&sDefaultMiiNum, index);
    cfl::unpackCharInfo(charInfo, mii, true, mii->mCreatorName);

    const u16* name = (const u16*)(isSpecial ? L"Mii" : L"???");
    cfl::copyString(charInfo->mName, (u16*)name, 11);
    if (!isSpecial) cfl::copyString(charInfo->mCreatorName, (u16*)name, 11);
    charInfo->mIsFavorite = isFavorite;
    charInfo->mRoomIndex = roomIndex;
    charInfo->mPositionInRoom = positionInRoom;
    cfl::copyCreateID(&charInfo->mCreateID, &createID);
    charInfo->mAuthorID = authorID;
    return true;
}

// The usage says which of the 16 x 16 fields of the mask texture have something on them.
void cfl::drawMaskTextures(u8* usage, cfl::CharInfo* charInfo, cfl::CharModel* model, s32 resolution)
{
    s32 b660[378];
    s32 v268;
    s32 v269;
    s32 v;
    s32 v475;
    void* p3;
    void* p5;
    void* p7;
    void* p9;
    void* p11;
    void* p13;
    field<s32>(b660, 0x5C8) = 0;
    field<s32>(b660, 0x5B4) = 0;
    field<s32>(b660, 0x5D0) = 0;
    field<s32>(b660, 0x528) = (s32)b660 + 0x5D8;
    field<s32>(b660, 0x5BC) = 0;
    field<s32>(b660, 0x53C) = (s32)b660 + 0x5BC;
    field<s32>(b660, 0x5A8) = 0;
    field<s32>(b660, 0x530) = (s32)b660 + 0x5D4;
    field<s32>(b660, 0x544) = (s32)b660 + 0x5B8;
    field<s32>(b660, 0x5D8) = 0;
    field<s32>(b660, 0x5CC) = 0;
    field<s32>(b660, 0x5C4) = 0;
    field<s32>(b660, 0x5B8) = 0;
    field<s32>(b660, 0x5B0) = 0;
    field<s32>(b660, 0x52C) = (s32)b660 + 0x5C0;
    field<s32>(b660, 0x538) = (s32)b660 + 0x5D8;
    field<s32>(b660, 0x540) = (s32)b660 + 0x5D0;
    field<s32>(b660, 0x554) = (s32)b660 + 0x5C0;
    field<s32>(b660, 0x558) = (s32)b660 + 0x5D8;
    field<s32>(b660, 0x5D4) = 0;
    field<s32>(b660, 0x568) = (s32)b660 + 0x5D8;
    field<s32>(b660, 0x5C0) = 0;
    field<s32>(b660, 0x5AC) = 0;
    field<s32>(b660, 0x534) = (s32)b660 + 0x5C0;
    field<s32>(b660, 0x54C) = (s32)b660 + 0x5C0;
    field<s32>(b660, 0x548) = (s32)b660 + 0x5CC;
    field<s32>(b660, 0x560) = (s32)b660 + 0x5D4;
    field<s32>(b660, 0x55C) = (s32)b660 + 0x5B4;
    field<s32>(b660, 0x574) = (s32)b660 + 0x5B4;
    field<s32>(b660, 0x57C) = (s32)b660 + 0x5B4;
    field<s32>(b660, 0x550) = (s32)b660 + 0x5C8;
    field<s32>(b660, 0x570) = (s32)b660 + 0x5D0;
    field<s32>(b660, 0x588) = (s32)b660 + 0x5C4;
    field<s32>(b660, 0x590) = (s32)b660 + 0x5C4;
    field<s32>(b660, 0x564) = (s32)b660 + 0x5B4;
    field<s32>(b660, 0x56C) = (s32)b660 + 0x5B4;
    field<s32>(b660, 0x584) = (s32)b660 + 0x5B4;
    field<s32>(b660, 0x59C) = (s32)b660 + 0x5B4;
    field<s32>(b660, 0x5A4) = (s32)b660 + 0x5B4;
    field<s32>(b660, 0x578) = (s32)b660 + 0x5CC;
    field<s32>(b660, 0x580) = (s32)b660 + 0x5C8;
    field<s32>(b660, 0x58C) = (s32)b660 + 0x5C0;
    field<s32>(b660, 0x594) = (s32)b660 + 0x5C0;
    field<s32>(b660, 0x598) = (s32)b660 + 0x5C4;
    field<s32>(b660, 0x5A0) = (s32)b660 + 0x5C4;
    field<s32>(b660, 0x524) = (s32)model->mWork;
    if (resolution != 0x100) {
        if (resolution > 0x100) {
            if (resolution == 0x1E0) goto LA1;
            if (resolution == 0x200) {
                v = 0x200;
                goto L5A;
            }
            if (resolution == 0x400) {
                v = 0x400;
                goto L5A;
            }
        } else if (resolution != 64 && resolution != 0x60 && (resolution == 128 || resolution == 0xE0)) {
            v = 128;
            goto L5A;
        }
        v = 64;
        goto L5A;
    }
LA1:;
    v = 0x100;
L5A:;
    s32 v2 = resolution == 0x60 ? 2 : (resolution == 0xE0 ? 3 : (resolution == 0x1E0 ? 4 : 1));
    field<s32>(b660, 0x520) = v2;
    s32 v3 = field<s32>(b660, 0x524);
    field<s32>(b660, 0x51C) = v2 < 2 ? 0 : 1;
    s32 v4 = field<s32>(v3, 0x68C);
    field<s32>(b660, 0x514) = (u32)(v4 & 0x40000000) >> 0x1E;
    field<s32>(b660, 0x510) = (u32)v4 >> 0x1F;
    s32 v5 = field<s32>(b660, 0x51C);
    s32 v6 = 1 & ~((u32)v4 >> 0x1C);
    field<s32>(b660, 0x518) = v6;
    s32 v7 = v6 | v5;
    if (v7 != 0) v7 = 1;
    field<s32>(b660, 0x50C) = v7;
    s32 v8 = (resolution & 32) != 0 ? 0x800 : 0;
    if ((resolution & 64) != 0) v8 += 0x2000;
    if ((resolution & 128) != 0) v8 += 0x8000;
    if ((resolution & 0x100) != 0) v8 += 0x20000;
    if ((resolution & 0x200) != 0) v8 += 0x80000;
    if ((resolution & 0x400) != 0) v8 += 0x200000;
    void* p = cfl::allocate(v8, 16);
    __aeabi_memclr(usage, 0x100);
    cfl::setTextureMatrix((sead::Matrix34f*)data_003A8080, true);
    field<s32>(b660, 0x508) = 0;
    field<s32>(b660, 0x5E0) = v + ((u32)(v >> 0x1F) >> 0x1C);
    field<s32>(b660, 0x5E4) = v + ((u32)(v >> 0x1F) >> 0x1D);
    field<s32>(b660, 0x5DC) = v * v << 1;
    do {
        cfl::Texture* maskTextures = model->mMaskTextures[field<s32>(b660, 0x508)];
        field<s32>(b660, 0x504) = (s32)maskTextures;
        if (maskTextures) {
            memcpy((void*)((s32)b660 + 0x3E4), charInfo, 0x120);
            s32 v15 = field<s32>(b660, 0x508);
            s32 v16 = v15 * 5;
            s32 v17 = (v16 << 2) + (s32)data_003A83A4;
            s32 v18 = field<s32>(v17, 0x8);
            s32 v19 = field<s32>(v17, 0xC);
            field<s32>(b660, 0x438) += field<s32>(v17, 0x10);
            s32 v20 = field<s32>(v17, 0x4);
            if (v20 >= 0) field<s32>(b660, 0x448) = v20;
            s32 v21 = ((s32*)&data_003A83A4)[v16];
            if (v21 >= 0) {
                s32 v22 = field<s32>(b660, 0x404);
                if (v21 != v22) {
                    u8 v23 = data_003A834C[v22];
                    field<s32>(b660, 0x404) = v21;
                    v18 = v18 + (32 - v23) - (32 - data_003A834C[v21]);
                }
            }
            if (v18 != 0) {
                s32 v24 = field<s32>(b660, 0x414);
                s32 v25 = v18 + v24;
                if (v18 + v24 < 0) {
                    v25 = 0;
                } else if (v25 > 7) {
                    v25 = 7;
                }
                field<s32>(b660, 0x414) = v25;
            }
            if (v19 != 0) {
                s32 v26 = field<s32>(b660, 0x430);
                s32 v27 = v26 + v19;
                if (v26 + v19 < 0) {
                    v27 = 0;
                } else if (v27 > 0xB) {
                    v27 = 0xB;
                }
                field<s32>(b660, 0x430) = v27;
            }
            s32 v28 = (s32)b660 + (field<s32>(b660, 0x508) << 3) + 0x528;
            if (field<s32>(field<s32>(v28, 0x0), 0x0) == 0) {
                s32 v29 = field<s32>(b660, 0x404);
                s32 v30 = cfl::readResource(NULL, cCflResourceKind_EyeTexture, v29);
                if (v30 <= 0) {
                    p3 = NULL;
                } else {
                    void* p4 = cfl::allocate(v30, 32);
                    p3 = p4;
                    cfl::readResource(p4, cCflResourceKind_EyeTexture, v29);
                }
                field<s32>(field<s32>(v28, 0x0), 0x0) = (s32)p3;
            }
            s32 v35 = field<s32>(b660, 0x508);
            if ((v35 == 0xC || v35 == 0xD || v35 == 0xE || v35 == 0xF) && field<s32>(b660, 0x5D8) == 0) {
                s32 eyeType = charInfo->mEyeType;
                s32 v36 = cfl::readResource(NULL, cCflResourceKind_EyeTexture, eyeType);
                if (v36 <= 0) {
                    p5 = NULL;
                } else {
                    void* p6 = cfl::allocate(v36, 32);
                    p5 = p6;
                    cfl::readResource(p6, cCflResourceKind_EyeTexture, eyeType);
                }
                field<s32>(b660, 0x5D8) = (s32)p5;
            }
            if (field<s32>(field<s32>(v28, 0x4), 0x0) == 0) {
                s32 v41 = field<s32>(b660, 0x448);
                s32 v42 = cfl::readResource(NULL, cCflResourceKind_MouthTexture, v41);
                if (v42 <= 0) {
                    p7 = NULL;
                } else {
                    void* p8 = cfl::allocate(v42, 32);
                    p7 = p8;
                    cfl::readResource(p8, cCflResourceKind_MouthTexture, v41);
                }
                field<s32>(field<s32>(v28, 0x4), 0x0) = (s32)p7;
            }
            if (field<s32>(b660, 0x5B0) == 0) {
                s32 v47 = field<s32>(b660, 0x420);
                s32 v48 = cfl::readResource(NULL, cCflResourceKind_EyebrowTexture, v47);
                if (v48 <= 0) {
                    p9 = NULL;
                } else {
                    void* p10 = cfl::allocate(v48, 32);
                    p9 = p10;
                    cfl::readResource(p10, cCflResourceKind_EyebrowTexture, v47);
                }
                field<s32>(b660, 0x5B0) = (s32)p9;
            }
            if (field<s32>(b660, 0x5AC) == 0) {
                s32 v53 = field<s32>(b660, 0x45C);
                s32 v54 = cfl::readResource(NULL, cCflResourceKind_MustacheTexture, v53);
                if (v54 <= 0) {
                    p11 = NULL;
                } else {
                    void* p12 = cfl::allocate(v54, 32);
                    p11 = p12;
                    cfl::readResource(p12, cCflResourceKind_MustacheTexture, v53);
                }
                field<s32>(b660, 0x5AC) = (s32)p11;
            }
            if (field<s32>(b660, 0x5A8) == 0) {
                s32 v59 = field<s32>(b660, 0x480);
                s32 v60 = cfl::readResource(NULL, cCflResourceKind_MoleTexture, v59);
                if (v60 <= 0) {
                    p13 = NULL;
                } else {
                    void* p14 = cfl::allocate(v60, 32);
                    p13 = p14;
                    cfl::readResource(p14, cCflResourceKind_MoleTexture, v59);
                }
                field<s32>(b660, 0x5A8) = (s32)p13;
            }
            s32 eyeType2 = field<s32>(b660, 0x404);
            cfl::TextureHead* textureHead = (cfl::TextureHead*)field<s32>(field<s32>(v28, 0x0), 0x0);
            s32 eyeType3 = eyeType2;
            cfl::TextureHead* textureHead2 = textureHead;
            if (field<s32>(b660, 0x508) != 0xC) {
                s32 v65 = field<s32>(b660, 0x508);
                if (v65 != 0xE) {
                    if (v65 != 0xD && v65 != 0xF) goto L167;
                    textureHead2 = (cfl::TextureHead*)field<s32>(b660, 0x5D8);
                    eyeType3 = charInfo->mEyeType;
                    goto L167;
                }
            }
            textureHead = (cfl::TextureHead*)field<s32>(b660, 0x5D8);
            eyeType2 = charInfo->mEyeType;
        L167:;
            cfl::initTextureFromData((cfl::Texture*)((s32)b660 + 0x19C), textureHead, 0x10000);
            cfl::initTextureFromData((cfl::Texture*)((s32)b660 + 0x1E8), textureHead2, 0x10000);
            cfl::initTextureFromData((cfl::Texture*)((s32)b660 + 0x234), (cfl::TextureHead*)field<s32>(b660, 0x5B0), 0x10000);
            cfl::initTextureFromData((cfl::Texture*)((s32)b660 + 0x280), (cfl::TextureHead*)field<s32>(b660, 0x5B0), 0x10000);
            cfl::initTextureFromData((cfl::Texture*)((s32)b660 + 0x2CC), (cfl::TextureHead*)field<s32>(field<s32>(v28, 0x4), 0x0), 0x10000);
            cfl::initTextureFromData((cfl::Texture*)((s32)b660 + 0x318), (cfl::TextureHead*)field<s32>(b660, 0x5AC), 0x10000);
            cfl::initTextureFromData((cfl::Texture*)((s32)b660 + 0x364), (cfl::TextureHead*)field<s32>(b660, 0x5AC), 0x10000);
            cfl::initTextureFromData((cfl::Texture*)((s32)b660 + 0x3B0), (cfl::TextureHead*)field<s32>(b660, 0x5A8), 0x10000);
            field<s32>(b660, 0x14C) = field<s32>(b660, 0x504);
            s32 v82 = 0;
            cfl::setRenderTarget((cfl::Texture**)((s32)b660 + 0x14C), v, v, true, 0, v82);
            if (field<s32>(field<s32>(b660, 0x504), 0x2C) == 0x10000 && (u32)v >= 0x400) {
                __aeabi_memclr((void*)field<s32>(field<s32>(b660, 0x504), 0x28), field<s32>(b660, 0x5DC));
                flushDataCache((void*)field<s32>(field<s32>(b660, 0x504), 0x28), field<s32>(b660, 0x5DC));
            }
            f32 x41 = (f32)v * 0.015625f;
            f32 x42 = (f32)field<s32>(b660, 0x418) * 0.88961464f;
            f32 x43 = 18.451523f + (f32)field<s32>(b660, 0x41C) * 1.0760943f;
            f32 x44 = 1.0f + (f32)field<s32>(b660, 0x40C) * 0.4f;
            s32 v89 = 32 - data_003A834C[field<s32>(b660, 0x404)] + field<s32>(b660, 0x414);
            f32 x45 = (f32)(s32)(v89 - (v89 + ((u32)(v89 >> 0x1F) >> 0x1B) & ~0x1F)) * 11.25f;
            f32 x46 = (f32)field<s32>(b660, 0x434) * 0.88961464f;
            f32 x47 = 16.549807f + (f32)field<s32>(b660, 0x438) * 1.0760943f;
            f32 x48 = 1.0f + (f32)field<s32>(b660, 0x428) * 0.4f;
            s32 v90 = 32 - data_003A838A[field<s32>(b660, 0x420)] + field<s32>(b660, 0x430);
            f32 x49 = x48 * 4.5f * (0.64f + (f32)field<s32>(b660, 0x42C) * 0.12f);
            s32 v91 = field<s32>(b660, 0x450);
            f32 x50 = x44 * 5.34375f * x41;
            f32 x51 = (f32)field<s32>(b660, 0x458);
            f32 x52 = x44 * 4.5f * (0.64f + (f32)field<s32>(b660, 0x410) * 0.12f) * x41;
            s32 v92 = eyeType2;
            s32 v93 = 0xE;
            if (v92 != v93) {
                v92 = eyeType2;
                v93 = 0x1A;
            }
            f32 x53 = (f32)(s32)(v90 - (v90 + ((u32)(v90 >> 0x1F) >> 0x1B) & ~0x1F)) * 11.25f;
            f32 x54 = 1.0f + (f32)v91 * 0.4f;
            f32 x55 = x54 * 4.5f * (0.64f + (f32)field<s32>(b660, 0x454) * 0.12f);
            f32 x56 = 31.763554f + (f32)field<s32>(b660, 0x46C) * 1.0760943f;
            f32 x57 = 1.0f + (f32)field<s32>(b660, 0x468) * 0.4f;
            f32 x58 = 17.766165f + (f32)field<s32>(b660, 0x488) * 1.7792293f;
            f32 x59 = 17.959862f + (f32)field<s32>(b660, 0x48C) * 1.0760943f;
            f32 x60 = 1.0f + (f32)field<s32>(b660, 0x484) * 0.4f;
            field<f32>(b660, 0x184) = (32.0f - x42) * x41;
            field<f32>(b660, 0x188) = x43 * x41;
            field<f32>(b660, 0x18C) = x50;
            f32 x61 = v92 == v93 && x52 < 12.0f ? 12.0f : x52;
            s32 v94 = eyeType3;
            s32 v95 = 0xE;
            if (v94 != v95) {
                v94 = eyeType3;
                v95 = 0x1A;
            }
            field<f32>(b660, 0x190) = x61;
            field<f32>(b660, 0x194) = x45;
            field<s32>(b660, 0x198) = 2;
            field<f32>(b660, 0x1D0) = (x42 + 32.0f) * x41;
            field<f32>(b660, 0x1D4) = x43 * x41;
            field<f32>(b660, 0x1D8) = x50;
            if (v94 == v95 && x52 < 12.0f) x52 = 12.0f;
            f32 x62 = x48 * 5.0625f * x41;
            field<f32>(b660, 0x1DC) = x52;
            field<f32>(b660, 0x1E0) = 360.0f - x45;
            field<s32>(b660, 0x1E4) = 1;
            field<f32>(b660, 0x21C) = (32.0f - x46) * x41;
            field<f32>(b660, 0x220) = x47 * x41;
            field<f32>(b660, 0x224) = x62;
            field<f32>(b660, 0x228) = x49 * x41;
            field<f32>(b660, 0x22C) = x53;
            field<s32>(b660, 0x230) = 2;
            field<f32>(b660, 0x268) = (x46 + 32.0f) * x41;
            field<f32>(b660, 0x26C) = x47 * x41;
            field<f32>(b660, 0x270) = x62;
            field<f32>(b660, 0x274) = x49 * x41;
            field<f32>(b660, 0x278) = 360.0f - x53;
            f32 x63 = x41 * 32.0f;
            field<s32>(b660, 0x27C) = 1;
            field<f32>(b660, 0x2B4) = x63;
            field<f32>(b660, 0x2B8) = (29.25885f + x51 * 1.0760943f) * x41;
            field<f32>(b660, 0x2BC) = x54 * 6.1875f * x41;
            s32 v96 = field<s32>(b660, 0x448);
            f32 x64 = x55 * x41;
            if ((v96 == 3 || v96 == 0xF || v96 == 0x13 || v96 == 0x14 || v96 == 0x15 || v96 == 0x17 || v96 == 0x19) && x64 < 12.0f) x64 = 12.0f;
            f32 x65 = x57 * 4.5f * x41;
            f32 x66 = x57 * 9.0f * x41;
            field<f32>(b660, 0x2C0) = x64;
            field<f32>(b660, 0x2C4) = 0.0f;
            field<s32>(b660, 0x2C8) = 0;
            field<f32>(b660, 0x300) = x63;
            field<f32>(b660, 0x304) = x56 * x41;
            field<f32>(b660, 0x308) = x65;
            field<f32>(b660, 0x30C) = x66;
            field<f32>(b660, 0x310) = 0.0f;
            field<s32>(b660, 0x314) = 2;
            field<f32>(b660, 0x34C) = x63;
            field<f32>(b660, 0x350) = x56 * x41;
            field<f32>(b660, 0x354) = x65;
            field<f32>(b660, 0x358) = x66;
            field<f32>(b660, 0x35C) = 0.0f;
            field<s32>(b660, 0x360) = 1;
            field<f32>(b660, 0x398) = x58 * x41;
            field<f32>(b660, 0x39C) = x59 * x41;
            field<f32>(b660, 0x3A0) = x60 * x41;
            field<f32>(b660, 0x3A4) = x60 * x41;
            field<f32>(b660, 0x3A8) = 0.0f;
            field<s32>(b660, 0x3AC) = 0;
            cfl::makeOrthoMatrix((sead::Matrix44f*)((s32)b660 + 0x10C), 0.0f, (f32)v, (f32)v, 0.0f, -200.0f, 200.0f);
            cfl::setProjectionMatrix((sead::Matrix44f*)((s32)b660 + 0x10C));
            field<s32>(b660, 0x108) = (s32)&sCflShader;
            s32 v99 = data_003A7A7C;
            field<s32>(b660, 0x100) = 0;
            field<s32>(b660, 0x104) = v99;
            nngxAddCmdlist((void*)((s32)b660 + 0x100), 8, true);
            copy<2>((void*)((s32)b660 + 0x100), (void*)data_003A7A80);
            nngxAddCmdlist((void*)((s32)b660 + 0x100), 8, true);
            cfl::setDrawState(true, false, false, true, (s32)(s32)0x89890000);
            s32 sCflHairColors2 = field<s32>(b660, 0x464);
            s32 v106 = field<s32>(b660, 0x510);
            if (v106 == 0) sCflHairColors2 = sCflHairColors[sCflHairColors2];
            s32 v107 = data_003A7A94;
            if (v106 != 0) sCflHairColors2 = sCflReplacementColor;
            field<s32>(b660, 0x104) = v107;
            field<s32>(b660, 0x100) = sCflHairColors2;
            nngxAddCmdlist((void*)((s32)b660 + 0x100), 8, true);
            cfl::setCombiner(&sCflShader, cCflCombiner_TextureAlpha, true);
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x300));
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x34C));
            s32 v116 = field<s32>(b660, 0x44C);
            s32 v117 = data_003A825C[v116];
            s32 v118 = data_003A8270[v116];
            memcpy((void*)((s32)b660 + 0xC0), (void*)data_003A81E4, 0x48);
            s32 v120 = data_004244F8;
            field<s32>(b660, 0xD8) = v120 | 0xFFF0FE0;
            field<s32>(b660, 0xF0) = v120 | 0xFFF0FE0;
            field<s32>(b660, 0xC0) = 0xEE00EE0 | v120 << 16 | v120;
            field<s32>(b660, 0x100) = -1;
            field<s32>(b660, 0xD0) = v117;
            field<s32>(b660, 0xE8) = v118;
            nngxAddCmdlist((void*)((s32)b660 + 0xC0), 0x48, true);
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x2B4));
            s32 sCflHairColors3 = field<s32>(b660, 0x424);
            s32 v125 = field<s32>(b660, 0x514);
            if (v125 == 0) sCflHairColors3 = sCflHairColors[sCflHairColors3];
            s32 v126 = data_003A7A94;
            if (v125 != 0) sCflHairColors3 = sCflReplacementColor;
            field<s32>(b660, 0x104) = v126;
            field<s32>(b660, 0x100) = sCflHairColors3;
            nngxAddCmdlist((void*)((s32)b660 + 0x100), 8, true);
            cfl::setCombiner(&sCflShader, cCflCombiner_TextureAlpha, true);
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x21C));
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x268));
            s32 v135 = field<s32>(b660, 0x404);
            s32 v136 = data_003A8244[field<s32>(b660, 0x408)];
            memcpy((void*)((s32)b660 + 0xC0), (void*)data_003A81E4, 0x48);
            s32 v138 = data_004244F8;
            field<s32>(b660, 0xD0) = (s32)(v135 == 9 ? (void*)(s32)0xFF0082FF : v135 != 0x14 ? (void*)(s32)0xFF000000 : (void*)-0x100);
            field<s32>(b660, 0xC0) = 0xEE00EE0 | v138 << 16 | v138;
            field<s32>(b660, 0xD8) = v138 | 0xFFF0FE0;
            field<s32>(b660, 0xE8) = -1;
            field<s32>(b660, 0xF0) = v138 | 0xFFF0FE0;
            field<s32>(b660, 0x100) = v136;
            nngxAddCmdlist((void*)((s32)b660 + 0xC0), 0x48, true);
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x184));
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x1D0));
            s32 v145 = data_003A7A94;
            field<s32>(b660, 0x100) = (s32)(s32)0xFF0F0F12;
            field<s32>(b660, 0x104) = v145;
            nngxAddCmdlist((void*)((s32)b660 + 0x100), 8, true);
            cfl::setCombiner(&sCflShader, cCflCombiner_TextureAlpha, true);
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x398));
            copy<2>((void*)((s32)b660 + 0x100), (void*)data_003A7A88);
            nngxAddCmdlist((void*)((s32)b660 + 0x100), 8, true);
            cfl::setDrawState(false, false, false, false, 0x1010000);
            cfl::setCombiner((cfl::Shader*)field<s32>(b660, 0x108), cCflCombiner_Constant, true);
            field<s32>(b660, 0x104) = data_003A7A94;
            field<s32>(b660, 0x100) = 0xFFFFFF;
            nngxAddCmdlist((void*)((s32)b660 + 0x100), 8, true);
            cfl::setIdentityModelMatrix(true);
            cfl::drawQuad((cfl::Shader*)field<s32>(b660, 0x108), false, false, 0.0f, (f32)v, 0.0f, (f32)v, 0.0f);
            copy<2>((void*)((s32)b660 + 0x100), (void*)data_003A7A80);
            nngxAddCmdlist((void*)((s32)b660 + 0x100), 8, true);
            cfl::setDrawState(false, false, false, true, 0x19190000);
            cfl::setCombiner((cfl::Shader*)field<s32>(b660, 0x108), cCflCombiner_Texture, false);
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x300));
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x34C));
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x2B4));
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x21C));
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x268));
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x184));
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x1D0));
            cfl::drawMaskPart((cfl::MaskPart*)((s32)b660 + 0x398));
            s32 v186 = 0x1010000;
            cfl::setDrawState(true, false, false, true, v186);
            if (field<s32>(b660, 0x50C) != 0) {
                nngxSplitDrawCmdlist();
                glGetError();
                nngxRunCmdlist();
                nngxWaitCmdlistDone();
                nngxClearCmdlist();
                glGetError();
                s32 v201 = field<s32>(b660, 0x5DC);
                void* p17 = (void*)field<s32>(field<s32>(b660, 0x14C), 0x28);
                u32 v202 = nn::gxlow::getVramStartAddress(0x20000);
                if (((u32)v202 > (u32)(s32)p17 || (u32)nn::gxlow::getVramEndAddress(0x20000) < (u32)(s32)p17) && ((u32)nn::gxlow::getVramStartAddress(0x30000) > (u32)(s32)p17 || (u32)nn::gxlow::getVramEndAddress(0x30000) < (u32)(s32)p17)) {
                    memcpy(p, p17, v201);
                } else {
                    s32 v205 = data_003A7B08 - 0x6400 != 0x354 ? 0x1908 : 0x1907;
                    glGenTextures(1, (s32*)((s32)b660 + 0x148));
                    glBindTexture(0xDE1, field<s32>(b660, 0x148));
                    v186 = 0;
                    v82 = v;
                    glCopyTexImage2D(0x10DE1, 0, v205, 0, v186, v82, v);
                    glGetError();
                    nngxSplitDrawCmdlist();
                    glGetError();
                    nngxRunCmdlist();
                    nngxWaitCmdlistDone();
                    nngxClearCmdlist();
                    glGetError();
                    glGetTexParameteriv(0xDE1, 0x6790, (s32*)((s32)b660 + 0x144));
                    memcpy(p, (void*)field<s32>(b660, 0x144), v201);
                    glBindTexture(0xDE1, 0);
                    glDeleteTextures(1, (s32*)((s32)b660 + 0x148));
                }
                nngxSplitDrawCmdlist();
                glGetError();
                nngxRunCmdlist();
                nngxWaitCmdlistDone();
                nngxClearCmdlist();
                glGetError();
            }
            if (field<s32>(b660, 0x518) != 0) {
                s32 v246 = field<s32>(b660, 0x5E0);
                field<s32>(b660, 0x148) = v246 >> 4;
                if (v < 128) {
                    void* p18 = cfl::allocate(field<s32>(b660, 0x5DC), 16);
                    v186 = 1;
                    v82 = 0xA;
                    cfl::convertToTiles(p18, (u8*)p, v, v, v186, v82);
                    s32 v250 = 0;
                    field<s32>(b660, 0x144) = 0;
                    do {
                        s32 v251 = 0;
                        s32 v252 = v251;
                        s32 v253 = field<s32>(b660, 0x144) + field<s32>(b660, 0x148);
                        do {
                            u8* p19 = &usage[v252 + v250 * 16];
                            u8 p192 = *p19;
                            if (p192 == 0) {
                                s32 v254 = field<s32>(b660, 0x144);
                                if (v253 > v254) {
                                    for (;;) {
                                        s32 i = 0;
                                        s32 v255 = (s32)((u8*)p18 + v254 * v * 2 + v251 * 2);
                                        if (v246 >> 4 > 0) {
                                            while ((field<u8>(v255, 0x0) & 0xF) == 0) {
                                                i++;
                                                v255 += 2;
                                                if (i >= v246 >> 4) goto L4A2;
                                            }
                                            *p19 = 1;
                                            goto L4A7;
                                        }
                                    L4A2:;
                                        if (p192 != 0) goto L4A7;
                                        v254++;
                                        if (v253 <= v254) goto L4A7;
                                    }
                                    *p19 = 1;
                                }
                            }
                        L4A7:;
                            v252++;
                            v251 = v251 + (v246 >> 4);
                        } while (v252 < 16);
                        v250++;
                        field<s32>(b660, 0x144) = v253;
                    } while (v250 < 16);
                    cfl::deallocate(p18);
                } else {
                    field<s32>(b660, 0x144) = field<s32>(b660, 0x5E4) >> 3;
                    field<s32>(b660, 0x140) = 0;
                    field<s32>(b660, 0x13C) = 0;
                    do {
                        s32 v258 = field<s32>(b660, 0x148);
                        s32 v259 = field<s32>(b660, 0x140);
                        s32 v260 = 0;
                        field<s32>(b660, 0x138) = v260;
                        do {
                            s32 v261 = field<s32>(b660, 0x138) + (field<s32>(b660, 0x13C) << 4);
                            if (usage[v261] == 0) {
                                s32 v262 = field<s32>(b660, 0x140);
                                s32 v263 = v260 + ((u32)(v260 >> 0x1F) >> 0x1D);
                                s32 v264 = v260 + (v246 >> 4);
                                while (v259 + v258 > v262 && usage[v261] == 0) {
                                    s32 v265 = v - v262 - 8;
                                    s32 v266 = v260;
                                    s32 v267 = (s32)((u8*)p + ((s32)(v265 + ((u32)(v265 >> 0x1F) >> 0x1D)) >> 3) * field<s32>(b660, 0x144) * 128 + (v263 >> 3) * 128);
                                L460:;
                                    while (v264 > v266) {
                                        s32 usage2 = usage[v261];
                                        if (usage2 != 0) break;
                                        while ((field<u8>(v267, 0x0) & 0xF) == 0) {
                                            usage2++;
                                            v267 += 2;
                                            if (usage2 < 64) continue;
                                        L45F:;
                                            v266 += 8;
                                            goto L460;
                                        }
                                        usage[v261] = 1;
                                        goto L45F;
                                    }
                                    v262 += 8;
                                }
                            }
                            v260 = v260 + (v246 >> 4);
                            v268 = field<s32>(b660, 0x138) + 1;
                            field<s32>(b660, 0x138) = v268;
                        } while (v268 < 16);
                        v269 = field<s32>(b660, 0x13C);
                        field<s32>(b660, 0x140) = v259 + v258;
                        field<s32>(b660, 0x13C) = v269 + 1;
                    } while (v269 + 1 < 16);
                }
            }
            nngxSplitDrawCmdlist();
            glGetError();
            nngxRunCmdlist();
            nngxWaitCmdlistDone();
            nngxClearCmdlist();
            glGetError();
            glGetError();
            copy<4>((void*)((s32)b660 + 0x13C), (void*)cCflDisableTextureCommand);
            nngxAddCmdlist((void*)((s32)b660 + 0x13C), 16, true);
            if (field<s32>(b660, 0x19C) != 0) {
                if (field<s32>(b660, 0x1CC) != 0) {
                    s32 v286 = field<s32>(b660, 0x1C8);
                    s32 v287 = field<s32>(b660, 0x19C);
                    s32 v288 = field<s32>(b660, 0x1C4);
                    nngxGetAllocator(NULL, (void**)((s32)b660 + 0x148));
                    ((void (*)(s32, s32, s32, s32, s32, s32))field<s32>(b660, 0x148))(v286, 0x101, v287, v288, v186, v82);
                }
                field<s32>(b660, 0x1A4) = 0;
                field<s32>(b660, 0x19C) = 0;
                field<s32>(b660, 0x1A0) = 0;
                field<s32>(b660, 0x1CC) = 0;
            }
            if (field<s32>(b660, 0x1E8) != 0) {
                if (field<s32>(b660, 0x218) != 0) {
                    s32 v292 = field<s32>(b660, 0x214);
                    s32 v293 = field<s32>(b660, 0x1E8);
                    s32 v294 = field<s32>(b660, 0x210);
                    nngxGetAllocator(NULL, (void**)((s32)b660 + 0x148));
                    ((void (*)(s32, s32, s32, s32, s32, s32))field<s32>(b660, 0x148))(v292, 0x101, v293, v294, v186, v82);
                }
                field<s32>(b660, 0x1F0) = 0;
                field<s32>(b660, 0x1E8) = 0;
                field<s32>(b660, 0x1EC) = 0;
                field<s32>(b660, 0x218) = 0;
            }
            if (field<s32>(b660, 0x234) != 0) {
                if (field<s32>(b660, 0x264) != 0) {
                    s32 v298 = field<s32>(b660, 0x260);
                    s32 v299 = field<s32>(b660, 0x234);
                    s32 v300 = field<s32>(b660, 0x25C);
                    nngxGetAllocator(NULL, (void**)((s32)b660 + 0x148));
                    ((void (*)(s32, s32, s32, s32, s32, s32))field<s32>(b660, 0x148))(v298, 0x101, v299, v300, v186, v82);
                }
                field<s32>(b660, 0x23C) = 0;
                field<s32>(b660, 0x234) = 0;
                field<s32>(b660, 0x238) = 0;
                field<s32>(b660, 0x264) = 0;
            }
            if (field<s32>(b660, 0x280) != 0) {
                if (field<s32>(b660, 0x2B0) != 0) {
                    s32 v304 = field<s32>(b660, 0x2AC);
                    s32 v305 = field<s32>(b660, 0x280);
                    s32 v306 = field<s32>(b660, 0x2A8);
                    nngxGetAllocator(NULL, (void**)((s32)b660 + 0x148));
                    ((void (*)(s32, s32, s32, s32, s32, s32))field<s32>(b660, 0x148))(v304, 0x101, v305, v306, v186, v82);
                }
                field<s32>(b660, 0x288) = 0;
                field<s32>(b660, 0x280) = 0;
                field<s32>(b660, 0x284) = 0;
                field<s32>(b660, 0x2B0) = 0;
            }
            if (field<s32>(b660, 0x2CC) != 0) {
                if (field<s32>(b660, 0x2FC) != 0) {
                    s32 v310 = field<s32>(b660, 0x2F8);
                    s32 v311 = field<s32>(b660, 0x2CC);
                    s32 v312 = field<s32>(b660, 0x2F4);
                    nngxGetAllocator(NULL, (void**)((s32)b660 + 0x148));
                    ((void (*)(s32, s32, s32, s32, s32, s32))field<s32>(b660, 0x148))(v310, 0x101, v311, v312, v186, v82);
                }
                field<s32>(b660, 0x2D4) = 0;
                field<s32>(b660, 0x2CC) = 0;
                field<s32>(b660, 0x2D0) = 0;
                field<s32>(b660, 0x2FC) = 0;
            }
            if (field<s32>(b660, 0x318) != 0) {
                if (field<s32>(b660, 0x348) != 0) {
                    s32 v316 = field<s32>(b660, 0x344);
                    s32 v317 = field<s32>(b660, 0x318);
                    s32 v318 = field<s32>(b660, 0x340);
                    nngxGetAllocator(NULL, (void**)((s32)b660 + 0x148));
                    ((void (*)(s32, s32, s32, s32, s32, s32))field<s32>(b660, 0x148))(v316, 0x101, v317, v318, v186, v82);
                }
                field<s32>(b660, 0x320) = 0;
                field<s32>(b660, 0x318) = 0;
                field<s32>(b660, 0x31C) = 0;
                field<s32>(b660, 0x348) = 0;
            }
            if (field<s32>(b660, 0x364) != 0) {
                if (field<s32>(b660, 0x394) != 0) {
                    s32 v322 = field<s32>(b660, 0x390);
                    s32 v323 = field<s32>(b660, 0x364);
                    s32 v324 = field<s32>(b660, 0x38C);
                    nngxGetAllocator(NULL, (void**)((s32)b660 + 0x148));
                    ((void (*)(s32, s32, s32, s32, s32, s32))field<s32>(b660, 0x148))(v322, 0x101, v323, v324, v186, v82);
                }
                field<s32>(b660, 0x36C) = 0;
                field<s32>(b660, 0x364) = 0;
                field<s32>(b660, 0x368) = 0;
                field<s32>(b660, 0x394) = 0;
            }
            if (field<s32>(b660, 0x3B0) != 0) {
                if (field<s32>(b660, 0x3E0) != 0) {
                    s32 v328 = field<s32>(b660, 0x3DC);
                    s32 v329 = field<s32>(b660, 0x3B0);
                    s32 v330 = field<s32>(b660, 0x3D8);
                    nngxGetAllocator(NULL, (void**)((s32)b660 + 0x148));
                    ((void (*)(s32, s32, s32, s32, s32, s32))field<s32>(b660, 0x148))(v328, 0x101, v329, v330, v186, v82);
                }
                field<s32>(b660, 0x3B8) = 0;
                field<s32>(b660, 0x3B0) = 0;
                field<s32>(b660, 0x3B4) = 0;
                field<s32>(b660, 0x3E0) = 0;
            }
            s32 v334 = field<s32>(b660, 0x524);
            if (field<s32>(b660, 0x51C) == 0) {
                s32 v335 = field<s32>(v334, 0x67C);
                if (v335 != 0x10000) {
                    void* p20 = (void*)field<s32>(field<s32>(b660, 0x504), 0x28);
                    s32 v336 = field<s32>(b660, 0x504);
                    cfl::initTexture((cfl::Texture*)((s32)b660 + 0x118), field<s32>(v336, 0x4), field<s32>(v336, 0x8), field<s32>(b660, 0x520), 0, 0, 0xA, p20, v335, false);
                    if (field<s32>(field<s32>(b660, 0x524), 0x67C) != 0x10000) {
                        nngxSplitDrawCmdlist();
                        glGetError();
                        nngxRunCmdlist();
                        nngxWaitCmdlistDone();
                        nngxClearCmdlist();
                        glGetError();
                    }
                    s32 v351 = field<s32>(b660, 0x504);
                    s32 v352 = field<s32>(v351, 0x0);
                    if (v352 != 0) {
                        if (field<s32>(v351, 0x30) != 0) {
                            s32 v353 = field<s32>(v351, 0x2C);
                            s32 v354 = field<s32>(v351, 0x28);
                            nngxGetAllocator(NULL, (void**)((s32)b660 + 0x114));
                            ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))field<s32>(b660, 0x114))(v353, 0x101, v352, v354, 0, 0, 0xA, (s32)p20, v335, 0);
                        }
                        field<s32>(v351, 0x0) = 0;
                        field<s32>(v351, 0x4) = 0;
                        field<s32>(v351, 0x8) = 0;
                        field<s32>(v351, 0x30) = 0;
                    }
                    s32 v358 = field<s32>(b660, 0x504);
                    copy<10>((void*)v358, (void*)((s32)b660 + 0x118));
                    copy<3>((void*)(v358 + 0x28), (void*)((s32)b660 + 0x140));
                }
            } else {
                field<s32>(b660, 0x148) = field<s32>(v334, 0x67C);
                field<s32>(b660, 0x144) = (s32)&sCflShader;
                nngxAddCmdlist((void*)data_003A7E50, 0x30, true);
                nngxAddCmdlist((void*)data_003A7E80, 0x30, true);
                cfl::setCombiner((cfl::Shader*)field<s32>(b660, 0x144), cCflCombiner_Texture, true);
                copy<2>((void*)((s32)b660 + 0x60), (void*)data_003A7A88);
                nngxAddCmdlist((void*)((s32)b660 + 0x60), 8, true);
                s32 v367 = data_003A7A7C;
                field<s32>(b660, 0x60) = 0;
                field<s32>(b660, 0x64) = v367;
                nngxAddCmdlist((void*)((s32)b660 + 0x60), 8, true);
                cfl::Texture* texture = (cfl::Texture*)field<s32>(b660, 0x504);
                s32 j = 0;
                s32 v370 = j;
                s32 width = texture->mWidth;
                field<s32>(b660, 0x70) = width;
                s32 height = texture->mHeight;
                field<s32>(b660, 0x68) = (s32)p;
                field<s32>(b660, 0x6C) = height;
                if (field<s32>(b660, 0x520) > 0) {
                    for (;;) {
                        v370++;
                        s32 v371 = field<s32>(b660, 0x68) + (width * width << 1);
                        s32 v372 = field<s32>(b660, 0x520);
                        width >>= 1;
                        field<s32>(b660, 0x68) = v371;
                        if (v370 >= v372) break;
                        if (v370 >= 1) {
                            cfl::Texture* texture2 = (cfl::Texture*)((s32)b660 + j * 0x34 + 0x74);
                            void* p21 = NULL;
                            cfl::initTexture(texture2, width, width, 1, 0, 0, 0xA, p21, 0x10000, false);
                            field<s32>(b660, 0x30) = (s32)texture2;
                            cfl::setRenderTarget((cfl::Texture**)((s32)b660 + 0x30), width, width, false, 0, false);
                            cfl::setDrawState(true, false, false, false, 0x1010000);
                            cfl::setTexture(texture, (cfl::Shader*)field<s32>(b660, 0x144), 0x2701, NULL, NULL, NULL);
                            field<f32>(b660, 0x0) = 0.0f;
                            field<f32>(b660, 0x4) = 0.0f;
                            field<f32>(b660, 0x8) = 0.0f;
                            field<f32>(b660, 0xC) = (f32)width;
                            field<f32>(b660, 0x10) = 0.0f;
                            field<f32>(b660, 0x14) = 0.0f;
                            field<f32>(b660, 0x18) = (f32)width;
                            field<f32>(b660, 0x1C) = (f32)width;
                            field<f32>(b660, 0x20) = 0.0f;
                            field<f32>(b660, 0x24) = 0.0f;
                            field<f32>(b660, 0x28) = (f32)width;
                            field<f32>(b660, 0x2C) = 0.0f;
                            f32* p22 = (f32*)b660;
                            f32* p23 = NULL;
                            f32* p24 = &sCflQuadTexCoords[0];
                            cfl::drawPrimitive((cfl::Shader*)field<s32>(b660, 0x144), 5, 4, &sCflQuadIndices[0], p22, p23, p24);
                            nngxSplitDrawCmdlist();
                            glGetError();
                            nngxRunCmdlist();
                            nngxWaitCmdlistDone();
                            nngxClearCmdlist();
                            glGetError();
                            void* p25 = (void*)field<s32>(field<s32>(b660, 0x30), 0x28);
                            field<s32>(b660, 0x2C) = width * width << 1;
                            u32 v395 = nn::gxlow::getVramStartAddress(0x20000);
                            if (((u32)v395 > (u32)(s32)p25 || (u32)nn::gxlow::getVramEndAddress(0x20000) < (u32)(s32)p25) && ((u32)nn::gxlow::getVramStartAddress(0x30000) > (u32)(s32)p25 || (u32)nn::gxlow::getVramEndAddress(0x30000) < (u32)(s32)p25)) {
                                memcpy((void*)field<s32>(b660, 0x68), p25, field<s32>(b660, 0x2C));
                            } else {
                                field<s32>(b660, 0x28) = data_003A7B08 - 0x6400 != 0x354 ? 0x1908 : 0x1907;
                                glGenTextures(1, (s32*)((s32)b660 + 0x24));
                                glBindTexture(0xDE1, field<s32>(b660, 0x24));
                                p22 = NULL;
                                p23 = (f32*)width;
                                p21 = NULL;
                                p24 = (f32*)width;
                                glCopyTexImage2D(0x10DE1, 0, field<s32>(b660, 0x28), 0, (s32)p22, (s32)p23, (s32)p24);
                                glGetError();
                                nngxSplitDrawCmdlist();
                                glGetError();
                                nngxRunCmdlist();
                                nngxWaitCmdlistDone();
                                nngxClearCmdlist();
                                glGetError();
                                glGetTexParameteriv(0xDE1, 0x6790, (s32*)((s32)b660 + 32));
                                memcpy((void*)field<s32>(b660, 0x68), (void*)field<s32>(b660, 0x20), field<s32>(b660, 0x2C));
                                glBindTexture(0xDE1, 0);
                                glDeleteTextures(1, (s32*)((s32)b660 + 0x24));
                            }
                            nngxSplitDrawCmdlist();
                            glGetError();
                            nngxRunCmdlist();
                            nngxWaitCmdlistDone();
                            nngxClearCmdlist();
                            glGetError();
                            nngxSplitDrawCmdlist();
                            glGetError();
                            nngxRunCmdlist();
                            nngxWaitCmdlistDone();
                            nngxClearCmdlist();
                            glGetError();
                            glGetError();
                            copy<4>((void*)((s32)b660 + 32), (void*)cCflDisableTextureCommand);
                            nngxAddCmdlist((void*)((s32)b660 + 32), 16, true);
                            s32 id = texture->mId;
                            if (id != 0) {
                                if (texture->mOwnsMemory != 0) {
                                    field<s32>(b660, 0x28) = texture->mMemoryArea;
                                    field<s32>(b660, 0x2C) = texture->mData;
                                    nngxGetAllocator(NULL, (void**)((s32)b660 + 0x24));
                                    ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))field<s32>(b660, 0x24))(field<s32>(b660, 0x28), 0x101, id, field<s32>(b660, 0x2C), (s32)p22, (s32)p23, (s32)p24, (s32)p21, 0x10000, 0);
                                }
                                texture->mId = 0;
                                texture->mWidth = 0;
                                texture->mHeight = 0;
                                texture->mOwnsMemory = 0;
                            }
                            texture = texture2;
                            j++;
                        }
                    }
                }
                copy<4>((void*)((s32)b660 + 0x58), (void*)cCflDisableTextureCommand);
                nngxAddCmdlist((void*)((s32)b660 + 0x58), 16, true);
                cfl::deleteTexture(texture);
                cfl::initTexture((cfl::Texture*)field<s32>(b660, 0x504), field<s32>(b660, 0x70), field<s32>(b660, 0x6C), field<s32>(b660, 0x520), 0, 0, 0xA, p, field<s32>(b660, 0x148), false);
                if (field<s32>(b660, 0x148) != 0x10000) {
                    nngxSplitDrawCmdlist();
                    glGetError();
                    nngxRunCmdlist();
                    nngxWaitCmdlistDone();
                    nngxClearCmdlist();
                    glGetError();
                }
            }
        }
        v475 = field<s32>(b660, 0x508) + 1;
        field<s32>(b660, 0x508) = v475;
    } while (v475 < 16);
    cfl::deallocate((void*)field<s32>(b660, 0x5D8));
    cfl::deallocate((void*)field<s32>(b660, 0x5D4));
    cfl::deallocate((void*)field<s32>(b660, 0x5D0));
    cfl::deallocate((void*)field<s32>(b660, 0x5CC));
    cfl::deallocate((void*)field<s32>(b660, 0x5C8));
    cfl::deallocate((void*)field<s32>(b660, 0x5C4));
    cfl::deallocate((void*)field<s32>(b660, 0x5C0));
    cfl::deallocate((void*)field<s32>(b660, 0x5BC));
    cfl::deallocate((void*)field<s32>(b660, 0x5B8));
    cfl::deallocate((void*)field<s32>(b660, 0x5B4));
    cfl::deallocate((void*)field<s32>(b660, 0x5B0));
    cfl::deallocate((void*)field<s32>(b660, 0x5AC));
    cfl::deallocate((void*)field<s32>(b660, 0x5A8));
    cfl::deallocate(p);
}

bool cfl::isLargeIcon()
{
    bool isLargeIcon = false;
    cfl::Manager* sCflManager2 = sCflManager;
    if (sCflManager2) isLargeIcon = sCflManager2->mIsLargeIcon;
    return isLargeIcon;
}

void cfl::makeDrawCommands(cfl::CharModel* model)
{
    s32 b78[21];
    cfl::CharModelWork* work = model->mWork;
    field<s32>(work, 0x6C8) = 0;
    field<s32>(work, 0x6CC) = 0;
    work->mMipFilterCommandNum = 0;
    work->mMaskTextureAddress = NULL;
    work->mTextureEnableCommandNum = 0;
    work->mTextureEnableCommands[8] = NULL;
    field<s32>(work, 0x774) = 0;
    nngxGetCmdlistParameteri(0x201, (s32*)((s32)b78 + 0x50));
    if (field<s32>(b78, 0x50) != 0) nngxStopCmdlist();
    nngxGetCmdlistParameteri(0x207, (s32*)((s32)b78 + 0x4C));
    nngxGenCmdlists(1, &work->mOpaqueCommands.mCommandList);
    nngxBindCmdlist(work->mOpaqueCommands.mCommandList);
    nngxCmdlistStorage(0x1000, 32);
    nngxGetCmdlistParameteri(0x206, &work->mOpaqueCommands.mCommands);
    nngxBindCmdlist(field<s32>(b78, 0x4C));
    nngxGetCmdlistParameteri(0x207, (s32*)data_003EF074);
    nngxBindCmdlist(work->mOpaqueCommands.mCommandList);
    if (field<s32>(work, 0x69C) > 0) {
        nngxClearCmdlist();
        field<s32>(work, 0x69C) = 0;
    }
    nngxStartCmdlistSave();
    glGetError();
    nngxGetCommandGenerationMode((s32*)data_003EF078);
    nngxSetCommandGenerationMode(0x801);
    cfl::CharModelWork* work2 = model->mWork;
    s32 v30 = (u32)work2->mModelFlags >> 0x1F;
    nngxGetCmdlistParameteri(0x206, (s32*)((s32)b78 + 0x14));
    s32 v33 = field<s32>(b78, 0x14);
    nngxAddCmdlist((void*)data_003EF084, 0x38, true);
    nngxGetCmdlistParameteri(0x202, (s32*)((s32)b78 + 0x14));
    s32 v38 = (field<s32>(b78, 0x14) & ~3) + v33;
    s32 v39 = field<s32>(work2, 0x6C8);
    field<s32>(work2, 0x6C8) = v39 + 1;
    field<s32>(work2, v39 * 4 + 0x6D0) = v38;
    field<s32>(b78, 0x14) = data_003A7AA4;
    field<s32>(b78, 0x10) = 2;
    nngxAddCmdlist((void*)((s32)b78 + 16), 8, true);
    copy<4>((void*)((s32)b78 + 64), (void*)data_003A84E4);
    s32 v42 = data_004244F8;
    field<s32>(b78, 0x40) = v42 | (0xEE00EE0 | v42 << 16);
    nngxAddCmdlist((void*)((s32)b78 + 64), 16, true);
    cfl::bindTexture(model, &work2->mFacelineTexture, v33);
    cfl::drawShape(&work2->mShapes[2], &sCflShader);
    cfl::CharModelWork* work3 = model->mWork;
    copy<4>((void*)((s32)b78 + 8), (void*)data_003A7E30);
    nngxAddCmdlist((void*)((s32)b78 + 8), 16, true);
    nngxGetCmdlistParameteri(0x202, (s32*)((s32)b78 + 0x14));
    s32 v53 = (field<s32>(b78, 0x14) & ~3) + v33;
    u32* textureEnableCommands = work3->mTextureEnableCommands[8];
    work3->mTextureEnableCommands[8] = (u32*)((u8*)textureEnableCommands + 0x1);
    work3->mTextureEnableCommands[(s32)textureEnableCommands + 9] = (u32*)v53;
    copy<4>((void*)((s32)b78 + 8), (void*)cCflDisableTextureCommand);
    nngxAddCmdlist((void*)((s32)b78 + 8), 16, true);
    copy<6>((void*)((s32)b78 + 0x28), (void*)data_003A84F4);
    s32 beardColor = work2->mCharInfo.mBeardColor;
    if (v30 == 0) beardColor = sCflHairColors[beardColor];
    if (v30 != 0) beardColor = sCflReplacementColor;
    field<s32>(b78, 0x38) = beardColor;
    nngxAddCmdlist((void*)((s32)b78 + 0x28), 0x18, true);
    cfl::drawShape(&work2->mShapes[0], &sCflShader);
    s32 skinColor = work2->mCharInfo.mSkinColor;
    if (skinColor > 5) skinColor = 5;
    s32 sCflSkinColors2 = sCflSkinColors[skinColor];
    if (!cfl::isHighResolution()) {
        s32 v60 = (u32)(sCflSkinColors2 << 0x18) >> 0x1B;
        s32 v61 = (u32)(sCflSkinColors2 << 16) >> 0x1A;
        s32 v62 = (u32)(sCflSkinColors2 << 8) >> 0x1B;
        sCflSkinColors2 = v60 << 3 | v60 >> 2 | (v61 << 2 | v61 >> 4) << 8 | (v62 << 3 | v62 >> 2) << 16 | (s32)0xFF000000;
    }
    s32 v63 = data_003A7AAC;
    field<s32>(b78, 0x20) = sCflSkinColors2;
    field<s32>(b78, 0x24) = v63;
    nngxAddCmdlist((void*)((s32)b78 + 32), 8, true);
    cfl::drawShape(&work2->mShapes[8], &sCflShader);
    if (work2->mCharInfo.mHairFlip != 0) {
        nngxGetCmdlistParameteri(0x202, (s32*)((s32)b78 + 0x14));
        s32 v70 = (field<s32>(b78, 0x14) & ~3) + v33;
        s32 v71 = field<s32>(work2, 0x6CC);
        field<s32>(work2, 0x6CC) = v71 + 1;
        field<s32>(work2, v71 * 4 + 0x6F0) = v70;
        field<s32>(b78, 0x14) = data_003A7AA4;
        field<s32>(b78, 0x10) = 1;
        nngxAddCmdlist((void*)((s32)b78 + 16), 8, true);
    }
    cfl::drawShape(&work2->mShapes[3], &sCflShader);
    nngxGetCmdlistParameteri(0x202, (s32*)((s32)b78 + 0x14));
    field<s32>(work2, 0x774) = (field<s32>(b78, 0x14) & ~3) + v33;
    field<s32>(b78, 0x1C) = data_003A7AB4;
    field<s32>(b78, 0x18) = work2->mHairColor;
    nngxAddCmdlist((void*)((s32)b78 + 0x18), 8, true);
    cfl::drawShape(&work2->mShapes[5], &sCflShader);
    if (work2->mCapTexture.mId != 0) {
        s32 favoriteColor = work2->mCharInfo.mFavoriteColor;
        if (favoriteColor > 0xB) favoriteColor = 0xB;
        s32 sCflFavoriteColors2 = sCflFavoriteColors[favoriteColor];
        copy<4>(b78, (void*)data_003A850C);
        copy<2>((void*)((s32)b78 + 16), (void*)data_003A851C);
        field<s32>(b78, 0x0) = data_004244F8 | 0xEEE0EE0;
        field<s32>(b78, 0x10) = sCflFavoriteColors2 & (s32)0xFF000000 | ((u32)(sCflFavoriteColors2 << 0x18) >> 0x19 | (u32)(sCflFavoriteColors2 << 16) >> 0x19 << 8 | (u32)(sCflFavoriteColors2 << 8) >> 0x19 << 16);
        nngxAddCmdlist(b78, 0x18, true);
        cfl::bindTexture(model, &work2->mCapTexture, v33);
        cfl::drawShape(&work2->mShapes[1], &sCflShader);
    }
    if (work2->mCharInfo.mHairFlip != 0) {
        nngxGetCmdlistParameteri(0x202, (s32*)((s32)b78 + 0x14));
        s32 v90 = (field<s32>(b78, 0x14) & ~3) + v33;
        s32 v91 = field<s32>(work2, 0x6C8);
        field<s32>(work2, 0x6C8) = v91 + 1;
        field<s32>(work2, v91 * 4 + 0x6D0) = v90;
        field<s32>(b78, 0x14) = data_003A7AA4;
        field<s32>(b78, 0x10) = 2;
        nngxAddCmdlist((void*)((s32)b78 + 16), 8, true);
    }
    nngxAddCmdlist((void*)data_003EF0F4, 0x18, true);
    field<u8>(work, 0x6A0) = 1;
    nngxStopCmdlistSave((s32*)((s32)b78 + 0x4C), (s32*)((u8*)work + 0x69C), (s32*)((u8*)work + 0x6A4), (s32*)((u8*)work + 0x6A8));
    glGetError();
    nngxBindCmdlist((s32&)data_003EF074);
    nngxSetCommandGenerationMode((s32&)data_003EF078);
    glGetError();
    nngxGetCmdlistParameteri(0x207, (s32*)((s32)b78 + 0x4C));
    nngxGenCmdlists(1, &work->mTranslucentCommands.mCommandList);
    nngxBindCmdlist(work->mTranslucentCommands.mCommandList);
    nngxCmdlistStorage(0x800, 32);
    nngxGetCmdlistParameteri(0x206, &work->mTranslucentCommands.mCommands);
    nngxBindCmdlist(field<s32>(b78, 0x4C));
    nngxGetCmdlistParameteri(0x207, (s32*)data_003EF074);
    nngxBindCmdlist(work->mTranslucentCommands.mCommandList);
    if (field<s32>(work, 0x6B8) > 0) {
        nngxClearCmdlist();
        field<s32>(work, 0x6B8) = 0;
    }
    nngxStartCmdlistSave();
    glGetError();
    nngxGetCommandGenerationMode((s32*)data_003EF078);
    nngxSetCommandGenerationMode(0x801);
    cfl::CharModelWork* work4 = model->mWork;
    nngxGetCmdlistParameteri(0x206, (s32*)((s32)b78 + 0x3C));
    s32 v133 = field<s32>(b78, 0x3C);
    nngxAddCmdlist((void*)data_003EF0BC, 0x38, true);
    nngxGetCmdlistParameteri(0x202, (s32*)((s32)b78 + 0x3C));
    s32 v138 = (field<s32>(b78, 0x3C) & ~3) + v133;
    s32 v139 = field<s32>(work4, 0x6C8);
    field<s32>(work4, 0x6C8) = v139 + 1;
    field<s32>(work4, v139 * 4 + 0x6D0) = v138;
    field<s32>(b78, 0x3C) = data_003A7AA4;
    field<s32>(b78, 0x38) = 2;
    nngxAddCmdlist((void*)((s32)b78 + 0x38), 8, true);
    copy<4>((void*)((s32)b78 + 64), (void*)data_003A8524);
    s32 v142 = data_004244F8;
    field<s32>(b78, 0x40) = v142 | (0xEE00EE0 | v142 << 16);
    nngxAddCmdlist((void*)((s32)b78 + 64), 16, true);
    cfl::Texture* maskTextures = model->mMaskTextures[model->mExpression];
    if (maskTextures) {
        work4->mMaskTextureAddress = (u32*)cfl::bindTexture(model, maskTextures, v133);
        cfl::drawShape(&work4->mShapes[6], &sCflShader);
    }
    cfl::bindTexture(model, &work4->mNoselineTexture, v133);
    cfl::drawShape(&work4->mShapes[7], &sCflShader);
    if (work4->mGlassesTexture.mId != 0) {
        copy<6>((void*)((s32)b78 + 0x28), (void*)data_003A8534);
        field<s32>(b78, 0x38) = sCflGlassColors[work4->mCharInfo.mGlassColor];
        nngxAddCmdlist((void*)((s32)b78 + 0x28), 0x18, true);
        cfl::bindTexture(model, &work4->mGlassesTexture, v133);
        cfl::drawShape(&work4->mShapes[4], &sCflShader);
    }
    nngxAddCmdlist((void*)data_003EF0F4, 0x18, true);
    field<u8>(work, 0x6BC) = 1;
    nngxStopCmdlistSave((s32*)((s32)b78 + 0x4C), (s32*)((u8*)work + 0x6B8), (s32*)((u8*)work + 0x6C0), (s32*)((u8*)work + 0x6C4));
    glGetError();
    nngxBindCmdlist((s32&)data_003EF074);
    nngxSetCommandGenerationMode((s32&)data_003EF078);
    glGetError();
    if (field<s32>(b78, 0x50) != 0) nngxRunCmdlist();
}

void cfl::initShapes(cfl::CharModelWork* work, u8* maskUsage)
{
    s32 b120[59];
    s32 modelFlags = work->mModelFlags;
    s32 i = 4;
    work->mHairColor = (s32)((u32)(modelFlags & 0x20000000) >> 0x1D) == 0 ? sCflHairColors[work->mCharInfo.mHairColor] : sCflReplacementColor;
    s32* p = &work->mShapes[0].mPrimitiveNum;
    work->mShapes[0].mPrimitiveNum = 0;
    do {
        p[29] = 0;
        i--;
        p[58] = 0;
        p = &p[58];
    } while (i != 0);
    work->mFacelineTexture.mId = 0;
    work->mCapTexture.mId = 0;
    work->mNoselineTexture.mId = 0;
    work->mGlassesTexture.mId = 0;
    s32 v = ((modelFlags & 3) != 1 ? 0 : 1) + (work->mCharInfo.mHairType << 1);
    cfl::initShape(work, cCflResourceKind_FacelineShape, work->mCharInfo.mFaceType, NULL, 1.0f, 1.0f, false, NULL);
    if ((modelFlags & 3) != 2) {
        cfl::initShape(work, cCflResourceKind_CapShape, v, &work->mHairTranslate, 1.0f, 1.0f, (u8)work->mCharInfo.mHairFlip, NULL);
        cfl::initShape(work, cCflResourceKind_HairShape, v, &work->mHairTranslate, 1.0f, 1.0f, (u8)work->mCharInfo.mHairFlip, NULL);
        cfl::initShape(work, cCflResourceKind_ForeheadShape, v, &work->mHairTranslate, 1.0f, 1.0f, (u8)work->mCharInfo.mHairFlip, NULL);
    }
    s32 beardType = work->mCharInfo.mBeardType;
    if (beardType < 4) cfl::initShape(work, cCflResourceKind_BeardShape, beardType, &work->mBeardTranslate, 1.0f, 1.0f, false, NULL);
    f32 x21 = 0.4f + (f32)work->mCharInfo.mNoseScale * 0.175f;
    field<f32>(b120, 0xE0) = work->mNoseTranslate.x;
    field<f32>(b120, 0xE4) = work->mNoseTranslate.y + (f32)(work->mCharInfo.mNoseY - 8) * -1.5f;
    field<f32>(b120, 0xE8) = work->mNoseTranslate.z;
    cfl::initShape(work, cCflResourceKind_NoseShape, work->mCharInfo.mNoseType, (sead::Vector3f*)((s32)b120 + 0xE0), x21, x21, false, NULL);
    cfl::initShape(work, cCflResourceKind_NoselineShape, work->mCharInfo.mNoseType, (sead::Vector3f*)((s32)b120 + 0xE0), x21, x21, false, NULL);
    cfl::initShape(work, cCflResourceKind_MaskShape, work->mCharInfo.mFaceType, NULL, 1.0f, 1.0f, false, maskUsage);
    if (work->mCharInfo.mGlassType != 0) {
        f32 x34 = 0.4f + (f32)work->mCharInfo.mGlassScale * 0.15f;
        field<f32>(b120, 0xE0) = work->mNoseTranslate.x;
        field<f32>(b120, 0xE4) = work->mNoseTranslate.y + (5.0f + (f32)(work->mCharInfo.mGlassY - 0xB) * -1.5f);
        field<f32>(b120, 0xE8) = work->mNoseTranslate.z + 2.0f;
        cfl::initShape(work, cCflResourceKind_GlassesShape, 0, (sead::Vector3f*)((s32)b120 + 0xE0), x34, x34, false, NULL);
    }
    if (work->mShapes[1].mPrimitiveNum != 0) cfl::loadTexture(&work->mCapTexture, cCflResourceKind_CapTexture, work->mCharInfo.mHairType, work->mMemoryArea);
    if (work->mShapes[7].mPrimitiveNum != 0) cfl::loadTexture(&work->mNoselineTexture, cCflResourceKind_NoselineTexture, work->mCharInfo.mNoseType, work->mMemoryArea);
    s32 glassType = work->mCharInfo.mGlassType;
    if (glassType != 0) cfl::loadTexture(&work->mGlassesTexture, cCflResourceKind_GlassesTexture, glassType, work->mMemoryArea);
    s32 v26 = 32;
    s32 v27 = 64;
    s32 v28 = 7;
    field<s32>(b120, 0xE8) = (s32)&sCflShader;
    bool v29 = cfl::isHighResolution();
    s32 skinColor = work->mCharInfo.mSkinColor;
    if (v29) {
        v26 = 0x100;
        v27 = 0x200;
        v28 = 0xB;
    }
    if (skinColor > 5) skinColor = 5;
    field<s32>(b120, 0xE4) = sCflSkinColors[skinColor];
    field<s32>(b120, 0x8) = work->mMemoryArea;
    field<s32>(b120, 0x4) = 0;
    field<s32>(b120, 0x0) = v28;
    field<s32>(b120, 0xC) = 0;
    cfl::initTexture(&work->mFacelineTexture, v26, v27, 1, 2, 0, field<s32>(b120, 0x0), (void*)field<s32>(b120, 0x4), field<s32>(b120, 0x8), field<s32>(b120, 0xC));
    s32 v32 = field<s32>(b120, 0xE4);
    field<s32>(b120, 0xAC) = (s32)&work->mFacelineTexture;
    cfl::setRenderTarget((cfl::Texture**)((s32)b120 + 0xAC), v26, v27, true, v32, false);
    cfl::setTextureMatrix((sead::Matrix34f*)data_003A8080, true);
    field<s32>(b120, 0x78) = 0;
    field<s32>(b120, 0x44) = 0;
    field<s32>(b120, 0x10) = 0;
    s32 faceWrinkle = work->mCharInfo.mFaceWrinkle;
    if (faceWrinkle != 0) cfl::loadTexture((cfl::Texture*)((s32)b120 + 0x78), cCflResourceKind_WrinkleTexture, faceWrinkle, 0x10000);
    s32 faceMakeup = work->mCharInfo.mFaceMakeup;
    if (faceMakeup != 0) cfl::loadTexture((cfl::Texture*)((s32)b120 + 0x44), cCflResourceKind_MakeupTexture, faceMakeup, 0x10000);
    s32 beardType2 = work->mCharInfo.mBeardType;
    if (beardType2 >= 4) cfl::loadTexture((cfl::Texture*)((s32)b120 + 16), cCflResourceKind_BeardTexture, beardType2 - 3, 0x10000);
    copy<2>((void*)((s32)b120 + 8), (void*)data_003A7A80);
    nngxAddCmdlist((void*)((s32)b120 + 8), 8, true);
    cfl::setDrawState(true, false, false, true, 0x10760000);
    if (field<s32>(b120, 0x44) != 0) {
        cfl::setCombiner((cfl::Shader*)field<s32>(b120, 0xE8), cCflCombiner_Texture, true);
        cfl::setTexture((cfl::Texture*)((s32)b120 + 0x44), (cfl::Shader*)field<s32>(b120, 0xE8), 0x2701, NULL, NULL, NULL);
        cfl::drawQuad((cfl::Shader*)field<s32>(b120, 0xE8), false, true, 0.0f, (f32)v26, 0.0f, (f32)v27, 0.0f);
    }
    if (field<s32>(b120, 0x78) != 0) {
        cfl::setCombiner((cfl::Shader*)field<s32>(b120, 0xE8), cCflCombiner_TextureAlpha, true);
        cfl::setTexture((cfl::Texture*)((s32)b120 + 0x78), (cfl::Shader*)field<s32>(b120, 0xE8), 0x2701, NULL, NULL, NULL);
        field<s32>(b120, 0xC) = data_003A7A94;
        field<s32>(b120, 0x8) = (s32)(s32)0xFF000000;
        nngxAddCmdlist((void*)((s32)b120 + 8), 8, true);
        cfl::drawQuad((cfl::Shader*)field<s32>(b120, 0xE8), false, true, 0.0f, (f32)v26, 0.0f, (f32)v27, 0.0f);
    }
    if (field<s32>(b120, 0x10) != 0) {
        cfl::setCombiner((cfl::Shader*)field<s32>(b120, 0xE8), cCflCombiner_TextureAlpha, true);
        cfl::setTexture((cfl::Texture*)((s32)b120 + 16), (cfl::Shader*)field<s32>(b120, 0xE8), 0x2701, NULL, NULL, NULL);
        s32 modelFlags2 = work->mModelFlags;
        s32 v65 = data_003A7A94;
        field<s32>(b120, 0x8) = (s32)((u32)modelFlags2 >> 0x1F) == 0 ? sCflHairColors[work->mCharInfo.mBeardColor] : sCflReplacementColor;
        field<s32>(b120, 0xC) = v65;
        nngxAddCmdlist((void*)((s32)b120 + 8), 8, true);
        cfl::drawQuad((cfl::Shader*)field<s32>(b120, 0xE8), false, true, 0.0f, (f32)v26, 0.0f, (f32)v27, 0.0f);
    }
    nngxSplitDrawCmdlist();
    glGetError();
    nngxRunCmdlist();
    nngxWaitCmdlistDone();
    nngxClearCmdlist();
    glGetError();
    glGetError();
    copy<4>(b120, (void*)cCflDisableTextureCommand);
    nngxAddCmdlist(b120, 16, true);
    cfl::deleteTexture((cfl::Texture*)((s32)b120 + 16));
    cfl::deleteTexture((cfl::Texture*)((s32)b120 + 0x44));
    cfl::deleteTexture((cfl::Texture*)((s32)b120 + 0x78));
    work->mHeadFrontTranslate.x += work->mHairTranslate.x;
    work->mHeadSideTranslate.x += work->mHairTranslate.x;
    work->mHeadTopTranslate.x += work->mHairTranslate.x;
    work->mHeadFrontTranslate.y += work->mHairTranslate.y;
    work->mHeadSideTranslate.y += work->mHairTranslate.y;
    work->mHeadTopTranslate.y += work->mHairTranslate.y;
    work->mHeadFrontTranslate.z += work->mHairTranslate.z;
    work->mHeadSideTranslate.z += work->mHairTranslate.z;
    work->mHeadTopTranslate.z += work->mHairTranslate.z;
    cfl::convertCoordinate(&work->mHatTranslate);
    cfl::convertCoordinate(&work->mHeadFrontRotate);
    cfl::convertCoordinate(&work->mHeadFrontTranslate);
    cfl::convertCoordinate(&work->mHeadSideRotate);
    cfl::convertCoordinate(&work->mHeadSideTranslate);
    cfl::convertCoordinate(&work->mHeadTopRotate);
    cfl::convertCoordinate(&work->mHeadTopTranslate);
}

CflDataSource MiiIconDefault::getSource()
{
    return cCflDataSource_Default;
}

MiiIconDefault::MiiIconDefault(s32 index)
{
    mIsLoaded = false;
    mIndex = index;
}

bool MiiIcon::load()
{
    bool v2;
    if (isLoaded()) {
        v2 = true;
    } else {
        v2 = isLoadable();
        if (v2) {
            if (cfl::getStoreData(&mStoreData, getSource(), field<u16>(this, 0x68)) == cCflResult_Success) {
                v2 = true;
                mIsLoaded = v2;
            } else {
                v2 = false;
            }
        }
    }
    return v2;
}

void MiiIcon::draw(s32 texture, s32 expression, cfl::IconDesc* desc)
{
    cfl::makeIcon(texture, cCflDataSource_StoreDataOfficial, &mStoreData, 0, expression, desc);
}

bool nn::ubl::isInBlockList(s32 idLow, s32 idHigh)
{
    nn::ubl::ListEntry* entry;
    s32 idLow2;
    s32 v = 0;
    s32 sIsUblInitialized2 = sIsUblInitialized;
    if (sIsUblInitialized2 != 0) {
        s32 i = 0;
        for (;;) {
            entry = &sUblLocalList[i];
            idLow2 = entry->mIdLow;
            if (idHigh == entry->mIdHigh && idLow == idLow2 && entry->mKind != 7) break;
            i++;
            if ((u32)i < 0x3E8) continue;
        L18:;
            sIsUblInitialized2 = v;
            return sIsUblInitialized2;
        }
        v = 1;
        goto L18;
    }
    return sIsUblInitialized2;
}

s32 getVertexAttributeRegister(s32 program, s32 location)
{
    nngx::Program* programs = sProgramState->mPrograms[(program & 0x1FF)];
    if (programs) {
        while (programs->mId != program) {
            programs = programs->mNext;
            if (!programs) break;
        }
    }
    return programs->mVertexAttributes[location].mRegister;
}

void getUniformRegister(s32 location, s32* shaderType, s32* type, s32* registerIndex, s32* registerNum, s32* mask)
{
    nngx::Program* program = sProgramState->mPrograms[((-0x1E01) & (u32)location >> 0x13)];
    if (program) {
        while (program->mId != (s32)((u32)location >> 0x13)) {
            program = program->mNext;
            if (!program) break;
        }
    }
    s32 uniformIndex = (u32)(location << 0xE) >> 0x15;
    s32 info = program->mUniforms[uniformIndex].mInfo;
    *shaderType = (info & 0x400) == 0 ? 0x8B31 : 0x6001;
    if ((info & 0x10000) == 0) {
        s32 v3 = 0;
        *type = 0x1406;
        s32 v4 = (s32)((u8*)program + ((u32)info >> 0x18) * 4);
        *registerIndex = (info & 0x400) == 0 ? field<s32>(v4, 0x30) : field<s32>(v4, 0x1C4);
        *registerNum = (u32)(info << 8) >> 0x19;
        *mask = v3;
        s32 v5 = v3;
        if ((info & 0x2000) == 0) {
            v3 = lsl(1, v5 + ((u32)(info << 0x13) >> 0x1E));
            v5 = 1;
        }
        s32 v6 = (s32)((u32)(info << 0x11) >> 0x1E) + 1;
        s32 v7 = (u32)v6 >> 1;
        if (v7 != 0) {
            do {
                s32 v8 = v5 + ((u32)(info << 0x13) >> 0x1E);
                v5 += 2;
                v3 = v3 | lsl(1, v8) | lsl(1, v8 + 1);
                v7--;
            } while (v7 != 0);
        }
        *mask = v3;
    } else if ((info & 0x6000) != 0) {
        if ((info & 0x6000) == 0x4000) {
            *type = 0x1404;
            *registerIndex = (u32)info >> 0x18;
            *registerNum = (u32)(info << 8) >> 0x19;
            *mask = 7;
        }
    } else {
        *type = 0x8B56;
        *registerIndex = (u32)info >> 0x18;
        *registerNum = (u32)(info << 8) >> 0x19;
        *mask = 1;
    }
    *registerIndex = *registerIndex + (location & 0x7F);
    *registerNum = *registerNum - (location & 0x7F);
}

bool MiiIconDefault::isLoadable()
{
    return mIndex < 6 ? 1 : 0;
}

bool MiiIcon::isLoaded()
{
    return mIsLoaded;
}
