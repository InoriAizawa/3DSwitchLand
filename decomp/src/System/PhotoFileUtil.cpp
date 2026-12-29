#include "System/PhotoFileUtil.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/DirectoryBase.hpp"
#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/FsFindArchive.hpp"
#include "Library/Nn/JpegMpEntry.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/RomFsArchiveBase.hpp"
#include "Library/Nw/CmdCache.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDatabaseLoad.hpp"
#include "System/PhotoDirectoryFlags.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoDirectoryReader.hpp"
#include "System/PhotoEncoderSet.hpp"
#include "System/PhotoError.hpp"
#include "System/PhotoFaceList.hpp"
#include "System/PhotoJpegEncoder.hpp"
#include "System/PhotoJpegReader.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoPath.hpp"
#include "System/PhotoTime.hpp"
#include "System/PhotoWriteParamSave.hpp"
#include "Types.hpp"

extern const char16* sPhotoSdmcPrefix;
extern const char16* sSdmcPrefix;
extern bool sIsPhotoTwlRootLengthKnown;
extern bool sIsPhotoInternalRootLengthKnown;
extern bool sIsPhotoSdmcRootLengthKnown;
extern bool sIsPhotoPrivateDirectoryPathMade;
extern s32 sPhotoTwlRootLength;
extern s32 sPhotoInternalRootLength;
extern s32 sPhotoSdmcRootLength;
extern char16 sPhotoPrivateDirectoryPathInternal[46];

// Paths of the library's own archive become ones that players know: "sdmc:".
s32 rp::copyPhotoPathSdmc(const char16* outPath, s32 maxLength, const char16* path)
{
    if (wcsncmp(sSdmcPrefix, path, 7) == 0 || wcsncmp(path, sPhotoSdmcPrefix, 7) != 0) {
        wcscpy(outPath, path);
        return al::getStringLength(outPath);
    }
    wcscpy(outPath, sSdmcPrefix);
    s32 v7 = al::getStringLength(&path[7]);
    wcscpy(&outPath[7], &path[7]);
    return v7 + 7;
}

s32 rp::getPhotoTwlRootLength()
{
    if (!sIsPhotoTwlRootLengthKnown) {
        if (!sIsPhotoTwlRootPathMade) {
            wcscpy(&sPhotoTwlRootPath[0], sPhotoTwlArchiveName16);
            wcscat(&sPhotoTwlRootPath[0], L":/");
            sIsPhotoTwlRootPathMade = true;
        }
        sPhotoTwlRootLength = al::getStringLength(&sPhotoTwlRootPath[0]);
        sIsPhotoTwlRootLengthKnown = true;
    }
    return sPhotoTwlRootLength;
}

