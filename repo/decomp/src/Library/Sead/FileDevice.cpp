#include "Library/Sead/FileDevice.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Crt/WideString.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/DirectoryBase.hpp"
#include "Library/Nn/FileBaseSetPosition.hpp"
#include "Library/Nn/FsDirectory.hpp"
#include "Library/Nn/FsFindArchive.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/RomFsArchiveBase.hpp"
#include "Library/Save/SaveDataHeader.hpp"
#include "Library/Sead/CtrFileDevice.hpp"
#include "Library/Sead/DirectoryHandle.hpp"
#include "Library/Sead/FileDeviceMgr.hpp"
#include "Library/Sead/FileHandle.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/SeadDirectoryEntry.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

s32 sead::openCtrFile(nn::fs::FileStream* file, const sead::SafeString& archiveName, const sead::SafeString& path, s32 mode)
{
    sead::WFixedSafeString<256> fullPath;
    const char* pathTop = path.cstr();
    fullPath.format(L"%s:/%s", archiveName.cstr(), pathTop);
    const char16* fullPathTop = fullPath.cstr();
    file->mFile.mSizeLow = 0;
    file->mFile.mSizeHigh = 0;
    file->mFile.mPositionLow = 0;
    file->mFile.mPositionHigh = 0;
    return file->mFile.tryOpen(fullPathTop, mode);
}

s32 vswprintf(const char16* buffer, s32 size, const char16* format, va_list args)
{
    WidePrintBuffer output;
    output.mPosition = buffer;
    output.mEnd = size != 0 ? buffer + size - 1 : buffer;
    s32 length = vwprintfToBuffer(format, &output, args, (void*)&putWideLetter);
    if (size != 0) {
        ++output.mEnd;
        putWideLetter(0, &output);
    }
    return (u32)length < (u32)size ? length : -1;
}

void sead::FileDeviceMgr::unmount(sead::FileDevice* device)
{
    sead::ListNode* node = device ? &device->mListNode : NULL;
    if (field<s32>(node, 0xC) != 0) {
        field<s32>(node, 0xC) = 0;
        node->erase();
        mDevices.mCount--;
    }
    if (mDefaultDevice == device) mDefaultDevice = NULL;
}

bool sead::FileDevice::tryRead(u32* readSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    s32 partReadSize[2];
    u32 divSize;
    u32 lastRestSize;
    bool isSuccess = mPermission;
    u32 restSize = size;
    u8* dst = buffer;
    if (isSuccess) {
        if (handle) {
            isSuccess = isMatchDevice_(handle);
            if (!isSuccess) return isSuccess;
            if (dst) {
                if (handle->mDivSize == 0) return doRead_(readSize, handle, dst, restSize);
                s32 totalSize = 0;
                s32 v4 = totalSize;
                do {
                    divSize = handle->mDivSize;
                    u8* partDst = dst;
                    if ((s32)divSize > (s32)restSize) divSize = restSize;
                    field<s32>(partReadSize, 0x0) = v4;
                    if (!doRead_((u32*)partReadSize, handle, partDst, divSize)) {
                        if (!readSize) return false;
                        *readSize = totalSize;
                        return false;
                    }
                    s32 partSize = field<s32>(partReadSize, 0x0);
                    totalSize += partSize;
                    if (divSize > (u32)partSize) break;
                    lastRestSize = restSize;
                    restSize -= divSize;
                    dst = &dst[partSize];
                } while ((s32)lastRestSize != (s32)divSize);
                isSuccess = true;
                if (!readSize) return isSuccess;
                *readSize = totalSize;
                return isSuccess;
            }
        }
        return false;
    }
    return isSuccess;
}

sead::FileDevice::~FileDevice()
{
    sead::FileDeviceMgr* sFileDeviceMgr2 = sFileDeviceMgr;
    if (sFileDeviceMgr2) sFileDeviceMgr2->unmount(this);
}

