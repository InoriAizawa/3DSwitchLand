#include "Library/Message/LmsBinary.hpp"

#include "Library/Cfl/AuthorID.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflResource.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/CflWrap.hpp"
#include "Library/Cfl/FileFunctionTable.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Cfl/S_003D7C0C.hpp"
#include "Library/Message/LmsMessage.hpp"
#include "Library/Nn/ExpHeap.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/RomFileStream.hpp"
#include "Library/Rail/RailRiderIsReachedStart.hpp"
#include "Library/Sead/MethodTreeLock.hpp"
#include "Raw.hpp"
#include "System/GameSystem.hpp"
#include "Types.hpp"
#include "Unsorted/nn__fs__FileOutputStream.hpp"

extern u8 data_003A831C[];

s32 LMSi_AnalyzeMessageBinary(LmsBinary* binary)
{
    s32 i;
    for (i = 0; i < 8; i++) {
    }
    u8* data = binary->mData;
    binary->mEncoding = data[i + 4];
    s32 headerOffset = i + 8;
    void* blockNum = (void*)field<u16>(data, i + 0x6);
    binary->mBlockNum = (s32)blockNum;
    if (blockNum) blockNum = LMSi_Malloc((s32)blockNum << 4);
    binary->mBlocks = (LmsBlock*)blockNum;
    s32 j = 0;
    binary->mFileSize = field<s32>(binary->mData, headerOffset + 0x2);
    s32 blockOffset = 32;
    if (binary->mBlockNum > 0) {
        do {
            LmsBlock* blocks = binary->mBlocks;
            blocks[j].mData = (LmsBlockData*)&binary->mData[blockOffset + 16];
            LmsBlock* lmsBlock = &blocks[j];
            j++;
            lmsBlock->mMagic[0] = binary->mData[blockOffset];
            lmsBlock->mMagic[1] = binary->mData[blockOffset + 1];
            lmsBlock->mMagic[2] = binary->mData[blockOffset + 2];
            lmsBlock->mMagic[3] = binary->mData[blockOffset + 3];
            s32 blockSize = field<s32>(binary->mData, blockOffset + 0x4);
            lmsBlock->mSize = blockSize;
            field<u16>(lmsBlock, 0xC) = field<u16>(binary->mData, blockOffset + 0x8);
            blockOffset = blockSize + blockOffset + 0x1F & ~0xF;
        } while (binary->mBlockNum > j);
    }
    return blockOffset;
}

void LMS_CloseMessage(LmsBinary* message)
{
    LmsBlock* blocks = message->mBlocks;
    if (blocks) LMSi_Free(blocks);
    LMSi_Free(message);
}

void LMSi_Free(void* memory)
{
    ((void (*)(s32))sMessageFreeFunc)((s32)memory);
}

s32 LMSi_GetHashTableIndexFromLabel(const char* label, s32 num)
{
    s32 hash = 0;
    s32 index = hash;
    for (;;) {
        s32 letter = (s8)label[index];
        if (letter == 0) break;
        s32 hash65 = hash * 0x41;
        index++;
        hash = letter + hash65 * 0x12;
    }
    return (u32)hash % (u32)num;
}

const char* LMSi_GetTagGroup(LmsBinary* project, s32 group)
{
    s32 tagGroupBlock = project->mTagGroupBlock;
    if (tagGroupBlock != -1) {
        LmsBlockData* data = project->mBlocks[tagGroupBlock].mData;
        if (field<u16>(data, 0x0) > (u32)group) return (const char*)((u8*)data + data[group + 1].mNum);
    }
    return NULL;
}

s32 LMSi_MemCmp(const char* a, const char* b, s32 size)
{
    s32 offset;
    if (size <= 0) offset = 0;
    if (size > 0) {
        offset = size & 1;
        for (s32 i = 0; i < offset; i++) {
            if ((s8)a[i] != (s8)b[i]) return 0;
        }
    }
    while (offset < size) {
        if ((s8)a[offset] != (s8)b[offset] || (s8)a[offset + 1] != (s8)b[offset + 1]) return 0;
        offset += 2;
    }
    return 1;
}