bool rp::parsePhotoFileNumber(const char16* name, s32* outNumber)
{
    char16 name2 = *name;
    s32 v = (u32)(name2 - 0x30) > 9 && (u32)(name2 - 0x41) > 0x19 && (u32)(name2 - 0x61) > 0x19 && name2 != 0x5F ? 0 : 1;
    if (v != 0) {
        char16 name3 = name[1];
        s32 v2 = (u32)(name3 - 0x30) > 9 && (u32)(name3 - 0x41) > 0x19 && (u32)(name3 - 0x61) > 0x19 && name3 != 0x5F ? 0 : 1;
        if (v2 != 0) {
            char16 name4 = name[2];
            s32 v3 = (u32)(name4 - 0x30) > 9 && (u32)(name4 - 0x41) > 0x19 && (u32)(name4 - 0x61) > 0x19 && name4 != 0x5F ? 0 : 1;
            if (v3 != 0) {
                char16 name5 = name[3];
                s32 v4 = (u32)(name5 - 0x30) > 9 && (u32)(name5 - 0x41) > 0x19 && (u32)(name5 - 0x61) > 0x19 && name5 != 0x5F ? 0 : 1;
                if (v4 != 0) {
                    s32 number = rp::parsePhotoFileName(name);
                    if ((u32)(number - 1) < 0x270F) {
                        if (outNumber) *outNumber = number;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// mIsOwn has the numbers whose directory ends the way the console names it: NIN03, or NIN02 for the Nintendo DSi software.
void rp::collectPhotoDirectories(PhotoDirectoryFlags* outFlags, s32 archiveType, bool isTwl)
{
    s32 directoryNumber;
    s32 photoDirectoryReader[9];
    s32 rootPath[11];
    rp::makePhotoRootPath((const char16*)rootPath, 0x15, archiveType, isTwl);
    PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
    directoryNumber = 0x3E8;
    ((PhotoDirectoryReader*)photoDirectoryReader)->open(photoAllocator, archiveType, (const char16*)rootPath, directoryNumber);
    if (((PhotoDirectoryReader*)photoDirectoryReader)->mIsOpened) {
        const char16* ownSuffix = (const char16*)field<s32>(archiveType == 0 && isTwl ? (void*)&sPhotoDirectorySuffixTwl : (void*)&sPhotoDirectorySuffix, 0x0);
        for (;;) {
            bool v4 = ((PhotoDirectoryReader*)photoDirectoryReader)->readNext();
            if (!v4) break;
            bool v7 = ((PhotoDirectoryReader*)photoDirectoryReader)->isDirectory();
            if (v7) {
                const char16* entryName = ((PhotoDirectoryReader*)photoDirectoryReader)->getEntryName();
                s32 nameLength = al::getStringLength(entryName);
                if (nameLength == 8 && rp::parsePhotoDirectoryNumber(entryName, &directoryNumber)) {
                    s32 suffixOrder = wcscmp(&entryName[3], ownSuffix);
                    s32 directoryNumber2 = directoryNumber;
                    s32 isOwn = 1 >= (u32)suffixOrder ? 1 - suffixOrder : 0;
                    s32 v14 = (s32)(directoryNumber2 + ((u32)(directoryNumber2 - 0x64 >> 0x1F) >> 0x1D)) - 0x64;
                    s32 isUsed = outFlags->mIsUsed[(v14 >> 3)] & lsl(1, directoryNumber2 - (v14 & ~7) - 0x64);
                    if (isUsed != 0) isUsed = 1;
                    if (isUsed == 0) {
                        outFlags->mIsUsed[(v14 >> 3)] = outFlags->mIsUsed[(v14 >> 3)] | lsl(1, directoryNumber2 - (v14 & ~7) - 0x64);
                        s32 directoryIndex = directoryNumber - 0x64;
                        if (isOwn == 0) {
                            s32 v17 = directoryIndex + ((u32)(directoryIndex >> 0x1F) >> 0x1D);
                            u8* p2 = &outFlags->mIsUsed[(v17 >> 3)];
                            p2[113] = p2[113] & ~lsl(1, directoryIndex - (v17 & ~7));
                        } else {
                            s32 v18 = directoryIndex + ((u32)(directoryIndex >> 0x1F) >> 0x1D);
                            u8* p3 = &outFlags->mIsUsed[(v18 >> 3)];
                            p3[113] = p3[113] | lsl(1, directoryIndex - (v18 & ~7));
                        }
                    } else if (isOwn != 0) {
                        u8* p4 = &outFlags->mIsUsed[(v14 >> 3)];
                        p4[113] = p4[113] | lsl(1, directoryNumber2 - (v14 & ~7) - 0x64);
                    }
                }
            }
        }
    }
    ((PhotoDirectoryReader*)photoDirectoryReader)->close();
}

void PhotoTime::toDateTime(nn::fnd::DateTime* outDateTime, PhotoTime* time)
{
    s32 second;
    s32 minute;
    s32 hour;
    s32 day;
    s32 month;
    s32 year;
    time->get(&year, &month, &day, &hour, &minute, &second);
    outDateTime->setDate(year, month, day, hour, minute, second, 0);
}

bool PhotoTime::isOutOfRange()
{
    s64 seconds = (s64)((u64)(u32)mSecondsHigh << 32 | mSecondsLow);
    PhotoTime min;
    PhotoTime::getMin(&min);
    if (seconds < (s64)((u64)(u32)min.mSecondsHigh << 32 | min.mSecondsLow)) return true;
    PhotoTime max;
    PhotoTime::getMax(&max);
    seconds = (s64)((u64)(u32)mSecondsHigh << 32 | mSecondsLow);
    return seconds > (s64)((u64)(u32)max.mSecondsHigh << 32 | max.mSecondsLow);
}

void* PhotoJpegReader::getMakerNote()
{
    s32 b48[16];
    void* userData = (void*)readMakerNote((u8*)b48);
    if (userData) userData = mDecoder->getUserData(1);
    return userData;
}

s32 rp::getPhotoSdmcRootLength()
{
    if (!sIsPhotoSdmcRootLengthKnown) {
        if (!sIsPhotoSdmcRootPathMade) {
            wcscpy(&sPhotoSdmcRootPath[0], sPhotoSdmcArchiveName16);
            wcscat(&sPhotoSdmcRootPath[0], L":/");
            sIsPhotoSdmcRootPathMade = true;
        }
        sPhotoSdmcRootLength = al::getStringLength(&sPhotoSdmcRootPath[0]);
        sIsPhotoSdmcRootLengthKnown = true;
    }
    return sPhotoSdmcRootLength;
}

s32 rp::getPhotoInternalRootLength()
{
    if (!sIsPhotoInternalRootLengthKnown) {
        if (!sIsPhotoInternalRootPathMade) {
            wcscpy(&sPhotoInternalRootPath[0], sPhotoInternalArchiveName);
            wcscat(&sPhotoInternalRootPath[0], L":/");
            sIsPhotoInternalRootPathMade = true;
        }
        sPhotoInternalRootLength = al::getStringLength(&sPhotoInternalRootPath[0]);
        sIsPhotoInternalRootLengthKnown = true;
    }
    return sPhotoInternalRootLength;
}

void PhotoDirectoryNumberArray::reallocate(s32 num)
{
    s32* newEnd;
    s32 growNum = mGrowNum;
    s32 minCapacity = mMinCapacity;
    s32 capacity = growNum + num;
    if ((u32)growNum < (u32)minCapacity && (u32)minCapacity > (u32)capacity) capacity = minCapacity;
    if (mCapacity == capacity) {
        newEnd = &mBegin[num];
    } else {
        s32 newBegin = 0;
        s32 copyNum = newBegin;
        if (capacity != 0) {
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            newBegin = vcall<s32>(allocator, 0x0, capacity << 2, 32);
            s32* begin = mBegin;
            s32 oldNum = (s32)((u8*)mEnd + -(s32)begin) >> 2;
            copyNum = (u32)oldNum > (u32)num ? num : oldNum;
            if (copyNum != 0) {
                s32 v6 = newBegin - 4;
                s32* p2 = &begin[-1];
                if ((copyNum & 1) != 0) {
                    s32 p22 = p2[1];
                    p2 = &p2[1];
                    field<s32>(v6, 0x4) = p22;
                    v6 += 4;
                }
                s32 p23 = p2[1];
                s32 v7 = (u32)copyNum >> 1;
                if (v7 != 0) {
                    do {
                        s32 p24 = p2[2];
                        p2 = &p2[2];
                        field<s32>(v6, 0x4) = p23;
                        p23 = p2[1];
                        v7--;
                        field<s32>(v6, 0x8) = p24;
                        v6 += 8;
                    } while (v7 != 0);
                }
            }
        }
        s32* begin2 = mBegin;
        if (begin2) {
            s32 v8 = (s32)((u8*)mEnd + -(s32)begin2);
            for (s32 i = 0; (u32)i < (u32)(v8 >> 2); i++) {
            }
            PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)begin2);
            mEnd = NULL;
            mBegin = NULL;
            mCapacity = 0;
        }
        mBegin = (s32*)newBegin;
        newEnd = (s32*)(newBegin + (copyNum << 2));
        mCapacity = capacity;
    }
    mEnd = newEnd;
}

const char16* rp::getPhotoPrivateDirectoryPath(s32 archiveType)
{
    if (!sIsPhotoPrivateDirectoryPathMade) {
        if (!sIsPhotoInternalRootPathMade) {
            wcscpy(&sPhotoInternalRootPath[0], sPhotoInternalArchiveName);
            wcscat(&sPhotoInternalRootPath[0], L":/");
            sIsPhotoInternalRootPathMade = true;
        }
        wcscpy(&sPhotoPrivateDirectoryPathInternal[0], &sPhotoInternalRootPath[0]);
        s32 v4 = rp::getPhotoInternalRootLength();
        wcscpy(&sPhotoPrivateDirectoryPathInternal[v4], sPhotoPrivateDirectoryInternal);
        if (!sIsPhotoSdmcRootPathMade) {
            wcscpy(&sPhotoSdmcRootPath[0], sPhotoSdmcArchiveName16);
            wcscat(&sPhotoSdmcRootPath[0], L":/");
            sIsPhotoSdmcRootPathMade = true;
        }
        wcscpy(&sPhotoPrivateDirectoryPathSdmc[0], &sPhotoSdmcRootPath[0]);
        s32 v10 = rp::getPhotoSdmcRootLength();
        wcscpy(&sPhotoPrivateDirectoryPathSdmc[v10], sPhotoPrivateDirectorySdmc);
        sIsPhotoPrivateDirectoryPathMade = true;
    }
    if (archiveType == 0) return &sPhotoPrivateDirectoryPathInternal[0];
    return archiveType == 1 ? &sPhotoPrivateDirectoryPathSdmc[0] : L"";
}

PhotoError rp::deletePhotoDirectory(s32 archiveType, const char16* path)
{
    s32 photoDirectoryReader[9];
    PhotoError error = cPhotoError_None;
    ((PhotoDirectoryReader*)photoDirectoryReader)->open(rp::getPhotoAllocator(), archiveType, path, 0x3E8);
    if (((PhotoDirectoryReader*)photoDirectoryReader)->mIsOpened) {
        while (error == cPhotoError_None && ((PhotoDirectoryReader*)photoDirectoryReader)->readNext()) {
            const char16* entryName_ = ((PhotoDirectoryReader*)photoDirectoryReader)->getEntryName();
            s32 pathLength = al::getStringLength(path);
            s32 v14 = pathLength + al::getStringLength(L"/");
            s32 entryPathLength = v14 + al::getStringLength(entryName_);
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            const char16* entryPath = (const char16*)vcall<s32>(allocator, 0x0, (entryPathLength << 1) + 2, 4);
            wcscpy(entryPath, path);
            wcscat(entryPath, L"/");
            wcscat(entryPath, entryName_);
            bool isFile = ((PhotoDirectoryReader*)photoDirectoryReader)->isFile();
            if (!isFile) {
                bool isDirectory = ((PhotoDirectoryReader*)photoDirectoryReader)->isDirectory();
                if (isDirectory) error = rp::deletePhotoDirectory(archiveType, entryPath);
            } else {
                nn::fs::checkInitialized();
                s32 fileResult = nn::fs::deleteFile(entryPath);
                if ((fileResult & (s32)0x80000000) < 0) {
                    if (archiveType == 0) rp::handlePhotoResult(fileResult);
                    s32 fileResultModule = (u32)(fileResult & 0x3FC00) >> 0xA;
                    if (fileResultModule == 0x11 && (fileResult & 0x3FF) >= 0x104 && (fileResult & 0x3FF) < 0x118) {
                        error = cPhotoError_WriteProtected;
                        goto L72;
                    }
                    if (fileResultModule == 0x11 && (fileResult & 0x3FF) >= 0x82 && (fileResult & 0x3FF) <= 0xB3) {
                        error = cPhotoError_NoCard;
                        goto L72;
                    }
                    if (fileResultModule != 0x11 || (fileResult & 0x3FF) < 0x64 || (fileResult & 0x3FF) > 0xB3) {
                        error = cPhotoError_Failure;
                        goto L72;
                    }
                }
                error = cPhotoError_None;
            }
        L72:;
            PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)entryPath);
        }
    }
    ((PhotoDirectoryReader*)photoDirectoryReader)->close();
    if (error == cPhotoError_None) {
        nn::fs::checkInitialized();
        s32 directoryResult = nn::fs::deleteDirectory(path);
        if ((directoryResult & (s32)0x80000000) < 0) {
            if (archiveType == 0) rp::handlePhotoResult(directoryResult);
            s32 directoryResultModule = (u32)(directoryResult & 0x3FC00) >> 0xA;
            error = (PhotoError)(directoryResultModule == 0x11 && (directoryResult & 0x3FF) >= 0x104 && (directoryResult & 0x3FF) < 0x118 ? 9 : (directoryResultModule == 0x11 && (directoryResult & 0x3FF) >= 0x82 && (directoryResult & 0x3FF) <= 0xB3 ? 8 : 5));
        }
    }
    return error;
}

s32 nn::fs::deleteDirectory(const char16* path)
{
    s32 pathParam[3];
    char16 p3;
    const char16* pathInArchive = path;
    void* archive = nn::fs::findArchive(path);
    if (!archive) return (s32)(s32)0xC8804465;
    do {
        p3 = *pathInArchive;
        pathInArchive = &pathInArchive[1];
    } while (p3 != 0x3A);
    field<s32>(pathParam, 0x0) = 4;
    field<s32>(pathParam, 0x4) = (s32)pathInArchive;
    field<s32>(pathParam, 0x8) = (al::getStringLength(pathInArchive) + 1) * 2;
    return vcall<s32>(archive, 0x10, (s32)pathParam);
}

bool rp::isExistPhotoDirectory(s32 archiveType, const char16* path)
{
    nn::fs::DirectoryBase directoryBase;
    directoryBase.mDirectory = 0;
    s32 openResult = directoryBase.tryOpen(path);
    if ((openResult >> 0x1F) + 1 == 0) {
        if (archiveType == 0) rp::handlePhotoResult(openResult);
    } else {
        nn::fs::closeDirectory((void*)directoryBase.mDirectory);
        directoryBase.mDirectory = 0;
    }
    nn::fs::closeDirectory((void*)directoryBase.mDirectory);
    return (openResult >> 0x1F) + 1;
}

const char16* wcscat(const char16* dst, const char16* src)
{
    char16 src2;
    const char16* p = dst;
    while (*dst != 0) {
        dst = &dst[1];
    }
    do {
        src2 = *src;
        src = &src[1];
        *((char16*)dst) = src2;
        dst = &dst[1];
    } while (src2 != 0);
    return p;
}

s32 wcsncmp(const char16* a, const char16* b, u32 num)
{
    char16 a3;
    for (;;) {
        if ((s32)num == 0) return 0;
        a3 = *a;
        if (a3 == 0 || a3 != *b) break;
        num = (s32)num - 1;
        a = &a[1];
        b = &b[1];
    }
    return (u16)a3 - *b;
}

PhotoDirectoryReader* PhotoDirectoryReader::open(PhotoAllocator* allocator, s32 archiveType, const char16* path, s32 maxReadNum)
{
    mIsOpened = false;
    mDirectory.mDirectory = 0;
    field<s32>(this, 0x8) = (s32)data_003D7E50;
    mEntries = NULL;
    mEntryNum = 0;
    mEntryIndex = 0;
    mAllocator = allocator;
    mReadNum = 0;
    mMaxReadNum = maxReadNum;
    mArchiveType = archiveType;
    nn::fnd::IAllocator* allocator2 = allocator->mAllocator;
    s32 entries = vcall<s32>(allocator2, 0x0, 0x8A00, 4);
    if (entries != 0) {
        for (s32 i = 0; (u32)i < 64; i++) {
        }
    }
    mEntries = (nn::fs::DirectoryEntry*)entries;
    s32 openResult = mDirectory.tryOpen(path);
    s32 isOpened = (openResult >> 0x1F) + 1;
    if (isOpened == 0) {
        mIsOpened = isOpened;
        if (archiveType != 0) return this;
    } else {
        mIsOpened = isOpened;
        if (isOpened != 0) return this;
    }
    rp::handlePhotoResult(openResult);
    return this;
}

void PhotoFileNumberArray::reallocate(s32 num)
{
    u32* newEnd;
    s32 v = num;
    s32 growNum = mGrowNum;
    s32 minCapacity = mMinCapacity;
    s32 capacity = growNum + v;
    if ((u32)growNum < (u32)minCapacity && (u32)minCapacity > (u32)capacity) capacity = minCapacity;
    if (mCapacity == capacity) {
        newEnd = &mBegin[v];
    } else {
        s32 newBegin = 0;
        s32 copyNum = newBegin;
        if (capacity != 0) {
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            newBegin = vcall<s32>(allocator, 0x0, capacity << 2, 32);
            s32 oldNum = (s32)((u8*)mEnd + -(s32)mBegin) >> 2;
            s32 v7 = v;
            if ((u32)oldNum <= (u32)v7) v = oldNum;
            copyNum = v;
            if (copyNum != 0) {
                s32 v8 = newBegin;
                s32 i = 0;
                s32 v9 = copyNum;
                do {
                    s32 v10 = v8;
                    v9--;
                    u32 begin = mBegin[i];
                    v8 += 4;
                    i++;
                    field<s32>(v10, 0x0) = begin;
                } while (v9 != 0);
            }
        }
        u32* begin2 = mBegin;
        if (begin2) {
            s32 v11 = (s32)((u8*)mEnd + -(s32)begin2);
            for (s32 j = 0; (u32)j < (u32)(v11 >> 2); j++) {
            }
            PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)begin2);
            mEnd = NULL;
            mBegin = NULL;
            mCapacity = 0;
        }
        mBegin = (u32*)newBegin;
        newEnd = (u32*)(newBegin + (copyNum << 2));
        mCapacity = capacity;
    }
    mEnd = newEnd;
}

