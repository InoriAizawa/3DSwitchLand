#include "System/PhotoDatabase.hpp"

#include "Enemy/PooSpanner.hpp"
#include "Item/CountUpCoin.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/S_003D7C0C.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/JpegError.hpp"
#include "Library/Nn/JpegMpEntry.hpp"
#include "Library/Nn/JpegMpoDecoderTag.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/JpegWriteMcu.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RomFileStream.hpp"
#include "Library/Rail/RailRiderIsReachedStart.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Sead/CalendarTime.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "System/Heap.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoArchiveTwl.hpp"
#include "System/PhotoAttribute.hpp"
#include "System/PhotoCache.hpp"
#include "System/PhotoCreateDirectories.hpp"
#include "System/PhotoDatabaseCreate.hpp"
#include "System/PhotoDatabaseLoad.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoEncoderSet.hpp"
#include "System/PhotoFaceList.hpp"
#include "System/PhotoFileListEntryPath.hpp"
#include "System/PhotoFileUtil.hpp"
#include "System/PhotoFileWriter.hpp"
#include "System/PhotoJpegReader.hpp"
#include "System/PhotoJpegReaderMakerNote.hpp"
#include "System/PhotoKey.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoPath.hpp"
#include "System/PhotoRef.hpp"
#include "System/PhotoTime.hpp"
#include "Types.hpp"
#include "Unsorted/PhotoInfoEntry.hpp"

extern u8 data_003DACD4[];
extern bool sIsPhotoIndexCachePathMade;
extern bool sIsPhotoInfoCachePathMade;
extern const char16* sPhotoIndexCacheName;
extern const char16* sPhotoInfoCacheName;
extern bool sIsPhotoCrcTableMade;
extern char16 sPhotoIndexCachePathTwl[59];
extern char16 sPhotoIndexCachePathSdmc[59];
extern char16 sPhotoInfoCachePathTwl[59];
extern char16 sPhotoInfoCachePathSdmc[59];
extern u16 sPhotoCrcTable[256];

PhotoAllocator* rp::getPhotoFileAllocator()
{
    return (PhotoAllocator*)&sPhotoFileAllocator;
}

s64 rp::getPhotoFileSize(s32 archiveType, const char16* path, bool* outIsSuccess)
{
    nn::fs::FileInputStream fileStream;
    s32 size[3];
    field<s32>(size, 0x0) = 0;
    field<s32>(size, 0x4) = 0;
    fileStream.mFile.mFile = 0;
    fileStream.mFile.mPositionLow = 0;
    fileStream.mFile.mPositionHigh = 0;
    fileStream.mFile.mSizeLow = 0;
    fileStream.mFile.mSizeHigh = 0;
    S_003D7C0C* s_003D7C0C = data_003D7C0C;
    s32 isSuccess = 1;
    field<s32>(&fileStream, 0x0) = (s32)s_003D7C0C;
    field<s32>(&fileStream, field<s32>(s_003D7C0C, -0x30)) = data_003D7C18;
    fileStream.mFile.mSizeLow = 0;
    fileStream.mFile.mSizeHigh = 0;
    fileStream.mFile.mPositionLow = 0;
    fileStream.mFile.mPositionHigh = 0;
    s32 openResult = fileStream.mFile.tryOpen(path, 1);
    s32 result = openResult;
    if ((openResult >> 0x1F) + 1 != 0) {
        result = fileStream.mFile.tryGetSize((s64*)size);
        if ((fileStream.mFile.mFile & ~1) != 0) {
            nn::fs::closeFile((void*)(fileStream.mFile.mFile & ~1));
            fileStream.mFile.mFile = 0;
        }
    }
    s32 failedResult = result;
    if ((result & (s32)0x80000000) < 0) {
        isSuccess = 0;
        field<s32>(size, 0x0) = 0;
        field<s32>(size, 0x4) = 0;
        if (archiveType == 0) rp::handlePhotoResult(failedResult);
    }
    if (outIsSuccess) *outIsSuccess = isSuccess;
    s32 sizeLow = field<s32>(size, 0x0);
    s32 sizeHigh = field<s32>(size, 0x4);
    if ((fileStream.mFile.mFile & ~1) != 0) {
        nn::fs::closeFile((void*)(fileStream.mFile.mFile & ~1));
        fileStream.mFile.mFile = 0;
    }
    return join(sizeLow, sizeHigh);
}

