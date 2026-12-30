#include "Library/Resource/RomFileDevice.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Eft/EditorModelParts.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DirectoryBase.hpp"
#include "Library/Nn/FileBaseSetPosition.hpp"
#include "Library/Nn/FsDirectory.hpp"
#include "Library/Nn/RomFsArchiveBase.hpp"
#include "Library/Sead/DirectoryHandle.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileHandle.hpp"
#include "Library/Sead/SeadDirectoryEntry.hpp"
#include "Raw.hpp"
#include "System/GameSystem.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::RomFileDevice::RomFileDevice(const sead::SafeString& driveName)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mListData = this;
    mList = NULL;
    field<s32>(this, 0x20) = (s32)data_003D9CE4;
    mPermission = true;
    mDriveName.copy(driveName);
    mLastRawError = 0;
}

bool al::RomFileDevice::doGetOpenFileSize_(u32* size, sead::FileHandle* handle)
{
    s32 fileSize[3];
    s32 result = ((nn::fs::FileBase*)&handle->mHandleBuffer[2])->tryGetSize((s64*)fileSize);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    f32 x5 = field<f32>(fileSize, 0x0);
    s32 lastRawError = 0;
    s32 sizeHigh = field<s32>(fileSize, 0x4);
    mLastRawError = lastRawError;
    if (sizeHigh >= 0) {
        (f32&)*size = x5;
        lastRawError = mLastRawError;
    }
    if (sizeHigh >= 0) lastRawError = (lastRawError >> 0x1F) + 1;
    return lastRawError;
}

bool al::RomFileDevice::doGetFileSize_(u32* size, const sead::SafeString& path)
{
    s32 b40[8];
    s32 b20[4];
    field<s32>(b40, 0x8) = 0;
    field<s32>(b40, 0xC) = 0;
    field<s32>(b40, 0x10) = 0;
    field<s32>(b40, 0x14) = 0;
    field<s32>(b40, 0x18) = 0;
    s32 vtable = data_003D7B04;
    field<s32>(b40, 0x0) = vtable;
    field<s32>(b40, field<s32>(vtable, -0x30)) = data_003D7B24;
    field<s32>(b40, 0x4) = data_003D7B28;
    s32 openResult = openFileStream((nn::fs::FileStream*)b40, "rom", path, 1);
    mLastRawError = openResult;
    if ((openResult & (s32)0x80000000) >= 0) {
        s32 sizeResult = ((nn::fs::FileBase*)((s32)b40 + 8))->tryGetSize((s64*)b20);
        if ((s32)((u32)sizeResult >> 0x1F) != 0) nn::err::throwFatalResult(sizeResult);
        f32 x9 = field<f32>(b20, 0x0);
        s32 sizeHigh = field<s32>(b20, 0x4);
        mLastRawError = 0;
        if (sizeHigh >= 0) {
            (f32&)*size = x9;
            s32 isSuccess = (mLastRawError >> 0x1F) + 1;
            ((nn::fs::FileStream*)b40)->destroy();
            return isSuccess;
        }
    }
    ((nn::fs::FileStream*)b40)->destroy();
    return false;
}

bool al::RomFileDevice::doIsExistFile_(bool* exists, const sead::SafeString& path)
{
    nn::fs::Directory directory;
    nn::fs::FileStream fileStream;
    field<s32>(&directory, 0x0) = (s32)data_003D7E50;
    directory.mDirectory.mDirectory = 0;
    s32 directoryResult = ::tryOpenDirectory(&directory, "rom", path);
    mLastRawError = directoryResult;
    if (((s32)((u32)(directoryResult & 0x3FC00) >> 0xA) == 0x11 && (directoryResult & 0x3FF) >= 0x64 && (directoryResult & 0x3FF) <= 0xB3) || (directoryResult & (s32)0x80000000) >= 0) {
        *exists = false;
        nn::fs::closeDirectory((void*)directory.mDirectory.mDirectory);
        return true;
    }
    fileStream.mFile.mFile = 0;
    fileStream.mFile.mPositionLow = 0;
    fileStream.mFile.mPositionHigh = 0;
    fileStream.mFile.mSizeLow = 0;
    fileStream.mFile.mSizeHigh = 0;
    s32 vtable = data_003D7B04;
    fileStream.unk0 = vtable;
    field<s32>(&fileStream, field<s32>(vtable, -0x30)) = data_003D7B24;
    fileStream.unk4 = data_003D7B28;
    s32 fileResult = tryOpenFileStream(&fileStream, "rom", path, 1);
    mLastRawError = fileResult;
    if ((fileResult & (s32)0x80000000) >= 0) {
        *exists = true;
        fileStream.destroy();
        nn::fs::closeDirectory((void*)directory.mDirectory.mDirectory);
        return true;
    }
    if ((s32)((u32)fileResult >> 0x1F) != 0) nn::err::throwFatalResult(fileResult);
    *exists = false;
    fileStream.destroy();
    nn::fs::closeDirectory((void*)directory.mDirectory.mDirectory);
    return false;
}