// Makes the 640x480 JPEG that the Nintendo DSi software can show.
bool rp::createPhotoTwl(void** outData, u32* outSize, void* data, u32 dataSize, PhotoTime* takenTime)
{
    nn::fnd::DateTime dateTime;
    PhotoTime photoTime;
    s32 encoder[38];
    s32 reader[26];
    *outData = NULL;
    *outSize = 0;
    new (reader) PhotoJpegReader(data, dataSize);
    if (((PhotoJpegReader*)reader)->decode(cJpegPixelFormat_Yuyv422) && ((PhotoJpegReader*)reader)->getOriginalWidth() == 0x280 && ((PhotoJpegReader*)reader)->getOriginalHeight() == 0x1E0) {
        s32 height_ = ((PhotoJpegReader*)reader)->getHeight();
        s32 width = ((PhotoJpegReader*)reader)->getWidth();
        new (encoder) PhotoJpegEncoder((void*)field<s32>(reader, 0x54), cJpegPixelFormat_Yuyv422, width, height_);
        if (!((PhotoJpegReader*)reader)->getMakerNote()) {
            field<s32>(encoder, 0x3C) = 1;
            if (!sIsPhotoTransferableIdKnown) {
                sPhotoTransferableId = nn::cfg::getTransferableId(0x204);
                sIsPhotoTransferableIdKnown = true;
            }
            ((PhotoEncoder*)encoder)->setParam(0, sPhotoTransferableId);
            func_002FACA8((PhotoJpegEncoder*)encoder, 0);
            ((PhotoEncoder*)encoder)->setUniqueId(0x204);
        } else {
            ((PhotoJpegEncoder*)encoder)->setMakerNote(((PhotoJpegReader*)reader)->getMakerNote());
        }
        photoTime = *takenTime;
        if (photoTime.isOutOfRange()) photoTime.setNowByDateTime();
        ((PhotoEncoder*)encoder)->setMakerNoteTime(&photoTime);
        if (((PhotoJpegReader*)reader)->getUserData() && ((PhotoJpegReader*)reader)->getUserDataSize() != 0) {
            s32 v15 = ((PhotoJpegReader*)reader)->getUserDataSize();
            ((PhotoEncoder*)encoder)->setFirstUserData(((PhotoJpegReader*)reader)->getUserData(), v15);
        }
        field<s32>(encoder, 0x30) = (s32)((PhotoJpegReader*)reader)->getSoftware();
        field<s32>(&dateTime, 0x0) = 0;
        field<s32>(&dateTime, 0x4) = 0;
        if (!((PhotoJpegReader*)reader)->getDateTime(&dateTime)) PhotoTime::toDateTime(&dateTime, takenTime);
        copy<2>((void*)((s32)encoder + 32), &dateTime);
        if (((PhotoJpegEncoder*)encoder)->encode(true)) {
            *outSize = field<s32>(encoder, 0x94);
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            void* buffer = (void*)vcall<s32>(allocator, 0x0, *outSize, 4);
            *outData = buffer;
            memcpy(buffer, (void*)field<s32>(encoder, 0x8C), *outSize);
            (((PhotoJpegEncoder*)(PhotoJpegEncoder*)encoder))->PhotoJpegEncoder::~PhotoJpegEncoder();
            (((PhotoJpegReader*)(PhotoJpegReader*)reader))->PhotoJpegReader::~PhotoJpegReader();
            return true;
        }
        (((PhotoJpegEncoder*)(PhotoJpegEncoder*)encoder))->PhotoJpegEncoder::~PhotoJpegEncoder();
    }
    (((PhotoJpegReader*)(PhotoJpegReader*)reader))->PhotoJpegReader::~PhotoJpegReader();
    return false;
}