s32 rp::makePhotoPathByNumber(const char16* outPath, s32 maxLength, s32 archiveType, s32 fileType, DcfNumber* number, bool isTwl)
{
    s32 directoryLength = rp::makePhotoDirectoryPath(outPath, maxLength, archiveType, number, isTwl);
    wcscpy(&outPath[directoryLength], L"/");
    const char16* p2 = &outPath[directoryLength + 1];
    s32 v5 = swprintf(p2, maxLength - (directoryLength + 1), L"%ls%04d", sPhotoFileNamePrefix, number->mFileIndex + 1);
    wcscpy(&p2[v5], sPhotoExtensions[fileType]);
    return cPhotoExtensionLengths[fileType] + v5 + directoryLength + 1;
}

// With isTwl unset only the number of the directory changes, its five letters stay.
void PhotoInfo::copyForType(PhotoInfo* outInfo, PhotoInfo* photoInfo, s32 fileType, bool isTwl)
{
    DcfNumber number;
    memcpy(outInfo, photoInfo, 0x50);
    if (!isTwl) {
        outInfo->setDirectoryNumber((u16)outInfo->getNumber() + 0x64);
    } else {
        field<s32>(&number, 0x0) = outInfo->getNumber();
        outInfo->setDirectory(&number, isTwl);
    }
    outInfo->setExtensionByType(fileType);
}

void PhotoInfo::setExtensionByType(s32 fileType)
{
    const char16* extension = sPhotoExtensions[fileType];
    if (*extension == 0x2E) extension = &extension[1];
    rp::copyPhotoNameUpper(&mExtension[0], 4, extension);
}

void PhotoInfo::setFileName(const char16* name)
{
    rp::copyPhotoNameUpper(&mFileName[0], 8, name);
}

void PhotoInfo::setUsed(bool isUsed)
{
    u32 usedAndFlags = mUsedAndFlags;
    mUsedAndFlags = !isUsed ? (s32)(usedAndFlags & ~1) : (s32)(usedAndFlags | 1);
}

void PhotoInfo::setAttribute(PhotoAttribute* attribute)
{
    mTakenTime = attribute->mTakenTime;
    mUniqueId = attribute->mUniqueId;
    setFlags(attribute->mFlags);
    func_0021CBC4(this, field<u8>(attribute, 0x20));
    setCategory(attribute->mCategory);
    setType(attribute->mType);
    for (s32 i = 0; i < 4; i++) {
        s32 index = (u8)i;
        if (!attribute->isParamSet(index)) {
            clearParam(index);
        } else {
            setParam(index, attribute->getParam(index));
        }
    }
}

bool DcfNumber::isEqual(DcfNumber* number)
{
    if (mDirectoryIndex != number->mDirectoryIndex || mFileIndex != number->mFileIndex) return false;
    return true;
}

// The DcfNumber as one word.
s32 PhotoIndexEntry::getNumber()
{
    DcfNumber number;
    number.setDirectoryIndex(mUsedAndNumber << 0x15 >> 0x16);
    number.setFileIndex(mUsedAndNumber << 0xE >> 0x19);
    return field<s32>(&number, 0x0);
}

