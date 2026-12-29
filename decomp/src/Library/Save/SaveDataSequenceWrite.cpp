#include "Library/Save/SaveDataHeader.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Nn/ArchiveEntry.hpp"
#include "Library/Nn/FsFindArchive.hpp"
#include "Library/Nn/FsRegisterArchive.hpp"
#include "Library/Nn/ServerArchive.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Save/SaveDataSequenceWrite.hpp"
#include "Library/Sead/CtrFileDevice.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileHandle.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoArchiveSdmcParts.hpp"
#include "Types.hpp"

al::SaveDataSequenceWrite::SaveDataSequenceWrite()
{
    mBuffer = NULL;
    mSize = 0;
}

s32 al::checkSaveDataFormat()
{
    s32 maxFileNum;
    s32 maxDirectoryNum;
    bool isDuplicateAll;
    return nn::fs::getSaveDataFormatInfo(&maxFileNum, &maxDirectoryNum, &isDuplicateAll);
}

s32 al::mountSaveData()
{
    return nn::fs::MountSaveData("data:");
}

s32 al::commitSaveData()
{
    return nn::fs::CommitSaveData("data:");
}

s32 al::unmountSaveData()
{
    return nn::fs::Unmount("data:");
}

s32 al::SaveDataSequenceWrite::threadFunc(const char* fileName)
{
    s32 result = al::checkSaveDataFormat();
    if ((result & (s32)0x80000000) >= 0) {
        result = al::mountSaveData();
        if ((result & (s32)0x80000000) >= 0) {
            s32 writeResult = writeFile_(fileName);
            s32 commitResult = 0;
            if ((writeResult & (s32)0x80000000) >= 0) commitResult = al::commitSaveData();
            result = al::unmountSaveData();
            if ((result & (s32)0x80000000) >= 0) result = (writeResult & (s32)0x80000000) < 0 ? writeResult : ((commitResult & (s32)0x80000000) >= 0 ? 0 : commitResult);
        }
    }
    return result;
}

void al::SaveDataSequenceWrite::init(al::SaveDataHeader* buffer, u32 size, u32 version)
{
    mBuffer = buffer;
    mSize = size;
    buffer->mVersion = version;
    buffer->mSize = size;
    buffer->mChecksum = buffer->calcChecksum();
}

s32 al::SaveDataSequenceWrite::writeFile_(const char* fileName)
{
    u32 writtenSize;
    s32 fileHandle[14];
    s32 fileDevice[21];
    s32 isOpenFailed;
    s32 rawError;
    sead::FileDevice* device;
    sead::FileHandle* fileHandle2;
    new (((sead::FileDevice*)fileDevice)) sead::CtrFileDevice("backup");
    field<s32>(((sead::FileDevice*)fileDevice), 0x0) = (s32)data_003DA1B4;
    new (((sead::FileHandle*)fileHandle)) sead::IDisposer();
    ((sead::FileHandle*)fileHandle)->mDevice = NULL;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[0] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[1] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[2] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[3] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[4] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[5] = 0;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[6] = 0;
    field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
    ((sead::FileHandle*)fileHandle)->mHandleBuffer[7] = 0;
    ((sead::FileHandle*)fileHandle)->mDivSize = 0;
    if (!((sead::FileDevice*)fileDevice)->tryOpen(((sead::FileHandle*)fileHandle), fileName, 1, 0)) {
        isOpenFailed = 1;
    } else {
        isOpenFailed = 0;
    }
    if (isOpenFailed == 0) {
        writtenSize = 0;
        if (((sead::FileDevice*)fileDevice)->tryWrite(&writtenSize, ((sead::FileHandle*)fileHandle), (u8*)mBuffer, mSize) && (s32)mSize == (s32)writtenSize) {
            if (!((sead::FileDevice*)fileDevice)->tryClose(((sead::FileHandle*)fileHandle))) {
                rawError = ((sead::FileDevice*)fileDevice)->getLastRawError();
                device = ((sead::FileHandle*)fileHandle)->mDevice;
                field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
                fileHandle2 = ((sead::FileHandle*)fileHandle);
                if (!device) goto L5B;
            } else {
                rawError = ((sead::FileDevice*)fileDevice)->getLastRawError();
                device = ((sead::FileHandle*)fileHandle)->mDevice;
                field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
                fileHandle2 = ((sead::FileHandle*)fileHandle);
                if (!device) goto L5B;
            }
        } else {
            rawError = ((sead::FileDevice*)fileDevice)->getLastRawError();
            device = ((sead::FileHandle*)fileHandle)->mDevice;
            field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
            fileHandle2 = ((sead::FileHandle*)fileHandle);
            if (!device) goto L5B;
        }
    } else {
        rawError = ((sead::FileDevice*)fileDevice)->getLastRawError();
        device = ((sead::FileHandle*)fileHandle)->mDevice;
        field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
        fileHandle2 = ((sead::FileHandle*)fileHandle);
        if (!device) goto L5B;
    }
    device->tryClose(fileHandle2);
L5B:;
    (((sead::IDisposer*)fileHandle2))->sead::IDisposer::~IDisposer();
    ((sead::FileDevice*)fileDevice)->sead::FileDevice::~FileDevice();
    return rawError;
}