sead::FileDevice* al::RomFileDevice::doOpenDirectory_(sead::DirectoryHandle* handle, const sead::SafeString& path)
{
    handle->mHandleBuffer[0] = (s32)data_003D7E50;
    handle->mHandleBuffer[1] = 0;
    sead::WFixedSafeString<256> text;
    const char* pathString = path.cstr();
    text.format(L"%s:/%s", ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("rom"))->cstr(), pathString);
    s32 result = ((nn::fs::DirectoryBase*)&handle->mHandleBuffer[1])->tryOpen(text.cstr());
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    mLastRawError = 0;
    return this;
}

bool al::RomFileDevice::doReadDirectory_(u32* readNum, sead::DirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num)
{
    nn::fs::DirectoryEntry nativeEntry;
    s32 wSafeString[2];
    s32 readEntryNum;
    s32 i = 0;
    if ((s32)num != 0) {
        for (;;) {
            s32 result = nn::fs::readDirectory(&readEntryNum, (void*)handle->mHandleBuffer[1], &nativeEntry, 1);
            if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
            s32 readEntryNum2 = readEntryNum;
            mLastRawError = 0;
            if (readEntryNum2 == 0) break;
            field<s32>(((sead::WSafeString*)wSafeString), 0x0) = (s32)data_003D9C60;
            sead::DirectoryEntry* directoryEntry = &entries[i];
            ((sead::WSafeString*)wSafeString)->mStringTop = (const char16*)&nativeEntry;
            s32 v5 = ((sead::WSafeString*)wSafeString)->calcLength();
            s32 bufferSize = directoryEntry->mName.mBufferSize;
            const char* stringTop = directoryEntry->mName.mStringTop;
            if (bufferSize <= v5) v5 = bufferSize - 1;
            const char16* p = ((sead::WSafeString*)wSafeString)->cstr();
            if (v5 > 0) {
                const char16* source = &p[-1];
                const char* destination = &stringTop[-1];
                if ((v5 & 1) != 0) {
                    char16 p22 = source[1];
                    source = &source[1];
                    ((char*)destination)[1] = p22;
                    destination = &destination[1];
                }
                s32 pairNum = v5 >> 1;
                if (pairNum != 0) {
                    do {
                        pairNum--;
                        ((char*)destination)[1] = source[1];
                        char16 p23 = source[2];
                        source = &source[2];
                        ((char*)destination)[2] = p23;
                        destination = &destination[2];
                    } while (pairNum != 0);
                }
            }
            ((char*)stringTop)[v5] = 0;
            i++;
            directoryEntry->mIsDirectory = nativeEntry.mIsDirectory;
            if ((u32)i >= num) goto L54;
        }
        if (!readNum) return true;
        *readNum = i;
        return true;
    }
L54:;
    if (readNum) *readNum = num;
    return true;
}

bool al::RomFileDevice::doCloseDirectory_(sead::DirectoryHandle* handle)
{
    nn::fs::closeDirectory((void*)handle->mHandleBuffer[1]);
    handle->mHandleBuffer[1] = 0;
    vcall<void>(handle->mHandleBuffer, 0x0);
    mLastRawError = 0;
    return true;
}