// Returns a PhotoError. An invalidated cache gets a wrong checksum, so that the next start reads the photos again.
s32 PhotoArchiveCache::saveInfoCache(s32 archiveType, const char16* path, bool isInvalidated)
{
    s32 writer[4];
    s32 error = 0;
    if (mInfoData) {
        PhotoInfoCacheHeader* header = mInfoCache.mHeader;
        header->mSaveCount++;
        mInfoCache.mHeader->setArchiveType(mArchiveType);
        mInfoCache.updateCrc();
        if (isInvalidated) {
            PhotoInfoCacheHeader* header2 = mInfoCache.mHeader;
            header2->mCrc++;
        }
        s32 pathLength = al::getStringLength(path) + 1;
        nn::fnd::IAllocator* allocator = mAllocator->mAllocator;
        const char16* directoryPath = (const char16*)vcall<s32>(allocator, 0x0, pathLength << 1, 32);
        rp::copyPhotoParentPath(directoryPath, pathLength, path);
        error = rp::createPhotoDirectories(archiveType, directoryPath, NULL);
        if (error == 0) {
            new (writer) PhotoFileWriter(mAllocator);
            ((PhotoFileWriter*)writer)->PhotoFileWriter::write(archiveType, path, mInfoData, mInfoDataSize);
            error = field<s8>(writer, 0x8);
        }
        if (directoryPath) {
            nn::fnd::IAllocator* allocator2 = mAllocator->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)directoryPath);
        }
        if (error != 0) {
            PhotoInfoCacheHeader* header3 = mInfoCache.mHeader;
            header3->mSaveCount--;
        }
    }
    return error;
}

void PhotoIndexEntry::clear()
{
    mTakenTime.mSecondsLow = 0;
    mTakenTime.mSecondsHigh = 0;
    unk8 = 0;
    mUsedAndNumber = 0;
    mUsedAndNumber = mUsedAndNumber & ~0xC00000 | 0x800000;
}

PhotoIndexEntry* PhotoRef::getIndexEntry()
{
    PhotoArchiveCache* cache = mCache;
    if (!cache->mIndexData) return NULL;
    PhotoIndexCacheHeader* header = cache->mIndexCache.mHeader;
    return (PhotoIndexEntry*)((u8*)header + header->mEntryOffset + mIndex * 16);
}

void PhotoInfo::clearAll()
{
    clear();
    for (s32 i = 0; i < 4; i++) {
        ((PhotoFace*)((u8*)this + i * 18 + 0x50))->clear();
    }
}

void rp::clearPhotoState(u8* state)
{
    *state = 0;
}

s32 PhotoKey::getIndex()
{
    return mDayAndIndex >> 0x12;
}

s32 PhotoDatabase::save(s32 archiveType)
{
    s32 error = saveCache(archiveType, false, false);
    if (mCaches[archiveType].mIndexData) {
        s32 indexError = saveCache(archiveType, true, false);
        if (error == 0) error = indexError;
    }
    return error;
}

bool rp::isPhotoInfoCacheReadOnly(s32 archiveType)
{
    PhotoFileAttributes attributes;
    if (archiveType == 1) {
        if (!sIsPhotoInfoCachePathMade) {
            wcscpy(&sPhotoInfoCachePathTwl[0], rp::getPhotoPrivateDirectoryPath(0));
            wcscat(&sPhotoInfoCachePathTwl[0], L"/");
            wcscat(&sPhotoInfoCachePathTwl[0], sPhotoInfoCacheName);
            wcscpy(&sPhotoInfoCachePathSdmc[0], rp::getPhotoPrivateDirectoryPath(1));
            wcscat(&sPhotoInfoCachePathSdmc[0], L"/");
            wcscat(&sPhotoInfoCachePathSdmc[0], sPhotoInfoCacheName);
            sIsPhotoInfoCachePathMade = true;
        }
        if (rp::findPhotoFileAttributes(&attributes, archiveType, &sPhotoInfoCachePathSdmc[0], false)) return attributes.mIsReadOnly;
    }
    return false;
}

s32 PhotoDatabase::saveCache(s32 archiveType, bool isIndexCache, bool isInvalidated)
{
    PhotoArchiveCache* cache = &mCaches[archiveType];
    if (!isIndexCache) return cache->saveInfoCache(archiveType, rp::getPhotoInfoCachePath(archiveType), isInvalidated);
    return cache->saveIndexCache(archiveType, rp::getPhotoIndexCachePath(archiveType), isInvalidated);
}

