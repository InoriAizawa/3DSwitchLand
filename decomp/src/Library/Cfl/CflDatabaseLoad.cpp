#include "Library/Cfl/CflDatabaseLoad.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflCreateID.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflHiddenDatabaseWrite.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/HiddenMiiData.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Cfl/ResourcePart.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/CalendarTime.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_003A86B8[];

// The last part of cfl::initialize: makes a new database if there is none and reads what the resource file holds.
void cfl::onInitDatabaseLoaded()
{
    s32 partOffset[1];
    s32 detailResult;
    s32 resourceResult;
    cfl::ResourceInfo* resourceInfo;
    CflResult loadResult = cfl::getResult();
    if (loadResult == cCflResult_NoDatabase || loadResult == cCflResult_FileError) cfl::restoreOldDatabase();
    CflResult restoreResult = cfl::getResult();
    if ((restoreResult == cCflResult_NoDatabase || restoreResult == cCflResult_FileError) && cfl::isDatabaseMounted()) {
        cfl::recreateDatabase(0);
        cfl::waitAsync();
        cfl::getManager()->mResult = cCflResult_Recreated;
    }
    if (!cfl::isInitialized()) {
        resourceInfo = NULL;
    } else {
        resourceInfo = &cfl::getManager()->mResource;
    }
    if (!resourceInfo) {
        detailResult = 0;
        resourceResult = 3;
    } else {
        bool isOnMemory = false;
        cfl::ResourceInfo* resourceInfo2 = (cfl::ResourceInfo*)cfl::isInitialized();
        if (resourceInfo2) {
            resourceInfo2 = (cfl::ResourceInfo*)cfl::isInitialized();
            if (resourceInfo2) resourceInfo2 = &cfl::getManager()->mResource;
            if (resourceInfo2) isOnMemory = resourceInfo2->mIsOnMemory;
        }
        if (!isOnMemory) {
            cfl::mountResource();
            cfl::FileAccessor* sCflResourceFile2 = sCflResourceFile;
            sCflResourceFile2->mIsWrite = false;
            cfl::openFile(sCflResourceFile2, (s32)&cfl::onResourceFileOpened);
            goto L6F;
        }
        s32 data = resourceInfo->mData;
        resourceInfo->mVersion = ((s32)resourceInfo2 & ~0xFF | field<u8>(data, 0x2)) & ~0xFF00 | field<u8>(data, 0x3) << 8 & 0xFF00;
        s32 i = 0;
        do {
            s32 partOffsetData = data + (i << 2);
            field<u8>(partOffset, 0x0) = field<u8>(partOffsetData, 0x4);
            field<u8>(partOffset, 0x1) = field<u8>(partOffsetData, 0x5);
            field<u8>(partOffset, 0x2) = field<u8>(partOffsetData, 0x6);
            field<u8>(partOffset, 0x3) = field<u8>(partOffsetData, 0x7);
            s32 partPosition = field<s32>(partOffset, 0x0);
            s32 partNum = field<u8>(data, partPosition + 0x1) << 8 & 0xFF00 | (field<u8>(data, partPosition) | 0 & ~0xFF) & ~0xFF00;
            cfl::ResourcePart* resourcePart = &resourceInfo->mParts[i];
            i++;
            resourcePart->mNum = partNum;
            s32 partMaxSize = field<u8>(data, partPosition + 0x3) << 8 & 0xFF00 | (0 & ~0xFF | field<u8>(data, partPosition + 0x2)) & ~0xFF00;
            field<u16>(resourcePart, 0x2) = partMaxSize;
            resourcePart->mOffset = partPosition + 4;
        } while (i < 0x14);
        detailResult = 0;
        resourceResult = detailResult;
    }
    cfl::finishAsync((CflResult)resourceResult, detailResult);
L6F:;
    CflResult resourceLoadResult = cfl::getResult();
    if (resourceLoadResult == cCflResult_NoDatabase || resourceLoadResult == (CflResult)5 || resourceLoadResult == cCflResult_FileError) cfl::getManager()->mResult = cCflResult_Success;
    CflResult lastResult = cfl::waitAsync();
    if (lastResult == cCflResult_Success || lastResult == cCflResult_Busy || lastResult == cCflResult_Recreated) return;
    cfl::finalize();
}