// An error if there is no directory.
s32 nn::fs::readDirectory(s32* outNum, void* directory, nn::fs::DirectoryEntry* entries, s32 num)
{
    if (!outNum || !directory) return (s32)(s32)0xE0E046BC;
    nn::fs::emulateLatency(true);
    return vcall<s32>(directory, 0x0, (s32)outNum, (s32)entries, num);
}

s32 nn::fs::DirectoryBase::tryOpen(const char16* path)
{
    s32 pathParam[3];
    s32 directory;
    char16 letter;
    const char16* p = path;
    void* archive = nn::fs::findArchive(path);
    if (!archive) return (s32)(s32)0xC8804465;
    do {
        letter = *p;
        p = &p[1];
    } while (letter != 0x3A);
    field<s32>(pathParam, 0x0) = 4;
    field<s32>(pathParam, 0x4) = (s32)p;
    field<s32>(pathParam, 0x8) = (al::getStringLength(p) + 1) * 2;
    s32 result = vcall<s32>(archive, 0x4, (s32)&directory, (s32)pathParam);
    s32 v4 = (u32)result >> 0x1E & 1;
    s32 isFailed = (u32)result >> 0x1F;
    if (isFailed == 0) {
        result = directory;
        mDirectory = result;
    }
    if (isFailed == 0) result = 0;
    return result;
}

s32 sead::WBufferedSafeString::format(const char16* format, ...)
{
    const char16* stringTop = mStringTop;
    s32 bufferSize = mBufferSize;
    va_list args;
    va_start(args, format);
    s32 length = vswprintf(stringTop, bufferSize, format, args);
    va_end(args);
    if (length < 0 || length >= bufferSize) {
        length = bufferSize - 1;
        ((char16*)stringTop)[bufferSize - 1] = 0;
    }
    return length;
}

void nn::fs::closeDirectory(void* directory)
{
    if (!directory) return;
    vcall<void>(directory, 0x4);
}

nn::fs::FileStream* nn::fs::FileStream::destroy()
{
    s32 file = mFile.mFile;
    if ((file & ~1) != 0) {
        nn::fs::closeFile((void*)(file & ~1));
        mFile.mFile = 0;
    }
    return this;
}

u8* sead::FileDevice::doLoad_(sead::FileLoadArg* arg)
{
    s32 size;
    u32 readSize;
    s32 fileHandle[14];
    s32 alignmentSign;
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
    s32 divSize = arg->mDivSize;
    if (mPermission) {
        ((sead::FileHandle*)fileHandle)->mDivSize = divSize;
        sead::FileDevice* fileDevice = doOpen_(((sead::FileHandle*)fileHandle), arg->mPath, 0);
        ((sead::FileHandle*)fileHandle)->mDevice = fileDevice;
        if (fileDevice) {
            u32 bufferSize = arg->mBufferSize;
            if ((s32)bufferSize == 0) {
                size = 0;
                if (!mPermission || !doGetOpenFileSize_((u32*)&size, ((sead::FileHandle*)fileHandle))) goto L76;
                bufferSize = size + 0x1F & ~0x1F;
            }
            u8* buffer = arg->mBuffer;
            s32 isAllocated = 0;
            if (!buffer) {
                s32 alignment = arg->mAlignment;
                s32 v5 = alignment;
                if (v5 >= 0) {
                    alignmentSign = 1;
                    if (v5 > 0) goto L3F;
                } else {
                    alignmentSign = -1;
                }
                alignment = -alignment;
            L3F:;
                if (alignment <= 32) alignment = 32;
                buffer = (u8*)allocFromHeap(bufferSize, arg->mHeap, alignmentSign * alignment);
                isAllocated = 1;
            }
            size = bufferSize;
            readSize = 0;
            if (!tryRead(&readSize, ((sead::FileHandle*)fileHandle), buffer, size)) {
                if (isAllocated == 0) goto L76;
            } else {
                if (mPermission && isMatchDevice_(((sead::FileHandle*)fileHandle)) && doClose_(((sead::FileHandle*)fileHandle))) {
                    ((sead::FileHandle*)fileHandle)->mDevice = NULL;
                    arg->mReadSize = readSize;
                    arg->mRoundupSize = bufferSize;
                    arg->mNeedsUnload = isAllocated;
                    ((sead::FileHandle*)fileHandle)->sead::FileHandle::~FileHandle();
                    return buffer;
                }
                if (isAllocated == 0) goto L76;
            }
            deleteArray(buffer);
        }
    }
L76:;
    ((sead::FileHandle*)fileHandle)->sead::FileHandle::~FileHandle();
    return NULL;
}

