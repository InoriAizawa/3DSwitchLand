#include "Library/Cfl/CflCharInfo.hpp"

#include "Library/Cfl/AuthorID.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseLoad.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflResourceKind.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/CflTextureFormat.hpp"
#include "Library/Cfl/Coordinate.hpp"
#include "Library/Cfl/FileFunctionTable.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Cfl/MiiDataCore.hpp"
#include "Library/Cfl/S_003D7C0C.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Library/Message/LmsMessage.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/ArchiveEntry.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/ExpHeap.hpp"
#include "Library/Nn/ExtSaveDataPath.hpp"
#include "Library/Nn/FileBaseSetPosition.hpp"
#include "Library/Nn/FsExtSaveData.hpp"
#include "Library/Nn/FsFileAccess.hpp"
#include "Library/Nn/FsFindArchive.hpp"
#include "Library/Nn/FsRegisterArchive.hpp"
#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RomFileStream.hpp"
#include "Library/Nw/SinCosSample.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Save/SaveDataHeader.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/MethodTreeLock.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/GameSystem.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern u32 cCflDrawStateCommand[26];
extern f32 sCflQuadNormals[12];

s32 nn::fs::FileBase::tryWrite(s32* writtenSize, void* buffer, u32 size, bool doesFlush)
{
    s32 writtenNow;
    s32 newFile;
    s32 result;
    s32 chunkSize;
    u32 positionLow2;
    s32 newPositionHigh;
    s32 lastChunkSize;
    void* data;
    s32 file;
    s32 positionHigh;
    u32 positionLow;
L0_0:;
    u32 restSize = size;
    u32 firstSize = restSize;
    s32 totalSize = 0;
    if ((s32)firstSize == 0) goto L29;
L8:;
    data = buffer;
    file = mFile;
    positionHigh = mPositionHigh;
    positionLow = mPositionLow;
    if (doesFlush) goto LE_1;
LF_1:;
    newFile = file | 1;
L10:;
    mFile = newFile;
    result = nn::fs::writeFile(&writtenNow, (void*)(mFile & ~1), positionLow, positionHigh, data, restSize, doesFlush);
    if ((s32)((u32)result >> 0x1F) != 0) goto L2B;
L1D:;
    chunkSize = writtenNow;
    positionLow2 = mPositionLow;
    totalSize += chunkSize;
    newPositionHigh = mPositionHigh + (chunkSize >> 0x1F) + ((u32)(positionLow2 + chunkSize) < (u32)chunkSize);
    mPositionLow = positionLow2 + chunkSize;
    mPositionHigh = newPositionHigh;
    lastChunkSize = writtenNow;
    if (lastChunkSize != (s32)restSize && lastChunkSize != 0) goto L26_1;
    goto L29;
L26_1:;
    data = (u8*)data + lastChunkSize;
    restSize -= lastChunkSize;
    file = mFile;
    positionHigh = mPositionHigh;
    positionLow = mPositionLow;
    if (doesFlush) goto LE_1;
    goto LF_1;
LE_1:;
    newFile = file & ~1;
    goto L10;
L29:;
    result = 0;
    *writtenSize = totalSize;
L2B:;
    return result;
}

// The size is 64 bits wide, so it starts in the third register and the second one stays unused.
s32 nn::fs::createFile(const char16* path, s32 unused, s32 sizeLow, s32 sizeHigh)
{
    s32 pathParam[3];
    char16 letter;
    const char16* localPath = path;
    void* archive = nn::fs::findArchive(path);
    if (!archive) return (s32)(s32)0xC8804465;
    do {
        letter = *localPath;
        localPath = &localPath[1];
    } while (letter != 0x3A);
    field<s32>(pathParam, 0x0) = 4;
    field<s32>(pathParam, 0x4) = (s32)localPath;
    field<s32>(pathParam, 0x8) = (al::getStringLength(localPath) + 1) * 2;
    return vcall<s32>(archive, 0x18, (s32)pathParam, sizeLow, sizeHigh);
}

void cfl::drawQuad(cfl::Shader* shader, bool usesNormals, bool usesTexCoords, f32 left, f32 right, f32 bottom, f32 top, f32 z)
{
    f32 positions[12];
    f32* texCoords = (f32*)usesTexCoords;
    positions[0] = left;
    positions[1] = bottom;
    positions[2] = z;
    positions[3] = right;
    positions[4] = bottom;
    positions[5] = z;
    positions[6] = right;
    if (usesTexCoords) texCoords = &sCflQuadTexCoords[0];
    positions[7] = top;
    f32* normals = (f32*)usesNormals;
    positions[8] = z;
    if (usesNormals) normals = &sCflQuadNormals[0];
    positions[9] = left;
    positions[10] = top;
    positions[11] = z;
    cfl::drawPrimitive(shader, 5, 4, &sCflQuadIndices[0], (f32*)positions, normals, texCoords);
}

// Writes the commands for color, depth and blending.
void cfl::setDrawState(bool writesColor, bool testsDepth, bool writesDepth, bool isBlending, u32 blendFunc)
{
    s32 commands[26];
    s32 colorReadMask;
    memcpy(commands, (void*)cCflDrawStateCommand, 0x68);
    s32 colorWriteBit = !writesColor ? 0 : 1;
    s32 v3 = isBlending;
    s32 v4 = 0;
    field<s32>(commands, 0x8) = blendFunc;
    field<s32>(commands, 0x10) = (!writesDepth ? writesDepth : 0x1000) | ((colorWriteBit == 0 ? 0 : 0x100) | (!testsDepth ? testsDepth : 1) | (colorWriteBit == 0 ? 0 : 0x200) | (colorWriteBit == 0 ? 0 : 0x400)) | 0x840;
    if (v3 == v4) {
        v3 = writesColor;
        v4 = 0;
        if (v3 != v4) {
            colorReadMask = 0;
            goto L25;
        }
    }
    colorReadMask = 0xF;
L25:;
    field<s32>(commands, 0x48) = colorReadMask;
    s32 accessesDepth = testsDepth | writesDepth;
    if (accessesDepth != 0) accessesDepth = 1;
    field<s32>(commands, 0x58) = accessesDepth << 1;
    field<s32>(commands, 0x60) = (!writesDepth ? writesDepth : 1) << 1;
    nngxAddCmdlist(commands, 0x68, true);
}

void cfl::setIdentityModelMatrix(bool usesCmdlist)
{
    sead::Matrix34f matrix;
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&matrix, &sIdentityMtx34);
    cfl::setModelViewMatrix(&matrix, &matrix, usesCmdlist);
}

void cfl::makeOrthoMatrix(sead::Matrix44f* out, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far)
{
    f32 inverseWidth = 1.0f / (right - left);
    f32 x2 = 1.0f / (top - bottom);
    f32 x3 = 1.0f / (far - near);
    out->m[1] = 0.0f;
    out->m[2] = 0.0f;
    out->m[4] = 0.0f;
    out->m[6] = 0.0f;
    out->m[8] = 0.0f;
    out->m[9] = 0.0f;
    out->m[12] = 0.0f;
    out->m[13] = 0.0f;
    out->m[14] = 0.0f;
    out->m[15] = 1.0f;
    out->m[0] = inverseWidth * 2.0f;
    out->m[3] = -(right + left) * inverseWidth;
    out->m[5] = x2 * 2.0f;
    out->m[7] = -(top + bottom) * x2;
    out->m[10] = x3;
    out->m[11] = near * x3;
}