void cfl::stepDeleteFile(cfl::FileAccessor* file)
{
    s32 callResult;
    s32 state;
    for (;;) {
        state = file->mState;
        if (state != 0) break;
        file->mState = 1;
        if (!file->mFunctions->mDeleteFile) {
            callResult = 3;
        } else {
            callResult = vcall<s32>(file, 0xC);
        }
        file->mResult = (CflResult)callResult;
        if (callResult != 0xA) continue;
        return;
    }
    if (state != 1) return;
    CflResult result = file->mResult;
    if (result == cCflResult_Busy) return;
    s32 detailResult = file->mDetailResult;
    cfl::getManager()->mIsBusy = false;
    cfl::Manager* manager = cfl::getManager();
    CflResult result2 = manager->mResult;
    if (result2 == cCflResult_Success || result2 == cCflResult_Busy) {
        cfl::getManager()->mResult = result;
        cfl::getManager()->mDetailResult = detailResult;
    }
    s32 callback = file->mCallback;
    if (callback == 0) return;
    ((void (*)(s32, s32))callback)((s32)file, file->mDetailResult);
}

void cfl::drawBackground(s32 width, s32 height, u32 color, bool isBehind)
{
    sead::Matrix44f projection;
    s32 colorCommand[6];
    cfl::makeOrthoMatrix(&projection, 0.0f, (f32)width, 0.0f, (f32)height, -200.0f, 200.0f);
    cfl::setProjectionMatrix(&projection);
    cfl::setIdentityModelMatrix(true);
    f32 cCflDisableTextureCommand3 = flt(cCflDisableTextureCommand[1]);
    f32 cCflDisableTextureCommand4 = flt(cCflDisableTextureCommand[2]);
    f32 cCflDisableTextureCommand2 = flt(cCflDisableTextureCommand[3]);
    projection.m[12] = flt(cCflDisableTextureCommand[0]);
    projection.m[13] = cCflDisableTextureCommand3;
    projection.m[14] = cCflDisableTextureCommand4;
    projection.m[15] = cCflDisableTextureCommand2;
    nngxAddCmdlist(&projection.m[12], 16, true);
    f32 x9 = flt(data_003A7A7C);
    projection.m[14] = 0.0f;
    projection.m[15] = x9;
    nngxAddCmdlist(&projection.m[14], 8, true);
    copy<2>(&projection.m[14], (void*)data_003A7A88);
    nngxAddCmdlist(&projection.m[14], 8, true);
    nngxAddCmdlist((void*)data_003A7E50, 0x30, true);
    nngxAddCmdlist((void*)data_003A7E80, 0x30, true);
    cfl::setDrawState(true, false, isBehind, false, 0x1010000);
    copy<6>(colorCommand, (void*)data_003A831C);
    field<s32>(colorCommand, 0x10) = color;
    nngxAddCmdlist(colorCommand, 0x18, true);
    cfl::drawQuad(&sCflShader, false, false, 0.0f, (f32)width, 0.0f, (f32)height, !isBehind ? 0.0f : -198.0f);
}

