#include "Library/Nn/FsFileAccess.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/FileBaseSetPosition.hpp"
#include "Library/Nn/FsFindArchive.hpp"
#include "Library/Nn/FsPathType.hpp"
#include "Library/Nn/FsRegisterArchive.hpp"
#include "Library/Nn/RomFsArchive.hpp"
#include "Library/Nn/ServerArchive.hpp"
#include "Library/Nn/ServerFile.hpp"
#include "Library/Resource/Resource.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

s32 nn::fs::readFile(s32* outSize, void* file, s32 positionLow, s32 positionHigh, void* buffer, s32 size)
{
    if (!file || !buffer) return (s32)(s32)0xE0E046BC;
    nn::fs::emulateLatency(true);
    return vcall<s32>(file, 0x0, (s32)outSize, positionLow, positionHigh, (s32)buffer, size);
}

s32 nn::fs::writeFile(s32* outSize, void* file, s32 positionLow, s32 positionHigh, void* buffer, s32 size, bool isFlushed)
{
    if (outSize) {
        if (file) {
            if (!buffer) return (s32)(s32)0xE0E046BC;
        } else if (!file) {
            return (s32)(s32)0xE0E046BC;
        }
    } else if (!outSize) {
        return (s32)(s32)0xE0E046BC;
    }
    nn::fs::emulateLatency(false);
    return vcall<s32>(file, 0x4, (s32)outSize, positionLow, positionHigh, (s32)buffer, size, isFlushed);
}

s32 nn::fs::FileBase::tryFlush()
{
    s32 file = mFile & ~1;
    mFile = file;
    return vcall<s32>((file & ~1), 0x10);
}

// Opens the files that belong to a program, its own or another one's, as an archive.
s32 nn::fs::openContentArchive(void** outArchive, nn::fs::ContentInfo* info, s32 maxFileNum, s32 maxDirectoryNum, void* buffer, u32 bufferSize, bool usesCache)
{
    s32 b90[1];
    s32 session;
    s32 filePath[8];
    s32 archivePath[7];
    s32 fileHandle;
    s32 v17;
    nn::fs::RomFsArchive* openedArchive = NULL;
    nn::fs::RomFsArchive* allocated = nn::fs::RomFsArchive::allocate();
    nn::fs::RomFsArchive* memory = allocated;
    if (memory) {
        __aeabi_memclr(memory, 0x118);
        allocated = memory;
        new (allocated) nn::fs::RomFsArchive();
    }
    s32 result = (s32)(s32)0xD8604659;
    nn::fs::RomFsArchive* newArchive = allocated;
    if (newArchive) {
        fileHandle = 0;
        u32 v6 = info->mProgramIdLow;
        u32 v7 = info->mProgramIdHigh;
        field<u8>(b90, 0x0) = field<s32>(info, 0x8);
        s32 v8 = field<s32>(b90, 0x0);
        field<s32>(archivePath, 0x0) = v6;
        field<s32>(archivePath, 0x4) = v7;
        field<s32>(archivePath, 0x8) = v8;
        field<s32>(archivePath, 0xC) = 0;
        field<s32>(filePath, 0x14) = 2;
        field<s32>(filePath, 0x18) = (s32)archivePath;
        field<s32>(filePath, 0x1C) = 16;
        s32 contentIndex = info->mContentIndex;
        field<s32>(archivePath, 0x10) = 0;
        field<s32>(archivePath, 0x14) = 0;
        field<s32>(filePath, 0x4) = contentIndex;
        field<s32>(archivePath, 0x18) = 0;
        field<s32>(filePath, 0x0) = 0;
        copy<3>((void*)((s32)filePath + 8), (void*)((s32)archivePath + 16));
        session = sFsSession;
        s32 openResult = nn::fs::ipcOpenFileDirectly(&session, &fileHandle, 0, 0x2345678A, 2, archivePath, 16, 2, filePath, 0x14, 1, 0);
        if ((s32)((u32)openResult >> 0x1F) == 0) {
            s32 fileHandle2 = fileHandle;
            void* serverFile = sServerFileHeap.alloc();
            if (serverFile) {
                field<s32>(serverFile, 0x0) = (s32)data_003D7D8C;
                field<s32>(serverFile, 0x4) = fileHandle2;
            }
            if (serverFile) {
                s32 initResult = newArchive->initialize((nn::fs::ServerFile*)serverFile, maxFileNum, maxDirectoryNum, buffer, bufferSize, usesCache);
                if ((s32)((u32)initResult >> 0x1F) == 0) {
                    openResult = 0;
                } else {
                    vcall<void>(serverFile, 0x20);
                    openResult = initResult;
                }
            } else {
                s32 v16 = ::svc<0x23, 0x1>(v17, fileHandle);
                openResult = result;
            }
        }
        result = openResult;
        if ((openResult & (s32)0x80000000) >= 0) {
            openedArchive = newArchive;
            result = 0;
        } else {
            newArchive->destroy();
        }
    }
    if ((s32)((u32)result >> 0x1F) != 0) return result;
    *outArchive = openedArchive;
    return 0;
}

void nn::fs::Path::clear()
{
    mType = (FsPathType)0;
    mData = NULL;
    mSize = 0;
}