s32 LMSi_SearchBlockByName(LmsBinary* binary, const char* name)
{
    s32 blockIndex = 0;
    if (binary->mBlockNum != 0) {
        while (LMSi_MemCmp(&binary->mBlocks[blockIndex].mMagic[0], name, 4) == 0) {
            blockIndex = (u16)(blockIndex + 1);
            if (binary->mBlockNum <= (u32)blockIndex) return -1;
        }
        return blockIndex;
    }
    return -1;
}

void* LMSi_Malloc(s32 size)
{
    return (void*)((s32 (*)(s32))sMessageAllocFunc)(size);
}

s32 LMS_GetTextIndexByLabel(LmsBinary* message, const char* label)
{
    u8 labelLength;
    s32 textIndex;
    s32 length = 0;
    s32 labelBlock = message->mLabelBlock;
    if (labelBlock != -1) {
        if (*label != 0) {
            do {
                length++;
            } while (label[length] != 0);
        }
        LmsBlock* lmsBlock = &message->mBlocks[labelBlock];
        s32 hashIndex = LMSi_GetHashTableIndexFromLabel(label, lmsBlock->mData->mNum);
        LmsBlockData* data = lmsBlock->mData;
        s32 labelNum = data[hashIndex * 2 + 1].mNum;
        s32 labelOffset = data[hashIndex * 2 + 2].mNum;
        s32 labelIndex = 0;
        if (labelNum != 0) {
            for (;;) {
                LmsBlockData* data2 = lmsBlock->mData;
                labelLength = field<u8>(data2, labelOffset);
                if (labelLength == length && LMSi_MemCmp(label, (const char*)((u8*)data2 + labelOffset + 0x1), labelLength) != 0) break;
                labelIndex++;
                labelOffset = labelOffset + labelLength + 5;
                if ((u32)labelIndex >= (u32)labelNum) return -1;
            }
            textIndex = field<s32>(lmsBlock->mData, labelOffset + labelLength + 0x1);
            return textIndex;
        }
        return -1;
    }
    textIndex = -2;
    return textIndex;
}

void cfl::clearCreateID(cfl::CreateID* id)
{
    field<s32>(id, 0x0) = 0;
    field<s32>(id, 0x4) = 0;
    id->mValue[4] = 0;
}

void cfl::stepReadFile(cfl::FileAccessor* file)
{
    s32 callback;
    s32 seekResult;
    CflResult readState;
    s32 readResult;
    CflResult finalResult;
    s32 finalDetailResult;
    cfl::Manager* manager2;
    CflResult result5;
    s32 state;
    for (;;) {
        state = file->mState;
        if (state != 0) {
            if (state != 1) break;
            file->mState = 2;
            readState = file->mResult;
            if (readState != cCflResult_Success) {
                if (readState == cCflResult_Busy) return;
            } else {
                if (file->mDetailResult == file->mPosition) {
                    void* buffer = file->mBuffer;
                    s32 bufferSize = file->mBufferSize;
                    if (!file->mFunctions->mRead) {
                        readResult = 3;
                    } else {
                        readResult = vcall<s32>(file, 0x1C, (s32)buffer, bufferSize);
                    }
                    file->mResult = (CflResult)readResult;
                    if (readResult != 0xA) continue;
                    return;
                }
                file->mResult = cCflResult_NoDatabase;
            }
            finalResult = file->mResult;
            finalDetailResult = file->mDetailResult;
            cfl::getManager()->mIsBusy = false;
            manager2 = cfl::getManager();
            result5 = manager2->mResult;
            if (result5 == cCflResult_Success || result5 == cCflResult_Busy) {
                cfl::getManager()->mResult = finalResult;
                cfl::getManager()->mDetailResult = finalDetailResult;
            }
            callback = file->mCallback;
            if (callback == 0) return;
        L67:;
            ((void (*)(s32, s32))callback)((s32)file, file->mDetailResult);
            return;
        }
        file->mState = 1;
        s32 position = file->mPosition;
        if (!file->mFunctions->mSeek) {
            seekResult = 3;
        } else {
            seekResult = vcall<s32>(file, 0x24, position);
        }
        file->mResult = (CflResult)seekResult;
        if (seekResult != 0xA) continue;
        return;
    }
    if (state != 2) return;
    file->mState = 3;
    if (file->mResult == cCflResult_Success) {
        if (file->mDetailResult == file->mBufferSize) goto L55;
        file->mResult = cCflResult_NoDatabase;
    }
    __aeabi_memclr(file->mBuffer, file->mBufferSize);
    if (file->mResult == cCflResult_Busy) return;
L55:;
    CflResult result = file->mResult;
    s32 detailResult = file->mDetailResult;
    cfl::getManager()->mIsBusy = false;
    cfl::Manager* manager = cfl::getManager();
    CflResult result2 = manager->mResult;
    if (result2 == cCflResult_Success || result2 == cCflResult_Busy) {
        cfl::getManager()->mResult = result;
        cfl::getManager()->mDetailResult = detailResult;
    }
    callback = file->mCallback;
    if (callback == 0) return;
    goto L67;
}

void cfl::stepCloseFile(cfl::FileAccessor* file)
{
    s32 closeResult;
    s32 state;
    for (;;) {
        state = file->mState;
        if (state != 0) break;
        file->mState = 1;
        cfl::Manager* manager3 = cfl::getManager();
        manager3->mResultBeforeClose = manager3->mResult;
        manager3->mDetailResultBeforeClose = manager3->mDetailResult;
        if (!file->mFunctions->mClose) {
            closeResult = 3;
        } else {
            closeResult = vcall<s32>(file, 0x14);
        }
        file->mResult = (CflResult)closeResult;
        if (closeResult != 0xA) continue;
        return;
    }
    if (state != 1) return;
    file->mState = 2;
    s32 detailResult = file->mDetailResult;
    if (detailResult == 0) {
        file->mIsOpen = false;
        cfl::Manager* manager = cfl::getManager();
        file->mResult = manager->mResultBeforeClose;
        detailResult = manager->mDetailResultBeforeClose;
        file->mDetailResult = detailResult;
    }
    CflResult result = file->mResult;
    if (result == cCflResult_Busy) return;
    s32 finalDetailResult = detailResult;
    cfl::getManager()->mIsBusy = false;
    cfl::Manager* manager2 = cfl::getManager();
    CflResult result2 = manager2->mResult;
    if (result2 == cCflResult_Success || result2 == cCflResult_Busy) {
        cfl::getManager()->mResult = result;
        cfl::getManager()->mDetailResult = finalDetailResult;
    }
    s32 callback = file->mCallback;
    if (callback == 0) return;
    ((void (*)(s32, s32))callback)((s32)file, file->mDetailResult);
}

void cfl::copyAuthorID(cfl::AuthorID* out, cfl::AuthorID* in)
{
    out->mValue[0] = in->mValue[0];
    out->mValue[1] = in->mValue[1];
    out->mValue[2] = in->mValue[2];
    out->mValue[3] = in->mValue[3];
}

s32 nn::fs::mountSharedExtSaveData(const char* archiveName)
{
    void* archive;
    nn::fs::ExtSaveDataPath extSaveDataPath;
    field<s32>(&extSaveDataPath, 0x0) = 0;
    extSaveDataPath.mIdHigh = 0;
    s32 result = nn::fs::openSharedExtSaveData(&archive, &extSaveDataPath);
    if ((s32)((u32)result >> 0x1F) == 0) {
        s32 registerResult = nn::fs::registerArchive(archiveName, archive);
        if ((s32)((u32)registerResult >> 0x1F) == 0) return 0;
        s32 openedArchive = (s32)archive;
        vcall<void>(openedArchive, 0x28);
        result = registerResult;
    }
    return result;
}