void PhotoDatabase::insertKey(PhotoKeyArray* keys, PhotoKey* key)
{
    s32 insertIndex = findInsertIndex(keys, key);
    PhotoKey* begin = keys->mBegin;
    s32 index = (s32)&begin[insertIndex] - (s32)begin >> 3;
    s32 num = (s32)((u8*)keys->mEnd + -(s32)begin) >> 3;
    if ((u32)(num + 1) > (u32)keys->mCapacity) keys->reallocate(num + 1);
    s32 size = (s32)((u8*)keys->mEnd + -(s32)keys->mBegin);
    s32 moveNum = (size >> 3) - index;
    if (size >> 3 != index) {
        s32 offset = 0;
        do {
            PhotoKey* begin2 = keys->mBegin;
            moveNum--;
            s32 toIndex = offset + ((s32)((u8*)keys->mEnd + -(s32)begin2) >> 3);
            offset--;
            PhotoKey* to = &begin2[toIndex];
            PhotoKey* from = &begin2[toIndex - 1];
            u32 dayAndIndex = from->mDayAndIndex;
            to->mFlags = from->mFlags;
            to->mDayAndIndex = dayAndIndex;
        } while (moveNum != 0);
    }
    keys->mEnd = (PhotoKey*)((u8*)keys->mEnd + 0x8);
    PhotoKey* begin3 = keys->mBegin;
    u32 flags = key->mFlags;
    begin3[index].mDayAndIndex = key->mDayAndIndex;
    begin3[index].mFlags = flags;
}

void PhotoKey::setDay(s32 day)
{
    mDayAndIndex = day & 0x3FFFF | mDayAndIndex >> 0x12 << 0x12;
}

s32 rp::calcPhotoDay(nn::fnd::DateTime* date)
{
    s32 v = field<s32>(date, 0x4);
    s32 v2 = field<s32>(date, 0x0);
    s32 secondsLow = field<s32>(date, 0x0);
    s32 secondsHigh = field<s32>(date, 0x4);
    if (v - (((u32)v2 >= 0) ^ 1) >= 0) return (s32)(join(secondsLow, secondsHigh) / join(0x15180, 0));
    return (s32)(join(secondsLow - 0x1517F, secondsHigh - (((u32)(secondsLow - 0x1517F) < (u32)-0x1517F) ^ 1)) / join(0x15180, 0));
}

void PhotoKey::setDcfNumber(const DcfNumber& number)
{
    s32 flags = mFlags & (-0x7FE1) | (s32)0xFFE07FFF & number.mDirectoryIndex << 5;
    mFlags = flags;
    mFlags = (s32)0x9FFFFFFF & number.mFileIndex << 0xF | flags & (s32)0xE0007FFF;
}

// The DcfNumber as one word: directory in the lower half, file in the upper.
s32 PhotoInfo::getNumber()
{
    DcfNumber number;
    number.setFileIndex(rp::parsePhotoFileName(&mFileName[0]) - 1);
    number.setDirectoryIndex(rp::parsePhotoDirectoryName(&mDirectoryName[0]) - 0x64);
    return field<s32>(&number, 0x0);
}

void PhotoKey::setType(s32 type)
{
    mFlags = 0x1C & type << 2 | mFlags & ~0x1C;
}

// 0 none, 1 JPG, 2 MPO, 3 AVI.
s32 PhotoInfo::getFileType()
{
    s32 ownExtension[3];
    s32 i = 0;
    do {
        s32 character = (s8)mExtension[i];
        if (character == 0) break;
        if ((u32)(character - 0x61) <= 0x19) character -= 32;
        s32 outCharacter = (s32)ownExtension + (i << 1);
        i++;
        field<u16>(outCharacter, 0x0) = (s8)character;
    } while (i < 4);
    field<u16>(ownExtension, i * 2) = 0;
    for (s32 type = 0; type < 4; type++) {
        s32 fileType = (u8)type;
        const char16* typeExtension = sPhotoExtensions[fileType];
        if (*typeExtension == 0x2E) typeExtension = &typeExtension[1];
        if (wcscmp((const char16*)ownExtension, typeExtension) == 0) return fileType;
    }
    return 0;
}

