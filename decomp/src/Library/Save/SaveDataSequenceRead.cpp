#include "Library/Save/SaveDataSequenceReadParts.hpp"

#include "Library/Save/SaveDataHeader.hpp"
#include "Library/Save/SaveDataSequenceRead.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/CtrFileDevice.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileHandle.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::SaveDataSequenceRead::SaveDataSequenceRead()
{
    mBuffer = NULL;
    mSize = 0;
    mVersion = 0;
    mIsBroken = false;
}

s32 al::SaveDataSequenceRead::threadFunc(const char* fileName)
{
    u32 readSize;
    s32 result = al::checkSaveDataFormat();
    if ((result & (s32)0x80000000) >= 0) {
        result = al::mountSaveData();
        if ((result & (s32)0x80000000) >= 0) {
            readSize = 0;
            s32 readResult = readFile_(fileName, &readSize);
            if ((readResult & (s32)0x80000000) >= 0) {
                al::SaveDataHeader* buffer = mBuffer;
                s32 readSize2 = readSize;
                if ((s32)buffer->mVersion == (s32)mVersion && (s32)buffer->mSize == readSize2) {
                    u32 checksum = buffer->calcChecksum();
                    if ((s32)checksum == (s32)buffer->mChecksum) goto L24;
                }
                mIsBroken = true;
            }
        L24:;
            result = al::unmountSaveData();
            if ((result & (s32)0x80000000) >= 0) {
                result = readResult;
                if ((readResult & (s32)0x80000000) >= 0) {
                    result = mIsBroken;
                    if (result != 0) result = al::getInvalidResult();
                }
            }
        }
    }
    return result;
}

s32 al::SaveDataSequenceRead::readFile_(const char* fileName, u32* readSize)
{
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
    if (!((sead::FileDevice*)fileDevice)->tryOpen(((sead::FileHandle*)fileHandle), fileName, 0, 0)) {
        isOpenFailed = 1;
    } else {
        isOpenFailed = 0;
    }
    if (isOpenFailed == 0) {
        if (((sead::FileDevice*)fileDevice)->tryRead(readSize, ((sead::FileHandle*)fileHandle), (u8*)mBuffer, mSize) && (s32)*readSize == (s32)mSize) {
            if (!((sead::FileDevice*)fileDevice)->tryClose(((sead::FileHandle*)fileHandle))) {
                rawError = ((sead::FileDevice*)fileDevice)->getLastRawError();
                device = ((sead::FileHandle*)fileHandle)->mDevice;
                field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
                fileHandle2 = ((sead::FileHandle*)fileHandle);
                if (!device) goto L5A;
            } else {
                rawError = ((sead::FileDevice*)fileDevice)->getLastRawError();
                device = ((sead::FileHandle*)fileHandle)->mDevice;
                field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
                fileHandle2 = ((sead::FileHandle*)fileHandle);
                if (!device) goto L5A;
            }
        } else {
            rawError = ((sead::FileDevice*)fileDevice)->getLastRawError();
            device = ((sead::FileHandle*)fileHandle)->mDevice;
            field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
            fileHandle2 = ((sead::FileHandle*)fileHandle);
            if (!device) goto L5A;
        }
    } else {
        rawError = ((sead::FileDevice*)fileDevice)->getLastRawError();
        device = ((sead::FileHandle*)fileHandle)->mDevice;
        field<s32>(((sead::FileHandle*)fileHandle), 0x0) = (s32)data_003D9428;
        fileHandle2 = ((sead::FileHandle*)fileHandle);
        if (!device) goto L5A;
    }
    device->tryClose(fileHandle2);
L5A:;
    (((sead::IDisposer*)fileHandle2))->sead::IDisposer::~IDisposer();
    ((sead::FileDevice*)fileDevice)->sead::FileDevice::~FileDevice();
    return rawError;
}