void cfl::onDatabaseWritten(cfl::FileAccessor* file)
{
    cfl::Database* sCflDatabase2 = sCflDatabase;
    if (cfl::getResult() == cCflResult_FileError) cfl::getManager()->mResult = (CflResult)5;
    if (cfl::getResult() == cCflResult_Success) sCflDatabase2->mIsSaved = true;
    s32 saveEndCallback = sCflDatabase2->mSaveEndCallback;
    if (sCflDatabase2->mSaveKind != 1) {
        if (saveEndCallback == 0) return;
        ((void (*)(s32, s32))saveEndCallback)((s32)file, file->mDetailResult);
        return;
    }
    file->mState = 0;
    file->mCallback = saveEndCallback;
    file->mPosition = 0;
    file->mBuffer = NULL;
    file->mBufferSize = 0;
    file->unk10 = 0;
    file->mStep = (s32)&cfl::stepCloseFile;
    cfl::stepCloseFile(file);
}

s32 cfl::getDetailResult()
{
    cfl::Manager* sCflManager2 = sCflManager;
    return !sCflManager2 ? sCflLastDetailResult : sCflManager2->mDetailResult;
}

void cfl::onNewFileOpened(cfl::FileAccessor* file)
{
    if (cfl::getResult() == cCflResult_Success) {
        cfl::startDatabaseCrc(file, (s32)&cfl::onNewDatabaseCrcCalculated);
        return;
    }
    s32 recreateEndCallback = sCflDatabase->mRecreateEndCallback;
    if (recreateEndCallback == 0) return;
    ((void (*)(s32, s32))recreateEndCallback)((s32)file, 0);
}

s32 cfl::getDayNum(s32 month)
{
    return (u32)(month - 1) <= 0xB ? data_003A86B8[month] : 0;
}

s32 cfl::openFsFile(cfl::FileAccessor* file)
{
    s32 widePath[131];
    s32 openMode = !file->mIsWrite ? 1 : 3;
    s32 pathLength = mbstowcs(NULL, &file->mPath[0], 0) + 1;
    if ((u32)pathLength > 0x106) pathLength = 0x106;
    mbstowcs((const char16*)widePath, &file->mPath[0], pathLength);
    file->mFile.mSizeLow = 0;
    file->mFile.mSizeHigh = 0;
    file->mFile.mPositionLow = 0;
    file->mFile.mPositionHigh = 0;
    s32 openResult = file->mFile.tryOpen((const char16*)widePath, openMode);
    file->mFileResult = openResult;
    file->mIsOpen = false;
    if ((openResult >> 0x1F) + 1 == 0) {
        if ((s32)((u32)(openResult & 0x3FC00) >> 0xA) == 0x11) {
        }
        file->mResult = cCflResult_FileError;
        file->mDetailResult = -2;
    } else {
        file->mIsOpen = true;
        file->mResult = cCflResult_Success;
        file->mDetailResult = 0;
    }
    return file->mResult;
}

s32 cfl::readFsFile(cfl::FileAccessor* file, void* buffer, s32 size, s32 unused)
{
    s32 readSize;
    s32 readSize2;
    readSize = unused;
    s32 readResult = file->mFile.tryRead(&readSize, buffer, size);
    file->mFileResult = readResult;
    if ((readResult >> 0x1F) + 1 != 0) {
        file->mResult = cCflResult_Success;
        readSize2 = readSize;
    } else {
        file->mResult = cCflResult_FileError;
        readSize2 = -0x80;
    }
    file->mDetailResult = readSize2;
    return file->mResult;
}

s32 cfl::seekFsFile(cfl::FileAccessor* file, s32 position)
{
    s32 seekResult = file->mFile.trySetPosition(position, position, position >> 0x1F);
    file->mFileResult = seekResult;
    if ((seekResult >> 0x1F) + 1 != 0) {
        file->mResult = cCflResult_Success;
        file->mDetailResult = position;
    } else {
        file->mResult = cCflResult_FileError;
        file->mDetailResult = -0x80;
    }
    return file->mResult;
}