void PhotoKey::setIndex(s32 index)
{
    mDayAndIndex = mDayAndIndex & 0x3FFFF | index << 0x12;
}

void PhotoKey::setArchiveType(s32 archiveType)
{
    mFlags = archiveType & 3 | mFlags & ~3;
}

void PhotoKey::clear()
{
    mDayAndIndex = 0;
    mFlags = 0;
}

bool PhotoInfo::isUsed()
{
    return mUsedAndFlags & 1;
}

PhotoInfoEntry* PhotoRef::calcInfo()
{
    s32 photoIndex = mIndex;
    PhotoInfoCacheHeader* header = mCache->mInfoCache.mHeader;
    return (PhotoInfoEntry*)((u8*)header + header->mEntryOffset + photoIndex * 152);
}

PhotoRef* PhotoArchiveCache::getRef(s32 index)
{
    return &mRefs[index];
}

const char16* rp::getPhotoIndexCachePath(s32 archiveType)
{
    if (!sIsPhotoIndexCachePathMade) {
        wcscpy(&sPhotoIndexCachePathTwl[0], rp::getPhotoIndexDirectoryPath(0));
        wcscat(&sPhotoIndexCachePathTwl[0], L"/");
        wcscat(&sPhotoIndexCachePathTwl[0], sPhotoIndexCacheName);
        wcscpy(&sPhotoIndexCachePathSdmc[0], rp::getPhotoIndexDirectoryPath(1));
        wcscat(&sPhotoIndexCachePathSdmc[0], L"/");
        wcscat(&sPhotoIndexCachePathSdmc[0], sPhotoIndexCacheName);
        sIsPhotoIndexCachePathMade = true;
    }
    if (archiveType == 0) return &sPhotoIndexCachePathTwl[0];
    return archiveType == 1 ? &sPhotoIndexCachePathSdmc[0] : L"";
}

const char16* rp::getPhotoInfoCachePath(s32 archiveType)
{
    if (!sIsPhotoInfoCachePathMade) {
        wcscpy(&sPhotoInfoCachePathTwl[0], rp::getPhotoPrivateDirectoryPath(0));
        wcscat(&sPhotoInfoCachePathTwl[0], L"/");
        wcscat(&sPhotoInfoCachePathTwl[0], sPhotoInfoCacheName);
        wcscpy(&sPhotoInfoCachePathSdmc[0], rp::getPhotoPrivateDirectoryPath(1));
        wcscat(&sPhotoInfoCachePathSdmc[0], L"/");
        wcscat(&sPhotoInfoCachePathSdmc[0], sPhotoInfoCacheName);
        sIsPhotoInfoCachePathMade = true;
    }
    if (archiveType == 0) return &sPhotoInfoCachePathTwl[0];
    return archiveType == 1 ? &sPhotoInfoCachePathSdmc[0] : L"";
}

void PhotoArchiveCache::initStates()
{
    s32 maxPhotoNum = mMaxPhotoNum;
    if (maxPhotoNum <= 0) return;
    s32 stateTableSize = PhotoStates::calcSize(maxPhotoNum);
    mStateTableSize = stateTableSize;
    if (!mStateTable) {
        nn::fnd::IAllocator* allocator = mAllocator->mAllocator;
        mStateTable = (PhotoStateTable*)vcall<s32>(allocator, 0x0, stateTableSize, 32, (s32)allocator);
    }
    mStates.init(mStateTable, mStateTableSize, mMaxPhotoNum);
}

bool PhotoArchiveCache::isInitialized()
{
    s32 isInitialized = (s32)mAllocator;
    if (isInitialized != 0) isInitialized = 1;
    return isInitialized;
}

s32 PhotoKey::getArchiveType()
{
    return mFlags & 3;
}

