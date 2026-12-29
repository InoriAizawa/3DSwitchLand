#include "Library/Sead/ArchiveFileDevice.hpp"

#include "Library/Eft/EditorModelParts.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/AudioDataMgr.hpp"
#include "Library/Sead/DirectoryHandle.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileHandle.hpp"
#include "Library/Sead/NarcArchiveRes.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/SeadDirectoryEntry.hpp"
#include "Library/Sead/SoundHeap.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::ArchiveFileDevice::ArchiveFileDevice(sead::NarcArchiveRes* archive)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mListData = this;
    mList = NULL;
    field<s32>(this, 0x20) = (s32)data_003D9CE4;
    mPermission = true;
    mDriveName.copy("arc");
    mArchive = archive;
}

bool sead::ArchiveFileDevice::doGetOpenFileSize_(u32* size, sead::FileHandle* handle)
{
    s32 isSuccess;
    if (!handle || !mArchive) {
        isSuccess = 0;
    } else {
        *size = handle->mHandleBuffer[2];
        isSuccess = 1;
    }
    return isSuccess;
}

bool sead::ArchiveFileDevice::doGetFileSize_(u32* size, const sead::SafeString& path)
{
    sead::ArchiveFileInfo archiveFileInfo;
    s32 archive = (s32)mArchive;
    if (archive != 0) {
        archive = (s32)path.cstr();
        if (archive != 0) {
            archiveFileInfo.mStartOffset = 0;
            archiveFileInfo.mLength = 0;
            sead::NarcArchiveRes* archive2 = mArchive;
            archive = (s32)archive2->getFileImpl_(path, &archiveFileInfo);
            if (archive != 0) {
                *size = archiveFileInfo.mLength;
                archive = 1;
            }
        }
    }
    return archive;
}

bool sead::ArchiveFileDevice::doIsExistFile_(bool* exists, const sead::SafeString& path)
{
    s32 archive = (s32)mArchive;
    if (archive != 0) {
        archive = (s32)path.cstr();
        if (archive != 0) {
            sead::NarcArchiveRes* archive2 = mArchive;
            s32 fileImpl_ = (s32)archive2->getFileImpl_(path, NULL);
            if (fileImpl_ != 0) fileImpl_ = 1;
            *exists = fileImpl_;
            archive = 1;
        }
    }
    return archive;
}

sead::FileDevice* sead::ArchiveFileDevice::doOpenDirectory_(sead::DirectoryHandle* handle, const sead::SafeString& path)
{
    sead::ArchiveFileDevice* archiveFileDevice;
    if (handle) {
        sead::NarcArchiveRes* archive = mArchive;
        if (archive) {
            archiveFileDevice = (sead::ArchiveFileDevice*)archive->openDirectoryImpl_((sead::NarcDirectoryHandle*)handle->mHandleBuffer, path);
            if (!archiveFileDevice) return archiveFileDevice;
            archiveFileDevice = this;
            return archiveFileDevice;
        }
    }
    archiveFileDevice = NULL;
    return archiveFileDevice;
}

bool sead::ArchiveFileDevice::doReadDirectory_(u32* readNum, sead::DirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num)
{
    s32 isSuccess;
    sead::NarcArchiveRes* archive = mArchive;
    if (!archive) {
        isSuccess = 0;
    } else {
        u32 entryNum = archive->readDirectoryImpl_((sead::NarcDirectoryHandle*)handle->mHandleBuffer, entries, num);
        if (readNum) *readNum = entryNum;
        isSuccess = 1;
    }
    return isSuccess;
}

bool sead::ArchiveFileDevice::doCloseDirectory_(sead::DirectoryHandle* handle)
{
    sead::NarcArchiveRes* archive = mArchive;
    if (!archive) return false;
    return archive->closeDirectoryImpl_((sead::NarcDirectoryHandle*)handle->mHandleBuffer);
}

u8* sead::ArchiveFileDevice::doLoad_(sead::FileLoadArg* arg)
{
    sead::ArchiveFileInfo archiveFileInfo;
    void* file;
    if (!mArchive) {
        file = NULL;
    } else if (!arg->mBuffer && !arg->mHeap) {
        archiveFileInfo.mStartOffset = 0;
        archiveFileInfo.mLength = 0;
        sead::NarcArchiveRes* archive = mArchive;
        file = archive->getFileImpl_(arg->mPath, &archiveFileInfo);
        if (file) {
            arg->mReadSize = archiveFileInfo.mLength;
            u32 length = archiveFileInfo.mLength;
            arg->mNeedsUnload = false;
            arg->mRoundupSize = length;
            return (u8*)file;
        }
    } else {
        file = (void*)sead::FileDevice::doLoad_(arg);
    }
    return (u8*)file;
}

sead::FileDevice* sead::ArchiveFileDevice::doOpen_(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag)
{
    if (!handle) return NULL;
    sead::NarcArchiveRes* archive = mArchive;
    if (archive) {
        archive = (sead::NarcArchiveRes*)path.cstr();
        if (archive) {
            sead::NarcArchiveRes* archive2 = mArchive;
            archive = (sead::NarcArchiveRes*)archive2->getFileImpl_(path, (sead::ArchiveFileInfo*)&handle->mHandleBuffer[1]);
            if (archive) {
                handle->mHandleBuffer[0] = (s32)archive;
                archive = (sead::NarcArchiveRes*)this;
                handle->mHandleBuffer[3] = 0;
            }
        }
    }
    return (sead::FileDevice*)archive;
}

bool sead::ArchiveFileDevice::doRead_(u32* readSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    u32 readBytes = size;
    u32 fileSize = handle->mHandleBuffer[2];
    u32 position = handle->mHandleBuffer[3];
    if (position + readBytes > fileSize) readBytes = fileSize - position;
    memcpy(buffer, (void*)(position + handle->mHandleBuffer[0]), readBytes);
    handle->mHandleBuffer[3] += readBytes;
    if (readSize) *readSize = readBytes;
    return true;
}

bool sead::ArchiveFileDevice::doClose_(sead::FileHandle* handle)
{
    return true;
}

bool sead::ArchiveFileDevice::doWrite_(u32* writtenSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    return false;
}

sead::ArchiveFileDevice::~ArchiveFileDevice()
{

}

void sead::SoundHeap::setDataMgr(sead::AudioDataMgr* dataMgr, s32 soundArchive)
{
    mDataMgr = dataMgr;
    mSoundArchive = soundArchive;
}

s32 sead::ArchiveFileDevice::doGetLastRawError_()
{
    return 0;
}