bool sead::FileDevice::tryWrite(u32* writtenSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    bool isSuccess = mPermission;
    if (isSuccess) {
        if (!handle || !buffer) {
            isSuccess = false;
        } else {
            isSuccess = isMatchDevice_(handle);
            if (isSuccess) isSuccess = doWrite_(writtenSize, handle, buffer, size);
        }
    }
    return isSuccess;
}

bool sead::CtrFileDevice::doGetOpenFileSize_(u32* size, sead::FileHandle* handle)
{
    s32 fileSize[3];
    field<s32>(fileSize, 0x0) = 0;
    field<s32>(fileSize, 0x4) = 0;
    mLastRawError = ((nn::fs::FileBase*)&handle->mHandleBuffer[2])->tryGetSize((s64*)fileSize);
    s32 sizeLow = field<s32>(fileSize, 0x0);
    s32 sizeHigh = field<s32>(fileSize, 0x4);
    if (sizeHigh >= 0) {
        *size = sizeLow;
        sizeLow = mLastRawError;
    }
    return sizeHigh < 0 ? 0 : (sizeLow >> 0x1F) + 1;
}

bool sead::CtrFileDevice::doGetFileSize_(u32* size, const sead::SafeString& path)
{
    s32 file[13];
    field<s32>(file, 0x8) = 0;
    field<s32>(file, 0xC) = 0;
    field<s32>(file, 0x10) = 0;
    field<s32>(file, 0x14) = 0;
    field<s32>(file, 0x18) = 0;
    s32 v = data_003D7B04;
    field<s32>(file, 0x0) = v;
    field<s32>(file, field<s32>(v, -0x30)) = data_003D7B24;
    field<s32>(file, 0x4) = data_003D7B28;
    s32 result = sead::openCtrFile((nn::fs::FileStream*)file, getArchiveName(), path, 1);
    mLastRawError = result;
    if ((result & (s32)0x80000000) >= 0) {
        field<s32>(file, 0x20) = 0;
        field<s32>(file, 0x24) = 0;
        mLastRawError = ((nn::fs::FileBase*)((s32)file + 8))->tryGetSize((s64*)((s32)file + 32));
        s32 sizeLow = field<s32>(file, 0x20);
        if (field<s32>(file, 0x24) >= 0) {
            *size = sizeLow;
            s32 isSuccess = (mLastRawError >> 0x1F) + 1;
            ((nn::fs::FileStream*)file)->destroy();
            return isSuccess;
        }
    }
    ((nn::fs::FileStream*)file)->destroy();
    return false;
}

bool sead::CtrFileDevice::doIsExistFile_(bool* exists, const sead::SafeString& path)
{
    s32 file[8];
    nn::fs::Directory directory;
    field<s32>(&directory, 0x0) = (s32)data_003D7E50;
    directory.mDirectory.mDirectory = 0;
    s32 directoryResult = sead::openCtrDirectory(&directory, getArchiveName(), path);
    mLastRawError = directoryResult;
    if (((s32)((u32)(directoryResult & 0x3FC00) >> 0xA) == 0x11 && (directoryResult & 0x3FF) >= 0x64 && (directoryResult & 0x3FF) <= 0xB3) || (directoryResult & (s32)0x80000000) >= 0) {
        *exists = false;
        nn::fs::closeDirectory((void*)directory.mDirectory.mDirectory);
        return true;
    }
    field<s32>(file, 0x8) = 0;
    field<s32>(file, 0xC) = 0;
    field<s32>(file, 0x10) = 0;
    field<s32>(file, 0x14) = 0;
    field<s32>(file, 0x18) = 0;
    s32 v3 = data_003D7B04;
    field<s32>(file, 0x0) = v3;
    field<s32>(file, field<s32>(v3, -0x30)) = data_003D7B24;
    field<s32>(file, 0x4) = data_003D7B28;
    s32 fileResult = sead::openCtrFile((nn::fs::FileStream*)file, getArchiveName(), path, 1);
    mLastRawError = fileResult;
    if ((fileResult & (s32)0x80000000) >= 0) {
        *exists = true;
        ((nn::fs::FileStream*)file)->destroy();
        nn::fs::closeDirectory((void*)directory.mDirectory.mDirectory);
        return true;
    }
    *exists = false;
    ((nn::fs::FileStream*)file)->destroy();
    nn::fs::closeDirectory((void*)directory.mDirectory.mDirectory);
    return false;
}