CflResult cfl::copyFile(const char* to, const char* from, s32 size)
{
    s32 createPath[135];
    s32 widePath[135];
    s32 writtenSize;
    s32 readSize;
    nn::fs::FileOutputStream toStream;
    s32 fromSize[2];
    nn::fs::FileInputStream fromStream;
    fromStream.mFile.mFile = 0;
    fromStream.mFile.mPositionLow = 0;
    fromStream.mFile.mPositionHigh = 0;
    fromStream.mFile.mSizeLow = 0;
    fromStream.mFile.mSizeHigh = 0;
    S_003D7C0C* s_003D7C0C = data_003D7C0C;
    field<s32>(&fromStream, 0x0) = (s32)s_003D7C0C;
    field<s32>(&fromStream, field<s32>(s_003D7C0C, -0x30)) = data_003D7C18;
    s32 fromPathLength = mbstowcs(NULL, from, 0) + 1;
    if ((u32)fromPathLength > 0x106) fromPathLength = 0x106;
    mbstowcs((const char16*)widePath, from, fromPathLength);
    fromStream.mFile.mSizeLow = 0;
    fromStream.mFile.mSizeHigh = 0;
    fromStream.mFile.mPositionLow = 0;
    fromStream.mFile.mPositionHigh = 0;
    s32 fromOpenResult = fromStream.mFile.tryOpen((const char16*)widePath, 1) >> 0x1F;
    if (fromOpenResult + 1 != 0) {
        fromStream.mFile.tryGetSize((s64*)fromSize);
        s32 copySize = field<s32>(fromSize, 0x0);
        s32 v10 = copySize;
        if (v10 != 0) {
            toStream.mFile.mFile = 0;
            toStream.mFile.mPositionLow = 0;
            toStream.mFile.mPositionHigh = 0;
            toStream.mFile.mSizeLow = 0;
            toStream.mFile.mSizeHigh = 0;
            s32 v11 = data_003D7C7C;
            field<s32>(&toStream, 0x0) = v11;
            field<s32>(&toStream, field<s32>(v11, -0x30)) = data_003D7C88;
            s32 toPathLength = mbstowcs(NULL, to, 0) + 1;
            if ((u32)toPathLength > 0x106) toPathLength = 0x106;
            mbstowcs((const char16*)widePath, to, toPathLength);
            toStream.mFile.mSizeLow = 0;
            toStream.mFile.mSizeHigh = 0;
            toStream.mFile.mPositionLow = 0;
            toStream.mFile.mPositionHigh = 0;
            s32 toOpenResult = toStream.mFile.tryOpen((const char16*)widePath, 2);
            if ((s32)((u32)(toOpenResult & 0x3FC00) >> 0xA) == 0x11 && (toOpenResult & 0x3FF) >= 0x64 && (toOpenResult & 0x3FF) <= 0xB3) {
                s32 fromSizeLow = field<s32>(fromSize, 0x0);
                s32 fromSizeHigh = field<s32>(fromSize, 0x4);
                nn::fs::checkInitialized();
                mbstowcs((const char16*)createPath, to, 0x10E);
                s32 createResult = nn::fs::createFile((const char16*)createPath, 0, fromSizeLow, fromSizeHigh) >> 0x1F;
                if (createResult + 1 == 0) {
                    s32 v57 = toStream.mFile.mFile & ~1;
                    if (v57 != 0) {
                        nn::fs::closeFile((void*)(toStream.mFile.mFile & ~1));
                        toStream.mFile.mFile = 0;
                    }
                    if ((fromStream.mFile.mFile & ~1) != 0) goto L2C;
                    return cCflResult_FileError;
                }
                s32 toPathLength2 = mbstowcs(NULL, to, 0) + 1;
                if ((u32)toPathLength2 > 0x106) toPathLength2 = 0x106;
                mbstowcs((const char16*)widePath, to, toPathLength2);
                toStream.mFile.mSizeLow = 0;
                toStream.mFile.mSizeHigh = 0;
                toStream.mFile.mPositionLow = 0;
                toStream.mFile.mPositionHigh = 0;
                toOpenResult = toStream.mFile.tryOpen((const char16*)widePath, 2);
            }
            s32 v31 = toOpenResult >> 0x1F;
            if (v31 + 1 != 0) {
                if (size != -1 && size <= copySize) copySize = size;
                s32 copyResult = 0;
                void* buffer = cfl::allocate(0x20000, 32);
                s32 position = 0;
                if (copySize > 0) {
                    for (;;) {
                        s32 partSize = position + 0x20000 > copySize ? copySize - position : 0x20000;
                        readSize = partSize;
                        s32 readResult = fromStream.mFile.tryRead(&readSize, buffer, partSize);
                        s32 readSize2 = readSize;
                        if ((-((readResult >> 0x1F) + 1) & readSize2) == 0) break;
                        writtenSize = readSize2;
                        s32 writeResult = toStream.mFile.tryWrite(&writtenSize, buffer, readSize2, true);
                        if ((writeResult >> 0x1F) + 1 == 0) break;
                        position += 0x20000;
                        if (position >= copySize) goto LD0;
                    }
                    copyResult = 0xB;
                }
            LD0:;
                cfl::deallocate(buffer);
                s32 fromHandle = fromStream.mFile.mFile & ~1;
                if (fromHandle != 0) {
                    nn::fs::closeFile((void*)(fromStream.mFile.mFile & ~1));
                    fromStream.mFile.mFile = 0;
                }
                s32 toHandle = toStream.mFile.mFile & ~1;
                if (toHandle != 0) {
                    nn::fs::closeFile((void*)(toStream.mFile.mFile & ~1));
                    toStream.mFile.mFile = 0;
                }
                s32 v48 = ((0 != 0) != 0);
                s32 v49 = toStream.mFile.mFile & ~1;
                if (v49 != 0) {
                    nn::fs::closeFile((void*)(toStream.mFile.mFile & ~1));
                    toStream.mFile.mFile = 0;
                }
                if ((fromStream.mFile.mFile & ~1) != 0) {
                    nn::fs::closeFile((void*)(fromStream.mFile.mFile & ~1));
                    fromStream.mFile.mFile = 0;
                }
                return (CflResult)copyResult;
            }
            s32 v54 = toStream.mFile.mFile & ~1;
            if (v54 != 0) {
                nn::fs::closeFile((void*)(toStream.mFile.mFile & ~1));
                toStream.mFile.mFile = 0;
            }
            if ((fromStream.mFile.mFile & ~1) == 0) return cCflResult_FileError;
        } else if ((fromStream.mFile.mFile & ~1) == 0) {
            return cCflResult_FileError;
        }
    } else if ((fromStream.mFile.mFile & ~1) == 0) {
        return cCflResult_FileError;
    }
L2C:;
    nn::fs::closeFile((void*)(fromStream.mFile.mFile & ~1));
    fromStream.mFile.mFile = 0;
    return cCflResult_FileError;
}