sead::FileDevice* al::RomFileDevice::doOpen_(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag)
{
    al::RomFileDevice* romFileDevice;
    if (openFlag == 0 || (openFlag != 1 && openFlag != 2 && openFlag != 3)) {
        handle->mHandleBuffer[2] = 0;
        handle->mHandleBuffer[3] = 0;
        handle->mHandleBuffer[4] = 0;
        handle->mHandleBuffer[5] = 0;
        handle->mHandleBuffer[6] = 0;
        s32 vtable = data_003D7B04;
        handle->mHandleBuffer[0] = vtable;
        field<s32>(handle, field<s32>(vtable, -0x30) + 0x14) = data_003D7B24;
        handle->mHandleBuffer[1] = data_003D7B28;
        field<u8>(handle, 0x30) = 0;
        s32 result = openFileStream((nn::fs::FileStream*)handle->mHandleBuffer, "rom", path, 1);
        mLastRawError = result;
        if ((result & (s32)0x80000000) >= 0) {
            romFileDevice = this;
            field<u8>(handle, 0x30) = openFlag;
            return romFileDevice;
        }
    }
    romFileDevice = NULL;
    return romFileDevice;
}

bool al::RomFileDevice::doRead_(u32* readSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    s32 readBytes;
    readBytes = (s32)buffer;
    u8 openFlag = field<u8>(handle, 0x30);
    if (openFlag != 1 && openFlag != 3) {
        s32 result = ((nn::fs::FileBase*)&handle->mHandleBuffer[2])->tryRead(&readBytes, buffer, size);
        if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
        s32 readBytes2 = readBytes;
        mLastRawError = 0;
        if (readBytes2 >= 0) {
            if (readSize) *readSize = readBytes2;
            return (mLastRawError >> 0x1F) + 1;
        }
    }
    return false;
}

bool al::RomFileDevice::doClose_(sead::FileHandle* handle)
{
    u32 handleBuffer = handle->mHandleBuffer[2];
    if ((s32)(handleBuffer & ~1) != 0) {
        nn::fs::closeFile((void*)(handleBuffer & ~1));
        handle->mHandleBuffer[2] = 0;
    }
    ((nn::fs::FileStream*)handle->mHandleBuffer)->destroy();
    mLastRawError = 0;
    return true;
}

bool al::RomFileDevice::doWrite_(u32* writtenSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    s32 written[2];
    if (field<u8>(handle, 0x30) != 0) {
        s32 result = ((nn::fs::FileBase*)&handle->mHandleBuffer[2])->tryWrite((s32*)written, buffer, size, true);
        if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
        s32 writtenBytes = field<s32>(written, 0x0);
        mLastRawError = 0;
        if (writtenBytes >= 0) {
            if (writtenSize) *writtenSize = writtenBytes;
            return (mLastRawError >> 0x1F) + 1;
        }
    }
    return false;
}

al::RomFileDevice::~RomFileDevice()
{

}

s32 openFileStream(nn::fs::FileStream* stream, const sead::SafeString& drive, const sead::SafeString& path, s32 openMode)
{
    sead::WFixedSafeString<256> text;
    const char* pathString = path.cstr();
    text.format(L"%s:/%s", drive.cstr(), pathString);
    const char16* fullPath = text.cstr();
    stream->mFile.mSizeLow = 0;
    stream->mFile.mSizeHigh = 0;
    stream->mFile.mPositionLow = 0;
    stream->mFile.mPositionHigh = 0;
    s32 result = stream->mFile.tryOpen(fullPath, openMode);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    return 0;
}

s32 al::RomFileDevice::doGetLastRawError_()
{
    return mLastRawError;
}

s32 tryOpenDirectory(nn::fs::Directory* directory, const sead::SafeString& drive, const sead::SafeString& path)
{
    sead::WFixedSafeString<256> text;
    const char* pathString = path.cstr();
    text.format(L"%s:/%s", drive.cstr(), pathString);
    return directory->mDirectory.tryOpen(text.cstr());
}

s32 tryOpenFileStream(nn::fs::FileStream* stream, const sead::SafeString& drive, const sead::SafeString& path, s32 openMode)
{
    sead::WFixedSafeString<256> text;
    const char* pathString = path.cstr();
    text.format(L"%s:/%s", drive.cstr(), pathString);
    const char16* fullPath = text.cstr();
    stream->mFile.mSizeLow = 0;
    stream->mFile.mSizeHigh = 0;
    stream->mFile.mPositionLow = 0;
    stream->mFile.mPositionHigh = 0;
    return stream->mFile.tryOpen(fullPath, openMode);
}