sead::FileDevice* sead::CtrFileDevice::doOpenDirectory_(sead::DirectoryHandle* handle, const sead::SafeString& path)
{
    handle->mHandleBuffer[0] = (s32)data_003D7E50;
    handle->mHandleBuffer[1] = 0;
    s32 result = sead::openCtrDirectory((nn::fs::Directory*)handle->mHandleBuffer, getArchiveName(), path);
    mLastRawError = result;
    return (result & (s32)0x80000000) < 0 ? NULL : this;
}

bool sead::CtrFileDevice::doReadDirectory_(u32* readNum, sead::DirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num)
{
    s32 entry[140];
    s32 name[2];
    s32 num2;
    s32 entryNum = 0;
    if ((s32)num != 0) {
        field<s32>(entry, 0x22C) = (s32)data_003D9C60;
        for (;;) {
            num2 = 0;
            s32 result = nn::fs::readDirectory(&num2, (void*)handle->mHandleBuffer[1], (nn::fs::DirectoryEntry*)entry, 1);
            mLastRawError = result;
            if ((s32)((u32)result >> 0x1F) != 0) break;
            if (num2 == 0) {
                if (!readNum) return true;
                *readNum = entryNum;
                return true;
            }
            sead::DirectoryEntry* outEntry = &entries[entryNum];
            s32 v3 = field<s32>(entry, 0x22C);
            field<s32>(entry, 0x228) = (s32)outEntry;
            field<s32>(((sead::SafeString*)name), 0x0) = v3;
            ((sead::SafeString*)name)->mStringTop = (const char*)entry;
            ((void (*)(s32))field<s32>(field<s32>(entry, 0x22C), 0x8))((s32)((sead::SafeString*)name));
            s32 length = sead::WSafeString::calcLength((const char16*)((sead::SafeString*)name)->mStringTop);
            s32 bufferSize = outEntry->mName.mBufferSize;
            const char* stringTop = outEntry->mName.mStringTop;
            if (bufferSize <= length) length = bufferSize - 1;
            const char* p = ((sead::SafeString*)name)->cstr();
            if (length > 0) {
                const char* src = &p[-2];
                const char* dst = &stringTop[-1];
                if ((length & 1) != 0) {
                    u16 v7 = field<u16>(src, 0x2);
                    src = &src[2];
                    ((char*)dst)[1] = v7;
                    dst = &dst[1];
                }
                s32 pairNum = length >> 1;
                if (pairNum != 0) {
                    do {
                        pairNum--;
                        ((char*)dst)[1] = field<u16>(src, 0x2);
                        u16 v9 = field<u16>(src, 0x4);
                        src = &src[4];
                        ((char*)dst)[2] = v9;
                        dst = &dst[2];
                    } while (pairNum != 0);
                }
            }
            ((char*)stringTop)[length] = 0;
            entryNum++;
            field<u8>(field<s32>(entry, 0x228), 0x10C) = field<u8>(entry, 0x21C);
            if ((u32)entryNum >= num) goto L5E;
        }
        if (readNum) *readNum = num2;
        return false;
    }
L5E:;
    if (readNum) *readNum = num;
    return true;
}