s32 cfl::openMemoryFile(cfl::MemoryFileAccessor* file)
{
    file->mIsOpen = true;
    file->mResult = cCflResult_Success;
    file->mDetailResult = 0;
    return 0;
}

s32 cfl::readMemoryFile(cfl::MemoryFileAccessor* file, void* buffer, s32 size)
{
    s32 memoryPosition = file->mMemoryPosition;
    s32 memorySize = file->mMemorySize;
    s32 readEnd = memoryPosition + size;
    if ((u32)readEnd > (u32)memorySize) size = memorySize - memoryPosition;
    s32 readSize = size;
    if (readSize != 0) memcpy(buffer, &sCflMemoryFile[memoryPosition], readSize);
    file->mResult = cCflResult_Success;
    file->mDetailResult = readSize;
    return 0;
}

void cfl::onNewFileClosed(cfl::FileAccessor* file)
{
    CflResult result = cfl::getResult();
    u16* callbackBase = &sCflDatabase->mRecentData[83].mName[1];
    if (result != cCflResult_Success) {
        s32 recreateEndCallback = field<s32>(callbackBase, 0x4DC);
        if (recreateEndCallback != 0) ((void (*)(s32, s32))recreateEndCallback)((s32)file, 0);
    } else {
        s32 recreateCallback = field<s32>(callbackBase, 0x4CC);
        if (cfl::isInitialized()) {
            if (cfl::isInitialized()) {
                cfl::Manager* manager = cfl::getManager();
                if (manager->mIsBusy) return;
            }
            cfl::Database* sCflDatabase2 = sCflDatabase;
            if (sCflDatabase2) {
                sCflDatabase2->mLoadCallback = recreateCallback;
                sCflDatabase2->mLoadEndCallback = (s32)&cfl::callLoadCallback;
                cfl::FileAccessor* sCflDatabaseFile2 = sCflDatabaseFile;
                sCflDatabaseFile2->mIsWrite = false;
                sCflDatabaseFile2->mIsFlush = true;
                cfl::openFile(sCflDatabaseFile2, (s32)&cfl::onDatabaseFileOpened);
                cfl::getResult();
            }
        }
    }
}

// 1000 of the 3000 at a time, each time after the last ones are written.
void cfl::clearNextHiddenMiis(cfl::FileAccessor* file)
{
    s32 blockOffset;
    cfl::HiddenDatabase* sCflHiddenDatabase2 = sCflHiddenDatabase;
    if (cfl::getResult() == cCflResult_Success) {
        s32 clearedIndex = sCflHiddenDatabase2->mClearedIndex;
        if (clearedIndex == -1) {
            sCflHiddenDatabase2->mClearedIndex = 0;
        } else {
            sCflHiddenDatabase2->mClearedIndex = clearedIndex + 0x3E8;
            if (clearedIndex + 0x3E8 >= 0xBB8) {
                blockOffset = -1;
                goto L17;
            }
        }
        blockOffset = sCflHiddenDatabase2->mClearedIndex * 0x54;
    L17:;
        if (blockOffset >= 0) {
            for (s32 i = 0; i < 0x3E8; i++) {
                __aeabi_memclr((u8*)sCflHiddenDatabase2->mEmptyBlock + i * 84, 0x54);
            }
            cfl::writeFileAsync(file, sCflHiddenDatabase2->mEmptyBlock, 0x14820, blockOffset + 0xE4C0, true, (s32)&cfl::clearNextHiddenMiis);
            return;
        }
        bool isLoaded = false;
        if (cfl::isInitialized()) isLoaded = sCflHiddenDatabase->mIsLoaded;
        if (isLoaded) __aeabi_memclr(sCflHiddenDatabase2->mData, 0x3D860);
    }
    cfl::deallocate(sCflHiddenDatabase2->mEmptyBlock);
    sCflHiddenDatabase2->mEmptyBlock = NULL;
    file->mCallback = (s32)&cfl::onNewFileClosed;
    file->mState = 0;
    file->mPosition = 0;
    file->mBuffer = NULL;
    file->mBufferSize = 0;
    file->unk10 = 0;
    file->mStep = (s32)&cfl::stepCloseFile;
    cfl::stepCloseFile(file);
}