void PhotoDatabase::clearArchive(s32 archiveType)
{
    PhotoKey* end;
    PhotoKey* begin = mKeys.mBegin;
    for (s32 i = 0; (u32)i < (u32)((s32)((u8*)mKeys.mEnd + -(s32)begin) >> 3); i++) {
        s32 keyArchiveType = begin[i].getArchiveType();
        if (keyArchiveType == archiveType) {
            PhotoKey* removedKey = &mKeys.mBegin[i];
            PhotoKey* to = removedKey;
            s32 from = (s32)((u8*)removedKey + 0x8);
            for (;;) {
                end = mKeys.mEnd;
                if ((u32)(s32)end == (u32)from) break;
                s32 v19 = from;
                PhotoKey* photoKey3 = to;
                to = (PhotoKey*)((u8*)to + 0x8);
                from += 8;
                copy<2>(photoKey3, (void*)v19);
            }
            PhotoKey* begin2 = mKeys.mBegin;
            mKeys.mEnd = &begin2[((s32)((u8*)end + -(s32)begin2) >> 3) + ((s32)removedKey - (s32)removedKey + 8 >> 3) * -1];
            mKeys.shrink();
            i--;
        }
        begin = mKeys.mBegin;
    }
    if (archiveType != 0) {
        if (archiveType == 1 && mCaches[1].isInitialized()) {
            mCaches[1].initStates();
            s32 saveCount = mCaches[1].mInfoData ? mCaches[1].mInfoCache.mHeader->mSaveCount : 0;
            mCaches[1].initInfoCache();
            mCaches[1].mInfoCache.mHeader->mSaveCount = saveCount;
        }
    } else {
        bool isTwlInitialized = mCaches[0].isInitialized();
        if (isTwlInitialized) {
            mCaches[0].initStates();
            s32 twlSaveCount = mCaches[0].mInfoData ? mCaches[0].mInfoCache.mHeader->mSaveCount : 0;
            mCaches[0].initInfoCache();
            mCaches[0].mInfoCache.mHeader->mSaveCount = twlSaveCount;
            PhotoArchiveTwl* sPhotoArchiveTwl2 = sPhotoArchiveTwl;
            bool isTwlMounted = sPhotoArchiveTwl2->isMounted();
            if (isTwlMounted) mCaches[0].initIndexCache();
        }
    }
}

void PhotoKeyArray::shrink()
{
    PhotoKey* begin = mBegin;
    s32 size = (s32)((u8*)mEnd + -(s32)begin);
    s32 growNum = mGrowNum;
    if ((u32)(mCapacity - (size >> 3)) >= (u32)(growNum << 1)) {
        if (size >> 3 != 0 || (u32)growNum < (u32)mMinCapacity) {
            reallocate(size >> 3);
            return;
        }
        if (begin) {
            for (s32 i = 0; (u32)i < (u32)(size >> 3); i++) {
            }
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            vcall<void>(allocator, 0x4, (s32)begin);
            mEnd = NULL;
            mBegin = NULL;
            mCapacity = 0;
        }
    }
}

void PhotoKeyArray::reallocate(s32 num)
{
    PhotoKey* newEnd;
    s32 copyNum = num;
    s32 growNum = mGrowNum;
    s32 minCapacity = mMinCapacity;
    s32 capacity = growNum + copyNum;
    if ((u32)growNum < (u32)minCapacity && (u32)minCapacity > (u32)capacity) capacity = minCapacity;
    if (mCapacity == capacity) {
        newEnd = &mBegin[copyNum];
    } else {
        s32 newBegin = 0;
        s32 copiedNum = newBegin;
        if (capacity != 0) {
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            newBegin = vcall<s32>(allocator, 0x0, capacity << 3, 32);
            s32 oldNum = (s32)((u8*)mEnd + -(s32)mBegin) >> 3;
            s32 v7 = copyNum;
            if ((u32)oldNum <= (u32)v7) copyNum = oldNum;
            copiedNum = copyNum;
            if (copiedNum != 0) {
                s32 to = newBegin;
                s32 i = 0;
                s32 restNum = copiedNum;
                do {
                    s32 v10 = to;
                    PhotoKey* from = &mBegin[i];
                    restNum--;
                    to += 8;
                    i++;
                    copy<2>((void*)v10, from);
                } while (restNum != 0);
            }
        }
        PhotoKey* begin = mBegin;
        if (begin) {
            s32 oldSize = (s32)((u8*)mEnd + -(s32)begin);
            for (s32 j = 0; (u32)j < (u32)(oldSize >> 3); j++) {
            }
            PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)begin);
            mEnd = NULL;
            mBegin = NULL;
            mCapacity = 0;
        }
        mBegin = (PhotoKey*)newBegin;
        newEnd = (PhotoKey*)(newBegin + (copiedNum << 3));
        mCapacity = capacity;
    }
    mEnd = newEnd;
}