void PhotoInfo::copyForDirectory(PhotoInfo* photoInfo, bool isTwl)
{
    DcfNumber dcfNumber;
    memcpy(this, photoInfo, 0x50);
    if (!isTwl) {
        setDirectoryNumber((u16)getNumber() + 0x64);
        return;
    }
    field<s32>(&dcfNumber, 0x0) = getNumber();
    setDirectory(&dcfNumber, isTwl);
}

void PhotoInfo::setDirectoryNumber(s32 number)
{
    s32 b10[1];
    rp::formatPhotoString((const char*)b10, "%03d", number);
    mDirectoryName[0] = field<u8>(b10, 0x0);
    mDirectoryName[1] = field<u8>(b10, 0x1);
    mDirectoryName[2] = field<u8>(b10, 0x2);
}

PhotoError rp::deletePhoto(s32 archiveType, PhotoInfo* photoInfo, bool isDeleteEmptyDirectory)
{
    return rp::deletePhoto(archiveType, photoInfo, false, isDeleteEmptyDirectory);
}

// A file with both eyes (MPO) on the SD card has a JPEG next to it, which goes too.
PhotoError rp::deletePhoto(s32 archiveType, PhotoInfo* photoInfo, bool isTwl, bool isDeleteEmptyDirectory)
{
    DcfNumber dcfNumber;
    s32 jpegPath[22];
    s32 b84[24];
    s32 error = 1;
    if (photoInfo->getFileType() != 1 && photoInfo->getFileType() != 3) {
        if (photoInfo->getFileType() != 2) return (PhotoError)error;
        s32 rootLength = rp::makePhotoRootPath((const char16*)((s32)b84 + 8), 0x2C, archiveType, isTwl);
        wcscpy((const char16*)((s32)b84 + (rootLength << 1) + 8), L"/");
        s32 directoryEnd = rootLength + photoInfo->copyDirectoryName((const char16*)((s32)b84 + (rootLength + 1) * 2 + 8)) + 1;
        wcscpy((const char16*)((s32)b84 + (directoryEnd << 1) + 8), L"/");
        const char16* fileName = (const char16*)((s32)b84 + (directoryEnd + 1) * 2 + 8);
        s32 fileNameLength = photoInfo->copyFileName(fileName);
        ((char16*)fileName)[fileNameLength] = 0x2E;
        photoInfo->copyExtension(&fileName[fileNameLength + 1]);
        error = rp::deletePhotoFile(archiveType, (const char16*)((s32)b84 + 8));
        if (archiveType == 1) {
            memcpy((void*)((s32)b84 + 16), photoInfo, 0x50);
            if (!isTwl) {
                ((PhotoInfo*)((s32)b84 + 16))->setDirectoryNumber((u16)((PhotoInfo*)((s32)b84 + 16))->getNumber() + 0x64);
            } else {
                field<s32>(&dcfNumber, 0x0) = ((PhotoInfo*)((s32)b84 + 16))->getNumber();
                ((PhotoInfo*)((s32)b84 + 16))->setDirectory(&dcfNumber, isTwl);
            }
            ((PhotoInfo*)((s32)b84 + 16))->setExtensionByType(1);
            s32 jpegRootLength = rp::makePhotoRootPath((const char16*)jpegPath, 0x2C, archiveType, isTwl);
            wcscpy((const char16*)((s32)jpegPath + (jpegRootLength << 1)), L"/");
            s32 jpegDirectoryEnd = jpegRootLength + ((PhotoInfo*)((s32)b84 + 16))->copyDirectoryName((const char16*)((s32)jpegPath + (jpegRootLength + 1) * 2)) + 1;
            wcscpy((const char16*)((s32)jpegPath + (jpegDirectoryEnd << 1)), L"/");
            const char16* jpegFileName = (const char16*)((s32)jpegPath + (jpegDirectoryEnd + 1) * 2);
            s32 jpegFileNameLength = ((PhotoInfo*)((s32)b84 + 16))->copyFileName(jpegFileName);
            ((char16*)jpegFileName)[jpegFileNameLength] = 0x2E;
            ((PhotoInfo*)((s32)b84 + 16))->copyExtension(&jpegFileName[jpegFileNameLength + 1]);
            rp::deletePhotoFile(archiveType, (const char16*)jpegPath);
        }
        if (error != 0 || !isDeleteEmptyDirectory) return (PhotoError)error;
        s32 v32 = rp::makePhotoRootPath((const char16*)((s32)b84 + 0x24), 0x1E, archiveType, isTwl);
        wcscpy((const char16*)((s32)b84 + (v32 << 1) + 0x24), L"/");
        photoInfo->copyDirectoryName((const char16*)((s32)b84 + (v32 + 1) * 2 + 0x24));
        s32 isExistEntry = 0;
        ((PhotoDirectoryReader*)b84)->open(rp::getPhotoAllocator(), archiveType, (const char16*)((s32)b84 + 0x24), 0x3E8);
        if (field<u8>(b84, 0x4) != 0 && ((PhotoDirectoryReader*)b84)->readNext()) isExistEntry = 1;
        ((PhotoDirectoryReader*)b84)->close();
        if (isExistEntry == 0) rp::deletePhotoDirectory(archiveType, (const char16*)((s32)b84 + 0x24));
        rp::makePhotoRootPath((const char16*)((s32)b84 + 0x34), 0x15, archiveType, isTwl);
        s32 isExistRootEntry = 0;
        ((PhotoDirectoryReader*)((s32)b84 + 16))->open(rp::getPhotoAllocator(), archiveType, (const char16*)((s32)b84 + 0x34), 0x3E8);
        if (field<u8>(b84, 0x14) != 0 && ((PhotoDirectoryReader*)((s32)b84 + 16))->readNext()) isExistRootEntry = 1;
        ((PhotoDirectoryReader*)((s32)b84 + 16))->close();
        if (isExistRootEntry != 0) return (PhotoError)error;
    } else {
        s32 rootLength2 = rp::makePhotoRootPath((const char16*)((s32)b84 + 8), 0x2C, archiveType, isTwl);
        wcscpy((const char16*)((s32)b84 + (rootLength2 << 1) + 8), L"/");
        s32 directoryEnd2 = rootLength2 + photoInfo->copyDirectoryName((const char16*)((s32)b84 + (rootLength2 + 1) * 2 + 8)) + 1;
        wcscpy((const char16*)((s32)b84 + (directoryEnd2 << 1) + 8), L"/");
        const char16* fileName2 = (const char16*)((s32)b84 + (directoryEnd2 + 1) * 2 + 8);
        s32 fileNameLength2 = photoInfo->copyFileName(fileName2);
        ((char16*)fileName2)[fileNameLength2] = 0x2E;
        photoInfo->copyExtension(&fileName2[fileNameLength2 + 1]);
        error = rp::deletePhotoFile(archiveType, (const char16*)((s32)b84 + 8));
        if (error != 0 || !isDeleteEmptyDirectory) return (PhotoError)error;
        s32 v60 = rp::makePhotoRootPath((const char16*)((s32)b84 + 0x24), 0x1E, archiveType, isTwl);
        wcscpy((const char16*)((s32)b84 + (v60 << 1) + 0x24), L"/");
        photoInfo->copyDirectoryName((const char16*)((s32)b84 + (v60 + 1) * 2 + 0x24));
        s32 isExistEntry2 = 0;
        ((PhotoDirectoryReader*)b84)->open(rp::getPhotoAllocator(), archiveType, (const char16*)((s32)b84 + 0x24), 0x3E8);
        if (field<u8>(b84, 0x4) != 0 && ((PhotoDirectoryReader*)b84)->readNext()) isExistEntry2 = 1;
        ((PhotoDirectoryReader*)b84)->close();
        if (isExistEntry2 == 0) rp::deletePhotoDirectory(archiveType, (const char16*)((s32)b84 + 0x24));
        rp::makePhotoRootPath((const char16*)((s32)b84 + 0x34), 0x15, archiveType, isTwl);
        s32 isExistRootEntry2 = 0;
        ((PhotoDirectoryReader*)((s32)b84 + 16))->open(rp::getPhotoAllocator(), archiveType, (const char16*)((s32)b84 + 0x34), 0x3E8);
        if (field<u8>(b84, 0x14) != 0 && ((PhotoDirectoryReader*)((s32)b84 + 16))->readNext()) isExistRootEntry2 = 1;
        ((PhotoDirectoryReader*)((s32)b84 + 16))->close();
        if (isExistRootEntry2 != 0) return (PhotoError)error;
    }
    rp::deletePhotoDirectory(archiveType, (const char16*)((s32)b84 + 0x34));
    return (PhotoError)error;
}

void PhotoInfo::clear()
{
    __aeabi_memclr(this, 0x50);
    mTakenTime.clear();
    mNoteTime.clear();
}

void PhotoTime::clear()
{
    mSecondsLow = 0;
    mSecondsHigh = 0;
}