s32 nn::fs::MountSaveData(const char* archiveName)
{
    void* archive;
    s32 result;
    if (!sSaveDataArchive) {
        result = nn::fs::openSaveDataArchive(&archive, 4);
        if ((s32)((u32)result >> 0x1F) == 0) {
            s32 registerResult = nn::fs::registerArchive(archiveName, archive);
            s32 archive2 = (s32)archive;
            if ((s32)((u32)registerResult >> 0x1F) != 0) {
                vcall<void>(archive2, 0x28);
                return registerResult;
            }
            sSaveDataArchive = (void*)archive2;
            result = 0;
        }
    } else {
        result = (s32)(s32)0xC92044E7;
    }
    return result;
}

s32 nn::fs::CommitSaveData(const char* archiveName)
{
    s32 b28[1];
    s32 b24[1];
    s32 session;
    s32 v5;
    s32 character;
    s32 archive = 0;
    s32 nameHigh = archive;
    s32 nameLow_ = archive;
    s32 nameLength = archive;
    for (;;) {
        character = (s8)archiveName[nameLength];
        if (character != 0x3A) {
            s32 v6 = nameHigh << 8 | (u32)nameLow_ >> 0x18;
            nameLength++;
            nameLow_ = character | nameLow_ << 8;
            nameHigh = v6 | character >> 0x1F;
            if (nameLength < 8) continue;
            break;
        }
        v5 = nameHigh;
    L13:;
        s32 v7 = nameLow_;
        if (v5 != 0 || v7 != 0) {
            s32 index = 0;
            for (;;) {
                s32 v9 = nameLow_;
                nn::fs::ArchiveEntry* entry = &sArchiveEntries[index];
                u32 nameLow = entry->mNameLow;
                if (v5 == (s32)entry->mNameHigh && v9 == (s32)nameLow) {
                    archive = ((s32*)&data_003F71B0)[index * 4];
                    goto L2D;
                }
                s32 v10 = field<s32>(entry, 0x10);
                s32 v11 = nameLow_;
                if (v5 == field<s32>(entry, 0x14) && v11 == v10) break;
                index += 2;
                if (index >= 32) goto L2D;
            }
            archive = ((s32*)&data_003F71C0)[index * 4];
        }
    L2D:;
        if (archive == 0) return (s32)(s32)0xC8804465;
        s32 handleLow = field<s32>(archive, 0x8);
        s32 handleHigh = field<s32>(archive, 0xC);
        session = sFsSession;
        return nn::fs::ipcControlArchive(&session, nameLength, handleLow, handleHigh, 0, b24, 1, b28, 1);
    }
    nameLow_ = archive;
    v5 = archive;
    goto L13;
}

s32 nn::fs::getSaveDataFormatInfo(s32* maxFileNum, s32* maxDirectoryNum, bool* isDuplicateAll)
{
    u32 b20[2];
    s32 b18[2];
    s32 session;
    field<s32>(b18, 0x0) = (s32)b18;
    field<s32>(b18, 0x4) = 1;
    b20[1] = 1;
    session = sFsSession;
    return nn::fs::ipcGetFormatInfo(&session, (u32*)b20, maxDirectoryNum, maxFileNum, isDuplicateAll, 4, 1, b18, 1);
}