s32 cfl::seekMemoryFile(cfl::MemoryFileAccessor* file, s32 position)
{
    file->mMemoryPosition = position;
    file->mResult = cCflResult_Success;
    file->mDetailResult = position;
    return 0;
}

void cfl::onHiddenFileOpened(cfl::FileAccessor* file)
{
    cfl::HiddenDatabase* sCflHiddenDatabase2 = sCflHiddenDatabase;
    CflResult openResult = cfl::getResult();
    if (openResult == cCflResult_Success) {
        cfl::HiddenMiiData* data = sCflHiddenDatabase2->mData;
        if (cfl::isInitialized()) {
            cfl::getManager()->mIsBusy = true;
            cfl::getManager()->mResult = cCflResult_Busy;
        }
        file->mState = 0;
        file->mCallback = (s32)&cfl::onHiddenDatabaseRead;
        file->mPosition = 0xE4C0;
        file->mBufferSize = 0x3D860;
        file->mBuffer = data;
        file->unk10 = 0;
        file->mStep = (s32)&cfl::stepReadFile;
        cfl::stepReadFile(file);
        return;
    }
    if (openResult == cCflResult_FileError) {
        s32 detailResult = cfl::getDetailResult();
        if (detailResult != -2) {
            cfl::suspend(1);
            cfl::getManager()->mIsBusy = false;
            cfl::Manager* manager = cfl::getManager();
            CflResult result = manager->mResult;
            if (result == cCflResult_Success || result == cCflResult_Busy) {
                cfl::getManager()->mResult = cCflResult_NoDatabase;
                cfl::getManager()->mDetailResult = detailResult;
            }
        } else {
            cfl::getManager()->mResult = cCflResult_Success;
            sCflHiddenDatabase2->mIsLoaded = true;
        }
    }
}

void cfl::onHiddenDatabaseRead(cfl::FileAccessor* file)
{
    cfl::HiddenDatabase* sCflHiddenDatabase2 = sCflHiddenDatabase;
    CflResult readResult = cfl::getResult();
    if (readResult != cCflResult_Success && (readResult == cCflResult_NoDatabase || readResult == cCflResult_FileError)) {
        __aeabi_memclr(sCflHiddenDatabase2->mData, 0x3D860);
        cfl::suspend(1);
    }
    sCflHiddenDatabase2->mIsLoaded = true;
    file->mState = 0;
    file->mCallback = 0;
    file->mPosition = 0;
    file->mBuffer = NULL;
    file->mBufferSize = 0;
    file->unk10 = 0;
    file->mStep = (s32)&cfl::stepCloseFile;
    cfl::stepCloseFile(file);
}

s32 cfl::closeFsFile(cfl::FileAccessor* file)
{
    bool isOpen = file->mIsOpen;
    if (isOpen) {
        s32 file2 = file->mFile.mFile;
        if ((file2 & ~1) != 0) {
            nn::fs::closeFile((void*)(file2 & ~1));
            file->mFile.mFile = 0;
        }
        file->mIsOpen = false;
    }
    file->mResult = cCflResult_Success;
    file->mDetailResult = 0;
    return 0;
}

void cfl::getCurrentTime(s32* year, s32* month, s32* day, s32* hour, s32* minute, s32* second)
{
    nn::fnd::DateTimeParameters dateTimeParameters;
    nn::fnd::DateTime now;
    nn::fnd::DateTime::getNow(&now);
    nn::fnd::DateTime::getParameters(&dateTimeParameters, &now);
    *year = dateTimeParameters.mYear;
    *month = dateTimeParameters.mMonth;
    *day = dateTimeParameters.mDay;
    *hour = dateTimeParameters.mHour;
    *minute = dateTimeParameters.mMinute;
    *second = dateTimeParameters.mSecond;
}