void PhotoAttribute::clear()
{
    __aeabi_memclr(this, 0x6C);
    mFlags = 4;
}

PhotoCrc16::~PhotoCrc16()
{
    mIsValid = false;
}

PhotoCrc16::PhotoCrc16(void* data, u32 size)
{
    s32 crc = 0;
    unk0 = (s32)data_003DACD4;
    mIsValid = crc;
    mValue = crc;
    if (!sIsPhotoCrcTableMade) {
        s32 i = 0;
        do {
            s32 value = i;
            for (s32 j = 4; j != 0; j--) {
                s32 halfValue = (value & 1) == 0 ? (s32)((u32)value >> 1) : (s32)(0xA001 ^ (u32)value >> 1);
                value = (halfValue & 1) == 0 ? (s32)((u32)halfValue >> 1) : (s32)(0xA001 ^ (u32)halfValue >> 1);
            }
            u16* p = &sPhotoCrcTable[i];
            i++;
            *p = value;
        } while ((u32)i < 0x100);
        sIsPhotoCrcTableMade = true;
    }
    mValue = crc;
    mIsValid = true;
    if ((s32)size != 0) {
        s32 bytes = (s32)((u8*)data + -0x1);
        if ((s32)(size & 1) != 0) {
            u8 v4 = field<u8>(bytes, 0x1);
            bytes++;
            crc = sPhotoCrcTable[v4];
        }
        u8 v5 = field<u8>(bytes, 0x1);
        s32 pairNum = size >> 1;
        if (pairNum != 0) {
            do {
                u8 v7 = field<u8>(bytes, 0x2);
                bytes += 2;
                u16* p2 = &sPhotoCrcTable[(u8)(crc ^ v5)];
                v5 = field<u8>(bytes, 0x1);
                pairNum--;
                s32 v8 = *p2 ^ (u32)crc >> 8;
                crc = sPhotoCrcTable[(u8)(v7 ^ v8)] ^ (u32)v8 >> 8;
            } while (pairNum != 0);
        }
    }
    mValue = crc;
}

void PhotoMakerNote::init()
{
    PhotoAttribute attribute;
    mMagic = 0;
    mType = 0;
    mTime.mSecondsLow = 0;
    mTime.mSecondsHigh = 0;
    mUniqueId = 0;
    field<s32>(this, 0x14) = 0;
    mParams[0] = 0;
    mParams[1] = 0;
    mParams[2] = 0;
    mParams[3] = 0;
    field<s32>(this, 0x28) = 0;
    field<s32>(this, 0x2C) = 0;
    mCategory = 0;
    field<s32>(this, 0x34) = 0;
    field<s32>(this, 0x38) = 0;
    field<s32>(this, 0x3C) = 0;
    mMagic = 0x31534433;
    field<f32>(this, 0x28) = 0.0f;
    mTime.setNowByDateTime();
    attribute.clear();
    mType = attribute.mType;
    mFlags = attribute.mFlags;
    mCategory = mCategory & (s32)0xF0000FFF | attribute.mCategory << 0xC;
}

void PhotoTime::setByDateTime(nn::fnd::DateTime* dateTime)
{
    nn::fnd::DateTimeParameters parameters;
    nn::fnd::DateTime::getParameters(&parameters, dateTime);
    set(parameters.mYear, parameters.mMonth, parameters.mDay, parameters.mHour, parameters.mMinute, parameters.mSecond);
}