void cfl::finalizeImpl(bool isWithoutSave)
{
    CflResult sCflLastResult2;
    if (sCflManager) {
        do {
            sCflLastResult2 = sCflLastResult;
            if (sCflManager) {
                bool isWorking = cfl::isBusy();
                if (isWorking) {
                    sCflLastResult2 = cCflResult_Busy;
                } else {
                    cfl::Manager* sCflManager2 = sCflManager;
                    s32* suspendFlags = !sCflManager2 ? &sCflLastSuspendFlags : &sCflManager2->mSuspendFlags;
                    if ((*suspendFlags & 4) == 0) {
                        s32* suspendFlags2 = !sCflManager2 ? &sCflLastSuspendFlags : &sCflManager2->mSuspendFlags;
                        if ((*suspendFlags2 & 8) == 0) {
                            sCflLastResult2 = sCflManager2->mResult;
                            goto L1D;
                        }
                    }
                    sCflLastResult2 = cCflResult_Canceled;
                }
            }
        L1D:;
        } while (sCflLastResult2 == cCflResult_Busy);
        cfl::Manager* sCflManager3 = sCflManager;
        sCflLastResult = cfl::getResult();
        cfl::Manager* sCflManager4 = sCflManager;
        sCflLastDetailResult = !sCflManager4 ? sCflLastDetailResult : sCflManager4->mDetailResult;
        sCflLastSuspendFlags = sCflManager3->mSuspendFlags;
        bool isOnMemory = cfl::isResourceOnMemory();
        if (isOnMemory) cfl::unloadResource();
        cfl::closeResource();
        cfl::closeDatabase(isWithoutSave);
        cfl::unmountResource();
        nn::fnd::ExpHeap* heap = sCflManager3->mHeap;
        heap->finalize();
        heap->finalizeHead();
        sCflManager = NULL;
    }
}

void cfl::stepGetFileSize(cfl::FileAccessor* file)
{
    s32 callResult;
    s32 state;
    for (;;) {
        state = file->mState;
        if (state != 0) break;
        file->mState = 1;
        void* buffer = file->mBuffer;
        if (!file->mFunctions->mGetSize) {
            callResult = 3;
        } else {
            callResult = vcall<s32>(file, 0x18, (s32)buffer);
        }
        file->mResult = (CflResult)callResult;
        if (callResult != 0xA) continue;
        return;
    }
    if (state != 1) return;
    CflResult result = file->mResult;
    if (result != cCflResult_Success) {
        s32 detailResult = file->mDetailResult;
        cfl::getManager()->mIsBusy = false;
        cfl::Manager* manager = cfl::getManager();
        CflResult result2 = manager->mResult;
        if (result2 == cCflResult_Success || result2 == cCflResult_Busy) {
            cfl::getManager()->mResult = result;
            cfl::getManager()->mDetailResult = detailResult;
        }
        file->mState = 0;
        file->mCallback = 0;
        file->mPosition = 0;
        file->mBuffer = NULL;
        file->mBufferSize = 0;
        file->unk10 = 0;
        file->mStep = (s32)&cfl::stepCloseFile;
        cfl::stepCloseFile(file);
        if (file->mResult == cCflResult_Busy) return;
    }
    CflResult result3 = file->mResult;
    s32 detailResult2 = file->mDetailResult;
    cfl::getManager()->mIsBusy = false;
    cfl::Manager* manager2 = cfl::getManager();
    CflResult result4 = manager2->mResult;
    if (result4 == cCflResult_Success || result4 == cCflResult_Busy) {
        cfl::getManager()->mResult = result3;
        cfl::getManager()->mDetailResult = detailResult2;
    }
    s32 callback = file->mCallback;
    if (callback == 0) return;
    ((void (*)(s32, s32))callback)((s32)file, file->mDetailResult);
}

