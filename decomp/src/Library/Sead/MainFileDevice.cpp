#include "Library/Sead/MainFileDevice.hpp"

#include "Library/Eft/EditorModelParts.hpp"
#include "Library/Resource/RomFileDevice.hpp"
#include "Library/Sead/CtrFileDevice.hpp"
#include "Library/Sead/DirectoryHandle.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileHandle.hpp"
#include "Library/Sead/MainFileDeviceTypes.hpp"
#include "Library/Sead/SeadDirectoryEntry.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D980C[];

sead::MainFileDevice::MainFileDevice(sead::Heap* heap)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mListData = this;
    mList = NULL;
    field<s32>(this, 0x20) = (s32)data_003D9CE4;
    mPermission = true;
    mDriveName.copy("main");
    mFileDevice = NULL;
    void* ctrDevice = newFromHeap(0x54, heap, 4);
    if (ctrDevice) {
        new (ctrDevice) sead::CtrFileDevice("ctr");
        field<s32>(ctrDevice, 0x0) = (s32)data_003D980C;
    }
    mFileDevice = (sead::FileDevice*)ctrDevice;
}

bool sead::MainFileDevice::doCloseDirectory_(sead::DirectoryHandle* handle)
{
    return mFileDevice->tryCloseDirectory(handle);
}

bool sead::FileDevice::tryCloseDirectory(sead::DirectoryHandle* handle)
{
    bool permission = mPermission;
    if (permission) {
        if (!handle) {
            permission = false;
        } else {
            permission = isMatchDevice_((sead::FileHandle*)handle);
            if (permission) {
                permission = doCloseDirectory_(handle);
                if (permission) handle->mDevice = NULL;
            }
        }
    }
    return permission;
}

bool sead::FileDevice::tryReadDirectory(u32* readNum, sead::DirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num)
{
    u32 entryNum;
    bool permission = mPermission;
    if (permission) {
        if (handle) {
            permission = isMatchDevice_((sead::FileHandle*)handle);
            if (!permission) return permission;
            entryNum = 0;
            permission = doReadDirectory_(&entryNum, handle, entries, num);
            if (readNum) *readNum = entryNum;
            if (entryNum <= num) return permission;
        }
        permission = false;
    }
    return permission;
}

sead::FileDevice* sead::MainFileDevice::doOpenDirectory_(sead::DirectoryHandle* handle, const sead::SafeString& path)
{
    return mFileDevice->tryOpenDirectory(handle, path);
}

bool sead::MainFileDevice::doClose_(sead::FileHandle* handle)
{
    return mFileDevice->tryClose(handle);
}

bool sead::FileDevice::tryClose(sead::FileHandle* handle)
{
    bool permission = mPermission;
    if (permission) {
        if (!handle) {
            permission = false;
        } else {
            permission = isMatchDevice_(handle);
            if (permission) {
                permission = doClose_(handle);
                if (permission) handle->mDevice = NULL;
            }
        }
    }
    return permission;
}

sead::FileDevice* sead::FileDevice::tryOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag, s32 divSize)
{
    sead::FileDevice* fileDevice;
    if (!mPermission || !handle) {
        fileDevice = NULL;
    } else {
        handle->mDivSize = divSize;
        fileDevice = doOpen_(handle, path, openFlag);
        handle->mDevice = fileDevice;
    }
    return fileDevice;
}

s32 sead::MainFileDevice::doGetLastRawError_()
{
    return mFileDevice->getLastRawError();
}

bool sead::MainFileDevice::doIsExistFile_(bool* exists, const sead::SafeString& path)
{
    return mFileDevice->tryIsExistFile(exists, path);
}

bool sead::MainFileDevice::doGetOpenFileSize_(u32* size, sead::FileHandle* handle)
{
    sead::FileDevice* fileDevice = mFileDevice;
    if (!fileDevice->mPermission || !handle || !size) return false;
    return fileDevice->doGetOpenFileSize_(size, handle);
}

bool sead::MainFileDevice::doGetFileSize_(u32* size, const sead::SafeString& path)
{
    return mFileDevice->tryGetFileSize(size, path);
}

bool sead::MainFileDevice::doReadDirectory_(u32* readNum, sead::DirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num)
{
    return mFileDevice->tryReadDirectory(readNum, handle, entries, num);
}

sead::FileDevice* sead::MainFileDevice::doOpen_(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag)
{
    return mFileDevice->tryOpen(handle, path, openFlag, handle->mDivSize);
}

bool sead::MainFileDevice::doRead_(u32* readSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    return mFileDevice->tryRead(readSize, handle, buffer, size);
}

bool sead::MainFileDevice::doWrite_(u32* writtenSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    return mFileDevice->tryWrite(writtenSize, handle, buffer, size);
}

sead::MainFileDevice::~MainFileDevice()
{
    if (mFileDevice != NULL) {
        delete mFileDevice;
        mFileDevice = NULL;
    }
}

bool sead::MainFileDevice::isMatchDevice_(sead::FileHandle* handle)
{
    sead::FileDevice* fileDevice = mFileDevice;
    return fileDevice->isMatchDevice_(handle);
}