s32 PhotoJpegReader::getOriginalHeight()
{
    return mDecoderBody.getHeight();
}

s32 nn::jpeg::JpegMpoDecoder::getHeight()
{
    if (mIsInitialized) {
        nn::jpeg::JpegDecoder* decoder = mDecoder;
        if (decoder->mError == cJpegError_None) return decoder->mHeight;
    }
    return 0;
}

s32 PhotoJpegReader::getOriginalWidth()
{
    return mDecoderBody.getWidth();
}

s32 nn::jpeg::JpegMpoDecoder::getWidth()
{
    if (mIsInitialized) {
        nn::jpeg::JpegDecoder* decoder = mDecoder;
        if (decoder->mError == cJpegError_None) return decoder->mWidth;
    }
    return 0;
}

bool nn::jpeg::JpegMpoDecoder::readHeader(void* data, u32 dataSize, bool isThumbnail)
{
    if (!mIsInitialized) return false;
    nn::jpeg::JpegDecoder* decoder = mDecoder;
    s32 isSuccess = decoder->setUp(NULL, 0, data, dataSize, 0, 0, cJpegPixelFormat_Yuyv422, isThumbnail, true, &mParam);
    if (isSuccess != 0) {
        decoder->decode();
        if (decoder->mError != cJpegError_None) isSuccess = 0;
    }
    return isSuccess;
}

PhotoAllocator* rp::getPhotoAllocator()
{
    return (PhotoAllocator*)&sPhotoAllocator;
}

// Returns a PhotoError.
s32 rp::deletePhotoFile(s32 archiveType, const char16* path)
{
    nn::fs::checkInitialized();
    s32 result = nn::fs::deleteFile(path);
    if ((result & (s32)0x80000000) < 0) {
        if (archiveType == 0) rp::handlePhotoResult(result);
        s32 module = (u32)(result & 0x3FC00) >> 0xA;
        if (module == 0x11 && (result & 0x3FF) >= 0x104 && (result & 0x3FF) < 0x118) return 9;
        if (module == 0x11 && (result & 0x3FF) >= 0x82 && (result & 0x3FF) <= 0xB3) return 8;
        if (module != 0x11 || (result & 0x3FF) < 0x64 || (result & 0x3FF) > 0xB3) return 5;
    }
    return 0;
}

// A failure that has nothing to do with a missing or full medium goes to the system's error screen.
s32 rp::handlePhotoResult(s32 result)
{
    if ((result & (s32)0x80000000) < 0) {
        s32 module = (u32)(result & 0x3FC00) >> 0xA;
        if ((module != 0x11 || (result & 0x3FF) < 0x64 || (result & 0x3FF) > 0xB3) && (module != 0x11 || (result & 0x3FF) < 0xB4 || (result & 0x3FF) > 0xC7) && (module != 0x11 || (result & 0x3FF) < 0xC8 || (result & 0x3FF) > 0xDB)) nn::applet::handleFailedResult(result);
    }
    return result;
}

bool rp::isCurrentCourseCleared()
{
    PlaySession* playSession = getPlaySession();
    s32 courseIndex = playSession->mCourseIndex;
    return getGameDataHolder()->getCurrentFile()->isCourseCleared(courseIndex);
}

void rp::appearCountUpCoinAbove(al::LiveActor* actor, f32 height)
{
    sead::Vector3f coinTrans;
    sead::Vector3f offset;
    sead::Vector3f raisedTrans;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x50) != 0 && ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainCountUpCoin(actor)) {
        CountUpCoin* coin = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
        sead::Vector3f* vector3f = &al::getTrans(actor);
        offset.x = 0.0f;
        offset.y = height;
        offset.z = 0.0f;
        raisedTrans.setAdd(*vector3f, offset);
        coinTrans = raisedTrans;
        al::setTrans(coin, coinTrans);
        al::resetPosition(coin);
        coin->appearCountUp(0);
    }
}