void cfl::loadTexture(cfl::Texture* texture, CflResourceKind kind, s32 index, s32 memoryArea)
{
    void* data;
    s32 dataSize = cfl::readResource(NULL, kind, index);
    if (dataSize <= 0) {
        data = NULL;
    } else {
        void* newData = cfl::allocate(dataSize, 32);
        data = newData;
        cfl::readResource(newData, kind, index);
    }
    cfl::initTextureFromData(texture, (cfl::TextureHead*)data, memoryArea);
    if (memoryArea != 0x10000) {
        nngxSplitDrawCmdlist();
        glGetError();
        nngxRunCmdlist();
        nngxWaitCmdlistDone();
        nngxClearCmdlist();
        glGetError();
    }
    cfl::deallocate(data);
}

void cfl::deallocate(void* memory)
{
    if (!memory) return;
    sCflManager->mHeap->free(memory);
}

void nngxClearCmdlist()
{
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    if (sBoundCommandList2 && (sBoundCommandList2->mBuffer || sBoundCommandList2->mRequests)) {
        __aeabi_memclr(sBoundCommandList2->mRequests, sBoundCommandList2->mRequestNum * 7 << 2);
        sBoundCommandList2->mUsedBufferSize = 0;
        sBoundCommandList2->mRunBufferSize = 0;
        sBoundCommandList2->mRequestNum = 0;
        sBoundCommandList2->mRunRequestNum = 0;
        sBoundCommandList2->mSplitOffset = 0;
        sBoundCommandList2->mStartedRequestNum = 0;
        u8* buffer = sBoundCommandList2->mBuffer;
        sCommandPointer = (u32*)buffer;
        sCommandBufferEnd = (u32*)&buffer[sBoundCommandList2->mBufferSize];
    }
}

void nngxWaitCmdlistDone()
{
    while (sIsCommandListBusy) {
        nn::gxlow::waitInterrupt();
    }
}

void nngxRunCmdlist()
{
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    if (!sBoundCommandList2) return;
    if (sIsCommandListBusy) return;
    sRunningCommandList = sBoundCommandList2;
    sIsCommandListRunning = true;
    if (sBoundCommandList2->mRunRequestNum >= sBoundCommandList2->mRequestNum) return;
    sIsCommandListBusy = true;
    if (sBoundCommandList2->mRunMode != 0x300) return;
    nn::gxlow::disableInterrupts();
    nngx::runNextRequest();
    nn::gxlow::enableInterrupts();
}

void* cfl::allocate(s32 size, s32 alignment)
{
    return sCflManager->mHeap->alloc(size, alignment, 0, 0, false);
}