bool sead::CtrFileDevice::doCloseDirectory_(sead::DirectoryHandle* handle)
{
    nn::fs::closeDirectory((void*)handle->mHandleBuffer[1]);
    handle->mHandleBuffer[1] = 0;
    vcall<void>(handle->mHandleBuffer, 0x0);
    mLastRawError = 0;
    return true;
}

s32 sead::openCtrDirectory(nn::fs::Directory* directory, const sead::SafeString& archiveName, const sead::SafeString& path)
{
    sead::WFixedSafeString<256> fullPath;
    const char* pathTop = path.cstr();
    fullPath.format(L"%s:/%s", archiveName.cstr(), pathTop);
    return directory->mDirectory.tryOpen(fullPath.cstr());
}

sead::FileDevice* sead::CtrFileDevice::doOpen_(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag)
{
    s32 exists[1];
    s32 mode = 1;
    if (openFlag != 0) {
        if (openFlag != 1) {
            if (openFlag == 2) {
                mode = 3;
                goto L10;
            }
            if (openFlag != 3) goto L10;
        }
        mode = 6;
    }
L10:;
    field<u8>(exists, 0x0) = 0;
    sead::CtrFileDevice* result = (sead::CtrFileDevice*)doIsExistFile_((bool*)exists, path);
    if (result) {
        if (openFlag != 3 || field<u8>(exists, 0x0) == 0) {
            handle->mHandleBuffer[2] = 0;
            handle->mHandleBuffer[3] = 0;
            handle->mHandleBuffer[4] = 0;
            handle->mHandleBuffer[5] = 0;
            handle->mHandleBuffer[6] = 0;
            s32 v3 = data_003D7B04;
            handle->mHandleBuffer[0] = v3;
            field<s32>(handle, field<s32>(v3, -0x30) + 0x14) = data_003D7B24;
            handle->mHandleBuffer[1] = data_003D7B28;
            field<u8>(handle, 0x30) = 0;
            s32 openResult = sead::openCtrFile((nn::fs::FileStream*)handle->mHandleBuffer, getArchiveName(), path, mode);
            mLastRawError = openResult;
            if ((openResult & (s32)0x80000000) >= 0) {
                result = this;
                field<u8>(handle, 0x30) = openFlag;
                return result;
            }
        }
        result = NULL;
    }
    return result;
}

bool sead::CtrFileDevice::doRead_(u32* readSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    s32 actualSize;
    u8 openFlag = field<u8>(handle, 0x30);
    if (openFlag != 1 && openFlag != 3) {
        actualSize = 0;
        mLastRawError = ((nn::fs::FileBase*)&handle->mHandleBuffer[2])->tryRead(&actualSize, buffer, size);
        s32 doneSize = actualSize;
        if (doneSize >= 0) {
            if (readSize) *readSize = doneSize;
            return (mLastRawError >> 0x1F) + 1;
        }
    }
    return false;
}

bool sead::CtrFileDevice::doClose_(sead::FileHandle* handle)
{
    u32 file = handle->mHandleBuffer[2];
    if ((s32)(file & ~1) != 0) {
        nn::fs::closeFile((void*)(file & ~1));
        handle->mHandleBuffer[2] = 0;
    }
    ((nn::fs::FileStream*)handle->mHandleBuffer)->destroy();
    mLastRawError = 0;
    return true;
}

bool sead::CtrFileDevice::doWrite_(u32* writtenSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    s32 actualSize[2];
    if (field<u8>(handle, 0x30) != 0) {
        field<s32>(actualSize, 0x0) = 0;
        mLastRawError = ((nn::fs::FileBase*)&handle->mHandleBuffer[2])->tryWrite((s32*)actualSize, buffer, size, true);
        s32 doneSize = field<s32>(actualSize, 0x0);
        if (doneSize >= 0) {
            if (writtenSize) *writtenSize = doneSize;
            return (mLastRawError >> 0x1F) + 1;
        }
    }
    return false;
}

bool sead::FileDevice::isMatchDevice_(sead::FileHandle* handle)
{
    return handle->mDevice == this ? 1 : 0;
}

s32 sead::CtrFileDevice::doGetLastRawError_()
{
    return mLastRawError;
}