// The state counts the parts of the work: seek, then write, then done.
void cfl::stepWriteFile(cfl::FileAccessor* file)
{
    s32 seekCallResult;
    CflResult result4;
    s32 writeCallResult;
    CflResult result5;
    s32 detailResult2;
    cfl::Manager* manager2;
    CflResult result6;
    s32 state;
    s32 callback;
    for (;;) {
        state = file->mState;
        if (state != 0) {
            if (state != 1) break;
            file->mState = 2;
            result4 = file->mResult;
            if (result4 != cCflResult_Success) {
                if (result4 == cCflResult_Busy) return;
            } else {
                if (file->mDetailResult == file->mPosition) {
                    void* buffer = file->mBuffer;
                    s32 bufferSize = file->mBufferSize;
                    bool isFlush = file->mIsFlush;
                    if (!file->mFunctions->mWrite) {
                        writeCallResult = 3;
                    } else {
                        writeCallResult = vcall<s32>(file, 0x20, (s32)buffer, bufferSize, isFlush);
                    }
                    file->mResult = (CflResult)writeCallResult;
                    if (writeCallResult != 0xA) continue;
                    return;
                }
                file->mResult = (CflResult)5;
            }
            result5 = file->mResult;
            detailResult2 = file->mDetailResult;
            cfl::getManager()->mIsBusy = false;
            manager2 = cfl::getManager();
            result6 = manager2->mResult;
            if (result6 == cCflResult_Success || result6 == cCflResult_Busy) {
                cfl::getManager()->mResult = result5;
                cfl::getManager()->mDetailResult = detailResult2;
            }
            callback = file->mCallback;
            if (callback == 0) return;
        L62:;
            ((void (*)(s32, s32))callback)((s32)file, file->mDetailResult);
            return;
        }
        file->mState = 1;
        s32 position = file->mPosition;
        if (!file->mFunctions->mSeek) {
            seekCallResult = 3;
        } else {
            seekCallResult = vcall<s32>(file, 0x24, position);
        }
        file->mResult = (CflResult)seekCallResult;
        if (seekCallResult != 0xA) continue;
        return;
    }
    if (state != 2) return;
    CflResult result = file->mResult;
    if (result != cCflResult_Success) {
        if (result == cCflResult_Busy) return;
    } else if (file->mDetailResult != file->mBufferSize) {
        file->mResult = (CflResult)5;
    }
    CflResult result2 = file->mResult;
    s32 detailResult = file->mDetailResult;
    cfl::getManager()->mIsBusy = false;
    cfl::Manager* manager = cfl::getManager();
    CflResult result3 = manager->mResult;
    if (result3 == cCflResult_Success || result3 == cCflResult_Busy) {
        cfl::getManager()->mResult = result2;
        cfl::getManager()->mDetailResult = detailResult;
    }
    callback = file->mCallback;
    if (callback == 0) return;
    goto L62;
}

cfl::AuthorID* cfl::getOwnAuthorID()
{
    return &sCflAuthorID;
}

// At most 0x100000 bytes at a time.
void cfl::stepDatabaseCrc()
{
    cfl::Database* sCflDatabase2 = sCflDatabase;
    s32 crcOffset = sCflDatabase2->mCrcOffset;
    s32 partSize = sCflDatabase2->mCrcSize - crcOffset;
    u8* crcData = sCflDatabase2->mCrcData;
    if ((u32)partSize > 0x100000) partSize = 0x100000;
    s32 crc = (u16)cfl::calcCrc16(sCflDatabase2->mCurrentCrc, &crcData[crcOffset], partSize);
    s32 nextOffset = sCflDatabase2->mCrcOffset + partSize;
    sCflDatabase2->mCrcOffset = nextOffset;
    sCflDatabase2->mCurrentCrc = crc;
    if ((u32)nextOffset < (u32)sCflDatabase2->mCrcSize) {
        cfl::calcDatabaseCrc();
        return;
    }
    ((void (*)(s32, s32))sCflDatabase2->mCrcCallback)((s32)sCflDatabase2->mCrcFile, rev16(crc));
}