bool cfl::isCharInfoValid(cfl::CharInfo* charInfo, bool isCheckName)
{
    if (charInfo->mFaceType <= 0xB && charInfo->mSkinColor <= 5 && charInfo->mFaceWrinkle <= 0xB && charInfo->mFaceMakeup <= 0xB && charInfo->mHairType <= 0x83 && charInfo->mHairColor <= 7 && charInfo->mHairFlip <= 1 && charInfo->mEyeType <= 0x3B && charInfo->mEyeColor <= 5 && charInfo->mEyeScale <= 7 && charInfo->mEyeAspect <= 6 && charInfo->mEyeRotate <= 7) {
        s32 eyeSpacing = charInfo->mEyeSpacing;
        if (eyeSpacing >= 0 && eyeSpacing <= 0xC) {
            s32 eyeY = charInfo->mEyeY;
            if (eyeY >= 0 && eyeY <= 0x12 && charInfo->mEyebrowType <= 0x17 && charInfo->mEyebrowColor <= 7 && charInfo->mEyebrowScale <= 8 && charInfo->mEyebrowAspect <= 6 && charInfo->mEyebrowRotate <= 0xB) {
                s32 eyebrowSpacing = charInfo->mEyebrowSpacing;
                if (eyebrowSpacing >= 0 && eyebrowSpacing <= 0xC) {
                    s32 eyebrowY = charInfo->mEyebrowY;
                    if (eyebrowY >= 3 && eyebrowY <= 0x12 && charInfo->mNoseType <= 0x11 && charInfo->mNoseScale <= 8 && charInfo->mNoseY <= 0x12 && charInfo->mMouthType <= 0x23 && charInfo->mMouthColor <= 4 && charInfo->mMouthScale <= 8 && charInfo->mMouthAspect <= 6 && charInfo->mMouthY <= 0x12 && charInfo->mMustacheType <= 5 && charInfo->mBeardType <= 5 && charInfo->mBeardColor <= 7 && charInfo->mMustacheScale <= 8 && charInfo->mMustacheY <= 16 && charInfo->mGlassType <= 8 && charInfo->mGlassColor <= 5 && charInfo->mGlassScale <= 7 && charInfo->mGlassY <= 0x14 && charInfo->mMoleType <= 1 && charInfo->mMoleScale <= 8 && charInfo->mMoleX <= 16 && charInfo->mMoleY <= 0x1E) {
                        if (isCheckName) {
                            if (charInfo->mName[0] == 0) return false;
                            for (s32 i = 0; i < 0xA; i++) {
                                u16 name = charInfo->mName[i];
                                if (name == 0) break;
                                if (name == 0x25 || name == 0x5C) return false;
                            }
                            for (s32 j = 0; j < 0xA; j++) {
                                u16 creatorName = charInfo->mCreatorName[j];
                                if (creatorName == 0) break;
                                if (creatorName == 0x25 || creatorName == 0x5C) return false;
                            }
                        }
                        if (charInfo->mHeight <= 128 && charInfo->mBuild <= 128) {
                            s32 gender = charInfo->mGender;
                            if (gender <= 1) {
                                s32 birthMonth = charInfo->mBirthMonth;
                                s32 birthDay = charInfo->mBirthDay;
                                s32 isBirthdayValid = 0;
                                if ((birthMonth | birthDay) == 0 || (birthMonth != 0 && birthDay != 0 && (u32)(birthMonth - 1) <= 0xB && cfl::getDayNum(birthMonth) >= birthDay)) isBirthdayValid = 1;
                                if (isBirthdayValid != 0 && charInfo->mFavoriteColor <= 0xB && charInfo->mRegionMove <= 3 && charInfo->mFontRegion <= 3 && charInfo->mRoomIndex <= 9 && charInfo->mPositionInRoom <= 9 && (u32)(charInfo->mBirthPlatform - 1) < 3) {
                                    if (&charInfo->mCreateID) {
                                        s32 isIDEmpty = charInfo->mCreateID.mValue[0] == 0 && charInfo->mCreateID.mValue[1] == 0 && charInfo->mCreateID.mValue[2] == 0 && charInfo->mCreateID.mValue[3] == 0 && charInfo->mCreateID.mValue[4] == 0 ? 1 : 0;
                                        if (isIDEmpty != 0) return true;
                                    }
                                    u8 idFlags = field<u8>(charInfo, 0x108);
                                    if ((s32)((u32)(idFlags & 32) >> 5) == 0 && (s32)((u32)(idFlags & 128) >> 7) == 0 && charInfo->mIsLocalOnly == 0) return false;
                                    return true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool cfl::isTemporaryMii(cfl::CreateID* id)
{
    return (u32)(field<u8>(id, 0x0) & 32) >> 5;
}

void cfl::unpackCharInfo(cfl::CharInfo* charInfo, cfl::MiiDataCore* data, bool isWithBirthday, u16* creatorName)
{
    charInfo->mVersion = (u8)data->mInfo;
    charInfo->mFaceType = (u32)(data->mFace << 0x1B) >> 0x1C;
    charInfo->mSkinColor = (u32)(data->mFace << 0x18) >> 0x1D;
    charInfo->mFaceWrinkle = (u32)(data->mFace << 0x14) >> 0x1C;
    charInfo->mFaceMakeup = data->mFace >> 0xC;
    charInfo->mHairType = (u8)data->mHair;
    charInfo->mHairColor = (u32)(data->mHair << 0x15) >> 0x1D;
    charInfo->mHairFlip = (u32)(data->mHair << 0x14) >> 0x1F;
    charInfo->mEyeType = data->mEye & 0x3F;
    charInfo->mEyeColor = (u32)(data->mEye << 0x17) >> 0x1D;
    charInfo->mEyeScale = (u32)(data->mEye << 0x13) >> 0x1C;
    charInfo->mEyeAspect = data->mEye >> 0xD;
    charInfo->mEyeRotate = data->mEyePosition & 0x1F;
    charInfo->mEyeSpacing = (u32)(data->mEyePosition << 0x17) >> 0x1C;
    charInfo->mEyeY = (u32)(data->mEyePosition << 0x12) >> 0x1B;
    charInfo->mEyebrowType = data->mEyebrow & 0x1F;
    charInfo->mEyebrowColor = (u32)(data->mEyebrow << 0x18) >> 0x1D;
    charInfo->mEyebrowScale = (u32)(data->mEyebrow << 0x14) >> 0x1C;
    charInfo->mEyebrowAspect = (u32)(data->mEyebrow << 0x11) >> 0x1D;
    charInfo->mEyebrowRotate = data->mEyebrowPosition & 0x1F;
    charInfo->mEyebrowSpacing = (u32)(data->mEyebrowPosition << 0x17) >> 0x1C;
    charInfo->mEyebrowY = (u32)(data->mEyebrowPosition << 0x12) >> 0x1B;
    charInfo->mNoseType = data->mNose & 0x1F;
    charInfo->mNoseScale = (u32)(data->mNose << 0x17) >> 0x1C;
    charInfo->mNoseY = (u32)(data->mNose << 0x12) >> 0x1B;
    charInfo->mMouthType = data->mMouth & 0x3F;
    charInfo->mMouthColor = (u32)(data->mMouth << 0x17) >> 0x1D;
    charInfo->mMouthScale = (u32)(data->mMouth << 0x13) >> 0x1C;
    charInfo->mMouthAspect = data->mMouth >> 0xD;
    charInfo->mMouthY = data->mMouthMustache & 0x1F;
    charInfo->mMustacheType = (u32)(data->mMouthMustache << 0x18) >> 0x1D;
    charInfo->mBeardType = data->mBeard & 7;
    charInfo->mBeardColor = (u32)(data->mBeard << 0x1A) >> 0x1D;
    charInfo->mMustacheScale = (u32)(data->mBeard << 0x16) >> 0x1C;
    charInfo->mMustacheY = (u32)(data->mBeard << 0x11) >> 0x1B;
    charInfo->mGlassType = data->mGlass & 0xF;
    charInfo->mGlassColor = (u32)(data->mGlass << 0x19) >> 0x1D;
    charInfo->mGlassScale = (u32)(data->mGlass << 0x15) >> 0x1C;
    charInfo->mGlassY = data->mGlass >> 0xB;
    charInfo->mMoleType = data->mMole & 1;
    charInfo->mMoleScale = (u32)(data->mMole << 0x1B) >> 0x1C;
    charInfo->mMoleX = (u32)(data->mMole << 0x16) >> 0x1B;
    charInfo->mMoleY = (u32)(data->mMole << 0x11) >> 0x1B;
    charInfo->mHeight = data->mHeight;
    charInfo->mBuild = data->mBuild;
    charInfo->mGender = data->mPersonal & 1;
    charInfo->mFavoriteColor = (u32)(data->mPersonal << 0x12) >> 0x1C;
    charInfo->mIsFavorite = (u32)(data->mPersonal & 0x4000) >> 0xE;
    charInfo->mIsCopyable = (data->mInfo & 0x100) >> 8;
    charInfo->mHasNgWord = (data->mInfo & 0x200) >> 9;
    charInfo->mIsLocalOnly = data->mFace & 1;
    charInfo->mRegionMove = data->mInfo << 0x14 >> 0x1E;
    charInfo->mFontRegion = data->mInfo << 0x12 >> 0x1E;
    charInfo->mRoomIndex = data->mInfo << 0xC >> 0x1C;
    charInfo->mPositionInRoom = data->mInfo << 8 >> 0x1C;
    charInfo->mBirthPlatform = data->mInfo << 1 >> 0x1D;
    charInfo->mAuthorType = data->mInfo << 4 >> 0x1C;
    charInfo->mAuthorID = data->mAuthorID;
    memcpy((void*)charInfo->mName, (void*)data->mName, 0x14);
    charInfo->mName[10] = 0;
    cfl::copyCreateID(&charInfo->mCreateID, &data->mCreateID);
    if (!isWithBirthday) {
        charInfo->mBirthMonth = 0;
        charInfo->mBirthDay = 0;
    } else {
        charInfo->mBirthMonth = (u32)(data->mPersonal << 0x1B) >> 0x1C;
        charInfo->mBirthDay = (u32)(data->mPersonal << 0x16) >> 0x1B;
    }
    if (!creatorName) {
        __aeabi_memclr((void*)charInfo->mCreatorName, 0x14);
    } else {
        memcpy((void*)charInfo->mCreatorName, creatorName, 0x14);
    }
    charInfo->mCreatorName[10] = 0;
}

s32 cfl::calcCrc16(s32 crc, void* data, s32 size)
{
    s32 value = (u16)crc;
    s32 byteIndex = 0;
    if (size != 0) {
        do {
            for (s32 bitCount = 4; bitCount != 0; bitCount--) {
                s32 shifted = (value & 0x8000) == 0 ? 0xFFFF & value << 1 : (u16)(0x1021 ^ value << 1);
                value = (shifted & 0x8000) == 0 ? 0xFFFF & shifted << 1 : (u16)(0x1021 ^ shifted << 1);
            }
            u8 byte = field<u8>(data, 0x0);
            data = (u8*)data + 0x1;
            byteIndex++;
            value ^= byte;
        } while ((u32)byteIndex < (u32)size);
    }
    return value;
}

void* copy8BytesUnaligned(void* src, void* dst)
{
    copy8Bytes(dst, src);
    return dst;
}

void copy8Bytes(void* dst, void* src)
{
    field<u8>(dst, 0x0) = field<u8>(src, 0x0);
    field<u8>(dst, 0x1) = field<u8>(src, 0x1);
    field<u8>(dst, 0x2) = field<u8>(src, 0x2);
    field<u8>(dst, 0x3) = field<u8>(src, 0x3);
    field<u8>(dst, 0x4) = field<u8>(src, 0x4);
    field<u8>(dst, 0x5) = field<u8>(src, 0x5);
    field<u8>(dst, 0x6) = field<u8>(src, 0x6);
    field<u8>(dst, 0x7) = field<u8>(src, 0x7);
}

void* cfl::allocateWork(void** work, s32* workSize, s32 size)
{
    void* start = *work;
    s32 restSize = *workSize;
    s32 padding = -((s32)start) & 0x1F;
    *work = (u8*)start + padding + size;
    *workSize = restSize - (padding + size);
    __aeabi_memclr((u8*)start + padding, size);
    return (u8*)start + padding;
}

s32 strlcpy(const char* dst, const char* src, s32 size)
{
    s32 word;
    const char* last = &dst[size - 1];
    const char* srcStart = src;
    if ((((s32)dst | (s32)src) & 3) == 0) {
        for (;;) {
            word = field<s32>(src, 0x0);
            if (&dst[4] > last || (word + (s32)(s32)0xFEFEFEFF & ~word & (s32)0x80808080) != 0) break;
            src = &src[4];
            *(s32*)dst = word;
            dst = &dst[4];
        }
        for (;;) {
            s32 srcWord = field<s32>(src, 0x0);
            if ((srcWord + (s32)(s32)0xFEFEFEFF & ~srcWord & (s32)0x80808080) != 0) break;
            src = &src[4];
        }
        while (*src != 0) {
            src = &src[1];
        }
        for (;;) {
            const char* p3 = dst;
            if (p3 == last) *((char*)dst) = 0;
            if (p3 >= last) break;
            *((char*)dst) = word;
            dst = &dst[1];
            if ((u8)word == 0) break;
            word = (u32)word >> 8;
        }
    } else {
        while (last > dst) {
            char letter = *src;
            if (letter == 0) break;
            src = &src[1];
            *((char*)dst) = letter;
            dst = &dst[1];
        }
        if (dst <= last) *((char*)dst) = 0;
        while (*src != 0) {
            src = &src[1];
        }
    }
    return (s32)&src[(s32)srcStart * -1];
}

void cfl::initTexture(cfl::Texture* texture, s32 width, s32 height, s32 mipNum, s32 wrapS, s32 wrapT, s32 format, void* image, s32 memoryArea, bool isKeepImage)
{
    void* allocator;
    allocator = (void*)mipNum;
    texture->mFormat = (CflTextureFormat)format;
    texture->mWidth = width;
    texture->mHeight = height;
    texture->mMipNum = mipNum;
    texture->mWrapS = wrapS;
    texture->mImage = image;
    texture->mWrapT = wrapT;
    for (;;) {
        s32 lowestWidthBit = -width & width;
        if (lowestWidthBit == width) break;
        width += lowestWidthBit;
    }
    texture->mTextureWidth = width;
    for (;;) {
        s32 lowestHeightBit = -height & height;
        if (lowestHeightBit == height) break;
        height += lowestHeightBit;
    }
    texture->mTextureHeight = height;
    texture->mMemoryArea = memoryArea;
    s32 ownsMemory = image && memoryArea == 0x10000 && isKeepImage ? 0 : 1;
    texture->mOwnsMemory = ownsMemory;
    texture->mId = (s32)texture;
    s32 bitsPerPixel = cCflBitsPerPixel[format];
    s32 dataSize = 0;
    if (mipNum > 0) {
        if ((mipNum & 1) != 0) {
            s32 pixelNum = width * height;
            width >>= 1;
            height >>= 1;
            dataSize = dataSize + ((s32)(pixelNum * bitsPerPixel + ((u32)(pixelNum * bitsPerPixel >> 0x1F) >> 0x1D)) >> 3);
        }
        s32 pairNum = mipNum >> 1;
        s32 oddLevelsSize = 0;
        if (pairNum != 0) {
            do {
                pairNum--;
                s32 bitNum = width * height * bitsPerPixel;
                dataSize = dataSize + ((s32)(bitNum + ((u32)(bitNum >> 0x1F) >> 0x1D)) >> 3);
                s32 nextPixelNum = (width >> 1) * (height >> 1);
                width = width >> 1 >> 1;
                height = height >> 1 >> 1;
                oddLevelsSize = oddLevelsSize + ((s32)(nextPixelNum * bitsPerPixel + ((u32)(nextPixelNum * bitsPerPixel >> 0x1F) >> 0x1D)) >> 3);
            } while (pairNum != 0);
        }
        dataSize += oddLevelsSize;
    }
    if (ownsMemory == 0) {
        texture->mData = (s32)image;
    } else {
        nngxGetAllocator(&allocator, NULL);
        void* newData = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(memoryArea, 0x101, (s32)texture, dataSize);
        texture->mData = (s32)newData;
        if (image) {
            if (memoryArea == 0x10000) {
                memcpy(newData, image, dataSize);
                goto L69;
            }
            flushDataCache(image, dataSize);
            nngxAddVramDmaCommand(image, (void*)texture->mData, dataSize);
            return;
        }
    }
    if (memoryArea != 0x10000) return;
L69:;
    flushDataCache((void*)texture->mData, dataSize);
}

// Turns the axes the way the game's shader for Miis wants them.
void cfl::convertCoordinate(sead::Vector3f* vector)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    bool isFlipY = sCflCoordinate.mIsFlipY;
    if (sCflCoordinate.mIsFlipX) x = -x;
    bool isFlipZ = sCflCoordinate.mIsFlipZ;
    if (isFlipY) y = -y;
    u8 indexX = sCflCoordinate.mIndexX;
    if (isFlipZ) z = -z;
    field<f32>(vector, indexX * 4) = x;
    field<f32>(vector, sCflCoordinate.mIndexY * 4) = y;
    field<f32>(vector, sCflCoordinate.mIndexZ * 4) = z;
}

void nw::math::SinCosFIdx(f32* sin, f32* cos, f32 angle)
{
    f32 absoluteAngle = __builtin_fabsf(angle);
    while (absoluteAngle >= 65536.0f) {
        absoluteAngle -= 65536.0f;
    }
    nw::math::SinCosSample* sinCosSample = &sNwSinCosTable[(u8)(u16)toUInt(absoluteAngle)];
    f32 fraction = absoluteAngle - (f32)(u32)(u16)toUInt(absoluteAngle);
    f32 x3 = sinCosSample->mSin + fraction * sinCosSample->mSinDelta;
    f32 x4 = sinCosSample->mCos + fraction * sinCosSample->mCosDelta;
    if (angle < 0.0f) x3 = -x3;
    *sin = x3;
    *cos = x4;
}

f32 atan2F(f32 y, f32 x)
{
    f32 x4;
    f32 x6;
    f32 x3;
    s32 v = bits(y);
    s32 v2 = bits(x);
    if ((u32)((v << 1) + (s32)(s32)0xE8000000) >= (u32)(s32)(s32)0xE5000000 || (u32)((v2 << 1) + (s32)(s32)0xE8000000) >= (u32)(s32)(s32)0xE5000000) {
        if ((u32)(s32)(s32)0xFF000000 < (u32)(v << 1) || (u32)(s32)(s32)0xFF000000 < (u32)(v2 << 1)) return y + x;
        if ((v | v2) << 1 == 0) {
            v2 |= 0x7F800000;
        } else {
            if ((s32)(s32)0xFF000000 != v << 1 || (s32)(s32)0xFF000000 != v2 << 1) {
                if ((s32)(s32)0xFF000000 == v << 1 || v2 << 1 == 0) {
                    v |= 0x7F800000;
                    v2 &= (s32)0x80000000;
                    goto L2D;
                }
                s32 v3 = v2 << 1;
                if ((v3 ^ v << 1) < 0) goto L2D;
                f32 x2 = v3 >= 0 ? 4294967296.0f : 2.3283064e-10f;
                y *= x2;
                x *= x2;
                v = bits(y);
                v2 = bits(x);
                goto L2D;
            }
            v &= ~0x40000000;
            y = flt(v);
            v2 &= ~0x40000000;
        }
        x = flt(v2);
    }
L2D:;
    s32 v4 = v << 1;
    s32 v5 = ((u32)v4 >> 0x18) - ((u32)(v2 << 1) >> 0x18);
    if (v5 > 0x1B) return (v & (s32)0x80000000) != 0 ? -1.5707964f : 1.5707964f;
    if (v5 < -0x1A) {
        if ((v2 & (s32)0x80000000) != 0) return (v & (s32)0x80000000) != 0 ? -3.1415927f : 3.1415927f;
        f32 x9 = y / x;
        s32 v9 = classifyFloat(bits(x9));
        if (v9 == 4) underflowF();
        return x9;
    }
    if ((u32)v4 <= (u32)(v2 << 1)) {
        if ((v2 & (s32)0x80000000) == 0) {
            x3 = 0.0f;
            x4 = x3;
        } else if ((v & (s32)0x80000000) != 0) {
            x4 = -3.140625f;
            x3 = -0.0009676536f;
        } else {
            x4 = 3.140625f;
            x3 = 0.0009676536f;
        }
    } else {
        f32 x5 = x;
        s32 v6 = v2;
        x = -y;
        s32 v7 = v & (s32)0x80000000;
        v2 = v ^ (s32)0x80000000;
        v = v6;
        y = x5;
        if (v7 != 0) {
            x4 = -1.5703125f;
            x3 = -0.0004838268f;
        } else {
            x4 = 1.5703125f;
            x3 = 0.0004838268f;
        }
    }
    if ((u32)((v2 - v) * 2) >= 0x1000000) {
        x6 = y / x;
    } else {
        s32 v8 = (v ^ v2) & (s32)0x80000000;
        f32 x7 = v8 != 0 ? -0.5f : 0.5f;
        if (v8 != 0) {
            x3 -= 0.000024562125f;
            x4 -= 0.46362305f;
        } else {
            x3 += 0.000024562125f;
        }
        f32 x8 = y;
        if (v8 == 0) x4 += 0.46362305f;
        x6 = (x8 - x7 * x) / (x + y * x7);
    }
    return x3 + x6 * (x6 * x6) * (-0.33333325f + x6 * x6 * (0.19998313f + x6 * x6 * (-0.14229225f + x6 * x6 * (0.104355924f + x6 * x6 * -0.056073356f)))) + x6 + x4;
}

void cfl::copyCreateID(cfl::CreateID* out, cfl::CreateID* in)
{
    copy<2>(out, in);
    out->mValue[4] = in->mValue[4];
}

void cfl::copyString(u16* out, u16* in, s32 num)
{
    s32 i = 0;
    if (num <= 0) return;
    for (;;) {
        u16 letter = in[i];
        u16* p = &out[i];
        i++;
        *p = letter;
        if ((u16)letter == 0) break;
        if (i >= num) return;
    }
    s32 restNum = num - i;
    if (restNum > 0) {
        u16* rest = &out[i - 1];
        if ((restNum & 1) != 0) {
            rest[1] = 0;
            rest = &rest[1];
        }
        s32 v2 = restNum >> 1;
        if (v2 != 0) {
            do {
                rest[1] = 0;
                v2--;
                rest[2] = 0;
                rest = &rest[2];
            } while (v2 != 0);
        }
    }
}

s32 nn::fs::deleteFile(const char16* path)
{
    s32 pathParam[3];
    char16 letter;
    const char16* localPath = path;
    void* archive = nn::fs::findArchive(path);
    if (!archive) return (s32)(s32)0xC8804465;
    do {
        letter = *localPath;
        localPath = &localPath[1];
    } while (letter != 0x3A);
    field<s32>(pathParam, 0x0) = 4;
    field<s32>(pathParam, 0x4) = (s32)localPath;
    field<s32>(pathParam, 0x8) = (al::getStringLength(localPath) + 1) * 2;
    return vcall<s32>(archive, 0x8, (s32)pathParam);
}

s32 nn::fs::checkInitialized()
{
    if (sFileServer == 0) {
        nn::dbg::callResultPanicHandler((s32)(s32)0xE0A046DB, "", 0, "");
        nn::dbg::Break(0);
    }
    return sFileServer;
}

s32 nn::fs::Unmount(const char* archiveName)
{
    s32 nameWords[2];
    s32 nameBuffer[2];
    s8 nameLetter;
    s32 searchLow;
    s32 searchHigh;
    s32 longNameLow;
    s32 longNameHigh;
    s32 j;
    s32 letter;
    s32 v13;
    nn::fs::ArchiveEntry* archiveEntry;
    u32 nameLow;
    nn::fs::ArchiveEntry* archiveEntry2;
    void* archive;
    s32 i = 0;
    s32 zero_ = i;
    for (;;) {
        letter = (s8)archiveName[i];
        if (letter == 0 || letter == 0x3A) break;
        field<u8>(nameBuffer, i) = letter;
        i++;
        if (i < 8) continue;
        nn::dbg::breakAsPanic();
        longNameLow = zero_;
        longNameHigh = zero_;
        j = 0;
        do {
            s8 v6 = field<s8>(j, 0x285A08);
            if (v6 == 0x3A) {
                searchLow = longNameLow;
                searchHigh = longNameHigh;
                goto L3A;
            }
            longNameHigh = longNameHigh << 8 | (u32)longNameLow >> 0x18 | v6 >> 0x1F;
            j++;
            longNameLow = v6 | longNameLow << 8;
        } while (j < 8);
        searchLow = zero_;
        searchHigh = zero_;
    L3A:;
        s32 entryIndex = 0;
        for (;;) {
            v13 = searchLow;
            archiveEntry = &sArchiveEntries[entryIndex];
            nameLow = archiveEntry->mNameLow;
            if ((s32)archiveEntry->mNameHigh != searchHigh || (s32)nameLow != v13) {
                entryIndex++;
                if ((u32)entryIndex < 32) continue;
                break;
            }
            archiveEntry2 = &sArchiveEntries[entryIndex];
            archive = archiveEntry2->mArchive;
            archiveEntry2->mNameLow = zero_;
            archiveEntry2->mNameHigh = zero_;
            archiveEntry2->mArchive = (void*)zero_;
        L4C:;
            if (!archive) return (s32)(s32)0xC8804465;
            vcall<void>(archive, 0x28);
            if (archive == sSaveDataArchive) sSaveDataArchive = (void*)zero_;
            return zero_;
        }
        archive = NULL;
        goto L4C;
    }
    field<u8>(nameBuffer, i) = 0x3A;
    s32 shortNameLow = zero_;
    s32 shortNameHigh = zero_;
    s32 k = 0;
    for (;;) {
        nameLetter = field<s8>(nameBuffer, k);
        if (nameLetter != 0x3A) {
            s32 v12 = shortNameHigh << 8 | (u32)shortNameLow >> 0x18;
            k++;
            shortNameLow = nameLetter | shortNameLow << 8;
            shortNameHigh = v12 | nameLetter >> 0x1F;
            if (k < 8) continue;
            break;
        }
        field<s32>(nameWords, 0x0) = shortNameLow;
        field<s32>(nameWords, 0x4) = shortNameHigh;
    L1D:;
        searchLow = field<s32>(nameWords, 0x0);
        searchHigh = field<s32>(nameWords, 0x4);
        goto L3A;
    }
    field<s32>(nameWords, 0x0) = zero_;
    field<s32>(nameWords, 0x4) = zero_;
    goto L1D;
}

bool cfl::isFileExist(const char* path)
{
    s32 widePath[131];
    s32 stream[1];
    nn::fs::FileBase fileBase;
    s32 isExist = 0;
    fileBase.mFile = isExist;
    fileBase.mPositionLow = isExist;
    fileBase.mPositionHigh = isExist;
    fileBase.mSizeLow = isExist;
    fileBase.mSizeHigh = isExist;
    S_003D7C0C* streamTable = data_003D7C0C;
    s32 zero_ = isExist;
    field<s32>(stream, 0x0) = (s32)streamTable;
    field<s32>(stream, field<s32>(streamTable, -0x30)) = data_003D7C18;
    s32 wideLength = mbstowcs(NULL, path, isExist) + 1;
    if ((u32)wideLength > 0x106) wideLength = 0x106;
    mbstowcs((const char16*)widePath, path, wideLength);
    fileBase.mSizeLow = zero_;
    fileBase.mSizeHigh = zero_;
    fileBase.mPositionLow = zero_;
    fileBase.mPositionHigh = zero_;
    s32 resultSign = fileBase.tryOpen((const char16*)widePath, 1) >> 0x1F;
    if (resultSign + 1 == 0) {
        if ((fileBase.mFile & ~1) == 0) return isExist;
    } else {
        isExist = 1;
        s32 openedFile = fileBase.mFile & ~1;
        if (openedFile == 0) {
            if ((fileBase.mFile & ~1) == 0) return isExist;
        } else {
            nn::fs::closeFile((void*)(fileBase.mFile & ~1));
            fileBase.mFile = zero_;
            if ((fileBase.mFile & ~1) == 0) return isExist;
        }
    }
    nn::fs::closeFile((void*)(fileBase.mFile & ~1));
    fileBase.mFile = zero_;
    return isExist;
}

CflResult cfl::getResult()
{
    CflResult result = sCflLastResult;
    if (sCflManager) {
        bool isBusy = cfl::isBusy();
        if (!isBusy) {
            cfl::Manager* sCflManager2 = sCflManager;
            s32* suspendFlags = !sCflManager2 ? &sCflLastSuspendFlags : &sCflManager2->mSuspendFlags;
            if ((*suspendFlags & 4) == 0) {
                s32* suspendFlags2 = !sCflManager2 ? &sCflLastSuspendFlags : &sCflManager2->mSuspendFlags;
                if ((*suspendFlags2 & 8) == 0) return sCflManager2->mResult;
            }
            return cCflResult_Canceled;
        }
        result = cCflResult_Busy;
    }
    return result;
}

void cfl::openFile(cfl::FileAccessor* file, s32 callback)
{
    if (cfl::isInitialized()) {
        cfl::getManager()->mIsBusy = true;
        cfl::getManager()->mResult = cCflResult_Busy;
    }
    file->mState = 0;
    file->mCallback = callback;
    file->mPosition = 0;
    file->mBuffer = NULL;
    file->mBufferSize = 0;
    file->unk10 = 0;
    file->mStep = (s32)&cfl::stepOpenFile;
    cfl::stepOpenFile(file);
}

bool cfl::isCreateIDEmpty(cfl::CreateID* id)
{
    if (!id || id->mValue[0] != 0 || id->mValue[1] != 0 || id->mValue[2] != 0 || id->mValue[3] != 0 || id->mValue[4] != 0) return false;
    return true;
}

bool cfl::findOfficialMii(u16* index, cfl::CreateID* id)
{
    s32 isFound = 0;
    if (id && cfl::isInitialized()) {
        cfl::Database* sCflDatabase2 = sCflDatabase;
        if (sCflDatabase2) {
            s32 isAvailable = 0;
            if (!cfl::isSuspended(1) && !cfl::isSuspended(0)) isAvailable = 1;
            if (isAvailable != 0) {
                s32 i = 0;
                for (;;) {
                    s32 isValid = 0;
                    s32 officialIndex = (u16)i;
                    if ((u32)officialIndex < 0x64 && cfl::getOfficialData(officialIndex, true)) isValid = 1;
                    if (isValid != 0 && cfl::isCreateIDEqual(&sCflDatabase2->mOfficialData[i].mCreateID, id)) break;
                    i++;
                    if (i >= 0x64) return isFound;
                }
                isFound = 1;
                if (index) *index = i;
            }
        }
    }
    return isFound;
}

bool cfl::isNormalMii(cfl::CreateID* id)
{
    return (u32)(field<u8>(id, 0x0) & 128) >> 7;
}

bool cfl::isCreateIDValid(cfl::CreateID* id)
{
    if (id) {
        s32 isEmpty = id->mValue[0] == 0 && id->mValue[1] == 0 && id->mValue[2] == 0 && id->mValue[3] == 0 && id->mValue[4] == 0 ? 1 : 0;
        if (isEmpty != 0) return false;
    }
    s32 specialFlag = field<u8>(id, 0x0) & 32;
    if ((s32)((u32)specialFlag >> 5) == 0) return true;
    return false;
}

void cfl::makeStoreData(cfl::StoreData* out, cfl::MiiDataCore* data, bool isWithBirthday, u16* creatorName)
{
    if (out != data) memcpy(out, data, 0x48);
    if (!isWithBirthday) out->mPersonal = (u16)(out->mPersonal & ~0x1E) & ~0x3E0;
    if (!creatorName) {
        field<s32>(out, 0x48) = 0;
        field<s32>(out, 0x4C) = 0;
        field<s32>(out, 0x50) = 0;
        field<s32>(out, 0x54) = 0;
        field<s32>(out, 0x58) = 0;
    } else if (out->mCreatorName != creatorName) {
        memcpy((void*)out->mCreatorName, creatorName, 0x14);
    }
    field<u16>(out, 0x5C) = 0;
    cfl::setCrc16(0, out, 0x60);
}

void cfl::setCrc16(s32 crc, void* data, s32 size)
{
    s32 crcAddress = (s32)((u8*)data + size - 0x2);
    field<u16>(crcAddress, 0x0) = 0;
    s32 value = (u16)crc;
    s32 byteIndex = 0;
    if (size != 0) {
        do {
            for (s32 bitCount = 4; bitCount != 0; bitCount--) {
                s32 shifted = (value & 0x8000) == 0 ? 0xFFFF & value << 1 : (u16)(0x1021 ^ value << 1);
                value = (shifted & 0x8000) == 0 ? 0xFFFF & shifted << 1 : (u16)(0x1021 ^ shifted << 1);
            }
            u8 byte = field<u8>(data, 0x0);
            data = (u8*)data + 0x1;
            byteIndex++;
            value ^= byte;
        } while ((u32)byteIndex < (u32)size);
    }
    field<u16>(crcAddress, 0x0) = rev16(value);
}

void cfl::packCharInfo(cfl::MiiDataCore* data, u16* creatorName, cfl::CharInfo* charInfo, bool isWithBirthday)
{
    s32 v11;
    field<u8>(data, 0x0) = charInfo->mVersion;
    u32 info = data->mInfo;
    s32 v = charInfo->mIsCopyable == 0 ? (s32)(info & ~0x100) : (s32)(info | 0x100);
    data->mInfo = v;
    s32 v2 = charInfo->mHasNgWord == 0 ? v & ~0x200 : v | 0x200;
    data->mInfo = v2;
    u16 face = data->mFace;
    data->mFace = charInfo->mIsLocalOnly == 0 ? face & ~1 : face | 1;
    s32 v3 = v2 & ~0xC00 | 0xC00 & charInfo->mRegionMove << 0xA;
    data->mInfo = v3;
    s32 v4 = (v3 & ~0x3000 | 0x3000 & charInfo->mFontRegion << 0xC) & ~0xC000;
    data->mInfo = v4;
    s32 v5 = v4 & ~0xF0000 | 0xF0000 & charInfo->mRoomIndex << 16;
    data->mInfo = v5;
    s32 v6 = v5 & ~0xF00000 | 0xF00000 & charInfo->mPositionInRoom << 0x14;
    data->mInfo = v6;
    s32 v7 = v6 & ~0xF000000 | 0xF000000 & charInfo->mAuthorType << 0x18;
    data->mInfo = v7;
    data->mInfo = (v7 & ~0x70000000 | 0x70000000 & charInfo->mBirthPlatform << 0x1C) & 0x7FFFFFFF;
    s32 v8 = field<s32>(charInfo, 0x11C);
    field<s32>(data, 0x4) = field<s32>(charInfo, 0x118);
    field<s32>(data, 0x8) = v8;
    cfl::copyCreateID(&data->mCreateID, &charInfo->mCreateID);
    field<u16>(data, 0x16) = 0;
    s32 v9 = data->mPersonal & ~1 | charInfo->mGender & 1;
    data->mPersonal = v9;
    if (!isWithBirthday) {
        s32 v10 = (u16)v9 & ~0x1E;
        data->mPersonal = v10;
        v11 = (u16)v10 & ~0x3E0;
    } else {
        s32 v12 = (u16)v9 & ~0x1E | 0x1E & charInfo->mBirthMonth << 1;
        data->mPersonal = v12;
        v11 = (u16)v12 & ~0x3E0 | 0x3E0 & charInfo->mBirthDay << 5;
    }
    data->mPersonal = v11;
    s32 v13 = (u16)v11 & ~0x3C00 | 0x3C00 & charInfo->mFavoriteColor << 0xA;
    data->mPersonal = v13;
    data->mPersonal = (u16)v13 & ~0x4000 | 0x4000 & charInfo->mIsFavorite << 0xE;
    memcpy((void*)data->mName, (void*)charInfo->mName, 0x14);
    data->mHeight = charInfo->mHeight;
    data->mBuild = charInfo->mBuild;
    s32 v16 = data->mFace & ~0x1E | 0x1E & charInfo->mFaceType << 1;
    data->mFace = v16;
    s32 v17 = (u16)v16 & ~0xE0 | 0xE0 & charInfo->mSkinColor << 5;
    data->mFace = v17;
    s32 v18 = (u16)v17 & ~0xF00 | 0xF00 & charInfo->mFaceWrinkle << 8;
    data->mFace = v18;
    data->mFace = (u16)v18 & ~0xF000 | 0xF000 & charInfo->mFaceMakeup << 0xC;
    field<u8>(data, 0x32) = charInfo->mHairType;
    s32 v19 = data->mHair & ~0x700 | 0x700 & charInfo->mHairColor << 8;
    data->mHair = v19;
    data->mHair = (u16)v19 & ~0x800 | 0x800 & charInfo->mHairFlip << 0xB;
    s32 v20 = data->mEye & ~0x3F | charInfo->mEyeType & 0x3F;
    data->mEye = v20;
    s32 v21 = (u16)v20 & ~0x1C0 | 0x1C0 & charInfo->mEyeColor << 6;
    data->mEye = v21;
    s32 v22 = (u16)v21 & ~0x1E00 | 0x1E00 & charInfo->mEyeScale << 9;
    data->mEye = v22;
    data->mEye = (u16)v22 & ~0xE000 | 0xE000 & charInfo->mEyeAspect << 0xD;
    s32 v23 = data->mEyePosition & ~0x1F | charInfo->mEyeRotate & 0x1F;
    data->mEyePosition = v23;
    s32 v24 = (u16)v23 & ~0x1E0 | 0x1E0 & charInfo->mEyeSpacing << 5;
    data->mEyePosition = v24;
    data->mEyePosition = (u16)v24 & ~0x3E00 | 0x3E00 & charInfo->mEyeY << 9;
    s32 v25 = data->mEyebrow & ~0x1F | charInfo->mEyebrowType & 0x1F;
    data->mEyebrow = v25;
    s32 v26 = (u16)v25 & ~0xE0 | 0xE0 & charInfo->mEyebrowColor << 5;
    data->mEyebrow = v26;
    s32 v27 = (u16)v26 & ~0xF00 | 0xF00 & charInfo->mEyebrowScale << 8;
    data->mEyebrow = v27;
    data->mEyebrow = (u16)v27 & ~0x7000 | 0x7000 & charInfo->mEyebrowAspect << 0xC;
    s32 v28 = data->mEyebrowPosition & ~0x1F | charInfo->mEyebrowRotate & 0x1F;
    data->mEyebrowPosition = v28;
    s32 v29 = (u16)v28 & ~0x1E0 | 0x1E0 & charInfo->mEyebrowSpacing << 5;
    data->mEyebrowPosition = v29;
    data->mEyebrowPosition = (u16)v29 & ~0x3E00 | 0x3E00 & charInfo->mEyebrowY << 9;
    s32 v30 = data->mNose & ~0x1F | charInfo->mNoseType & 0x1F;
    data->mNose = v30;
    s32 v31 = (u16)v30 & ~0x1E0 | 0x1E0 & charInfo->mNoseScale << 5;
    data->mNose = v31;
    data->mNose = (u16)v31 & ~0x3E00 | 0x3E00 & charInfo->mNoseY << 9;
    s32 v32 = data->mMouth & ~0x3F | charInfo->mMouthType & 0x3F;
    data->mMouth = v32;
    s32 v33 = (u16)v32 & ~0x1C0 | 0x1C0 & charInfo->mMouthColor << 6;
    data->mMouth = v33;
    s32 v34 = (u16)v33 & ~0x1E00 | 0x1E00 & charInfo->mMouthScale << 9;
    data->mMouth = v34;
    data->mMouth = (u16)v34 & ~0xE000 | 0xE000 & charInfo->mMouthAspect << 0xD;
    s32 v35 = data->mMouthMustache & ~0x1F | charInfo->mMouthY & 0x1F;
    data->mMouthMustache = v35;
    data->mMouthMustache = (u16)v35 & ~0xE0 | 0xE0 & charInfo->mMustacheType << 5;
    s32 v36 = data->mBeard & ~7 | charInfo->mBeardType & 7;
    data->mBeard = v36;
    s32 v37 = (u16)v36 & ~0x38 | 0x38 & charInfo->mBeardColor << 3;
    data->mBeard = v37;
    s32 v38 = (u16)v37 & ~0x3C0 | 0x3C0 & charInfo->mMustacheScale << 6;
    data->mBeard = v38;
    data->mBeard = (u16)v38 & ~0x7C00 | 0x7C00 & charInfo->mMustacheY << 0xA;
    s32 v39 = data->mGlass & ~0xF | charInfo->mGlassType & 0xF;
    data->mGlass = v39;
    s32 v40 = (u16)v39 & ~0x70 | 0x70 & charInfo->mGlassColor << 4;
    data->mGlass = v40;
    s32 v41 = (u16)v40 & ~0x780 | 0x780 & charInfo->mGlassScale << 7;
    data->mGlass = v41;
    data->mGlass = (u16)v41 & ~0xF800 | 0xF800 & charInfo->mGlassY << 0xB;
    s32 v42 = data->mMole & ~1 | charInfo->mMoleType & 1;
    data->mMole = v42;
    s32 v43 = (u16)v42 & ~0x1E | 0x1E & charInfo->mMoleScale << 1;
    data->mMole = v43;
    s32 v44 = (u16)v43 & ~0x3E0 | 0x3E0 & charInfo->mMoleX << 5;
    data->mMole = v44;
    data->mMole = 0x7C00 & charInfo->mMoleY << 0xA | (u16)v44 & ~0x7C00;
    data->mPersonal &= ~0x8000;
    data->mHair &= ~0xF000;
    data->mEyePosition &= ~0xC000;
    data->mEyebrow &= ~0x8000;
    data->mEyebrowPosition &= ~0xC000;
    data->mNose &= ~0xC000;
    data->mMouthMustache &= ~0xFF00;
    data->mBeard &= ~0x8000;
    data->mMole &= ~0x8000;
    if (!creatorName) return;
    memcpy(creatorName, (void*)charInfo->mCreatorName, 0x14);
}
