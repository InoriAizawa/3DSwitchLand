#include "System/PhotoDatabaseLoad.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/FsSdmc.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/SoundSystem.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoArchiveSdmc.hpp"
#include "System/PhotoAttribute.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDatabaseCreate.hpp"
#include "System/PhotoDatabaseInit.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoError.hpp"
#include "System/PhotoFileProperty.hpp"
#include "System/PhotoFileReader.hpp"
#include "System/PhotoFileUtil.hpp"
#include "System/PhotoJpegEncoder.hpp"
#include "System/PhotoJpegReaderMakerNote.hpp"
#include "System/PhotoKey.hpp"
#include "System/PhotoLibrary.hpp"
#include "System/PhotoListUpdater.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoPath.hpp"
#include "System/PhotoPictureReader.hpp"
#include "System/PhotoPictureWriter.hpp"
#include "System/PhotoRef.hpp"
#include "System/PhotoTime.hpp"
#include "System/PhotoWriteParamSave.hpp"
#include "Types.hpp"
#include "Unsorted/PhotoInfoEntry.hpp"

bool PhotoIndexCache::setData(void* data, u32 size)
{
    mHeader = (PhotoIndexCacheHeader*)data;
    mSize = size;
    if (data) return isValid();
    return false;
}

void PhotoIndexCache::updateCrc()
{
    s32 crc16[2];
    PhotoIndexCacheHeader* header = mHeader;
    u16 crc = header->mCrc;
    header->mCrc = 0;
    new (crc16) PhotoCrc16(mHeader, mSize);
    header->mCrc = crc;
    u16 newCrc = field<u16>(crc16, 0x6);
    (((PhotoCrc16*)(PhotoCrc16*)crc16))->~PhotoCrc16();
    mHeader->mCrc = newCrc;
}

PhotoIndexCache::PhotoIndexCache()
{
    mHeader = NULL;
    mSize = 0;
}

// What goes wrong is written to the two errors as a PhotoError; false if one of them is set.
bool rp::initPhotoDatabase(nn::fnd::IAllocator* allocator, nn::fnd::IAllocator* fileAllocator, bool isUseTwl, bool isUseSdmc, u32 maxFileSize, u8* outTwlError, u8* outSdmcError)
{
    u8* outErrors[2];
    s32 v8;
    rp::initPhotoLibrary(allocator, fileAllocator, isUseTwl, isUseSdmc, maxFileSize);
    outErrors[0] = outTwlError;
    outErrors[1] = outSdmcError;
    *outSdmcError = 0;
    *outTwlError = 0;
    if (!sIsPhotoDatabaseInitialized) {
        PhotoDatabase* sPhotoDatabase2 = sPhotoDatabase;
        sPhotoDatabase2->init(isUseTwl, isUseSdmc);
        for (s32 i = 0; i < 2; i++) {
            s32 archiveType = (u8)i;
            s32 outError = (s32)outErrors[i];
            s32 error = sPhotoDatabase2->load(archiveType);
            if (error != 0) {
                if (error != -1) {
                    if (error == 0xB) goto L37;
                } else {
                    if (archiveType == 0) {
                        v8 = sPhotoDatabase2->rebuild(archiveType);
                        goto L35;
                    }
                    if (archiveType != 1) goto L4A;
                }
                v8 = sPhotoDatabase2->reset(archiveType);
            L35:;
                error = v8;
                if (error == 0) goto L4B;
            L37:;
                if (archiveType == 1 && error == 5) {
                    PhotoArchiveSdmc* sPhotoArchiveSdmc2 = sPhotoArchiveSdmc;
                    bool v11 = nn::fs::isSdmcAvailable();
                    if (!v11) {
                        error = 8;
                    } else {
                        bool v13 = nn::fs::isSdmcAvailable();
                        if (v13 && !sPhotoArchiveSdmc2->isMounted()) error = 0xE;
                    }
                }
            L4A:;
                field<u8>(outError, 0x0) = error;
            }
        L4B:;
        }
        sIsPhotoDatabaseInitialized = true;
    }
    u8 outTwlError2 = *outTwlError;
    s32 twlError = outTwlError2;
    if (twlError == 0) outTwlError2 = *outSdmcError;
    return twlError != 0 || outTwlError2 != 0 ? 0 : 1;
}

// An empty cache counts as valid here, unlike in PhotoIndexCache.
bool PhotoInfoCache::setData(void* data, u32 size)
{
    mHeader = (PhotoInfoCacheHeader*)data;
    mSize = size;
    if (data) return isValid();
    return true;
}

void PhotoInfoCache::updateCrc()
{
    s32 crc16[2];
    PhotoInfoCacheHeader* header = mHeader;
    u16 crc = header->mCrc;
    header->mCrc = 0;
    new (crc16) PhotoCrc16(mHeader, mSize);
    header->mCrc = crc;
    u16 newCrc = field<u16>(crc16, 0x6);
    (((PhotoCrc16*)(PhotoCrc16*)crc16))->~PhotoCrc16();
    mHeader->mCrc = newCrc;
}

PhotoInfoCache::PhotoInfoCache()
{
    mHeader = NULL;
    mSize = 0;
}

void rp::setPhotoAllocators(nn::fnd::IAllocator* allocator, nn::fnd::IAllocator* fileAllocator)
{
    if (!sPhotoAllocator) sPhotoAllocator = (PhotoAllocator*)allocator;
    if (!sPhotoFileAllocator) sPhotoFileAllocator = (PhotoAllocator*)fileAllocator;
}

// Sets the five bits above the category in the maker note; their meaning is not known.
void func_002FACA8(PhotoJpegEncoder* a0, s32 a1)
{
    a0->mMakerNote.mCategory = 0xF80 & a1 << 7 | a0->mMakerNote.mCategory & ~0xF80;
}

void PhotoDatabase::init(bool isUseTwl, bool isUseSdmc)
{
    if (!mIsInitialized) {
        mKeys.mMinCapacity = 0xDAC;
        if ((u32)mKeys.mCapacity < 0xDAC) mKeys.reallocate(0xDAC);
        mKeys.shrink();
        if (isUseTwl) {
            mCaches[0].init(rp::getPhotoAllocator(), 0x1F4, 0);
            clearArchive(0);
        }
        if (isUseSdmc) {
            mCaches[1].init(rp::getPhotoAllocator(), 0xBB8, 1);
            clearArchive(1);
        }
        mIsInitialized = true;
    }
}

s32 PhotoDatabase::addPhotoMpo(s32 archiveType, void* data, u32 dataSize, PhotoAttribute* attribute, PhotoKey* outKey)
{
    return addPhoto(archiveType, 2, data, dataSize, NULL, 0, attribute, NULL, outKey);
}

// Reads both caches and lists the photos by day. Returns a PhotoError, or -1 when the caches have to be made anew from the files.
s32 PhotoDatabase::load(s32 archiveType)
{
    s32 photoKey[2];
    DcfNumber dcfNumber;
    mIsCanceled = false;
    s32 cacheBase = (s32)((u8*)this + archiveType * 72);
    bool v2 = ((PhotoArchiveCache*)(cacheBase + 8))->isInitialized();
    if (v2) {
        bool v3 = ((PhotoArchiveCache*)(cacheBase + 8))->isInitialized();
        if (v3 && mIsBroken[archiveType]) return -1;
        clearArchive(archiveType);
        s32 error = ((PhotoArchiveCache*)(cacheBase + 8))->loadInfoCache(archiveType, rp::getPhotoInfoCachePath(archiveType));
        ((PhotoArchiveCache*)(cacheBase + 8))->initStates();
        if (field<s32>(cacheBase, 0x3C) != 0) {
            s32 indexError = ((PhotoArchiveCache*)(cacheBase + 8))->loadIndexCache(archiveType, rp::getPhotoIndexCachePath(archiveType));
            if (indexError != 0) {
                error = indexError;
                goto L34;
            }
        }
        if (error == 0) {
            if (field<s32>(cacheBase, 0x3C) != 0) {
                s32 syncError = syncWithIndexCache(archiveType);
                if (syncError != 0) {
                    if (syncError == 0xB) mIsBroken[archiveType] = true;
                    return syncError;
                }
            }
            s32 photoNum = field<s32>(cacheBase, 0x10);
            s32 i = 0;
            if (photoNum <= 0) return 0;
            for (;;) {
                PhotoInfoEntry* photoInfoEntry = (((PhotoArchiveCache*)(cacheBase + 8))->getRef(i))->calcInfo();
                bool v18 = photoInfoEntry->isUsed();
                if (v18) {
                    ((PhotoKey*)photoKey)->clear();
                    new (((PhotoKey*)photoKey)) PhotoKey();
                    ((PhotoKey*)photoKey)->setArchiveType(archiveType);
                    ((PhotoKey*)photoKey)->setIndex(i);
                    ((PhotoKey*)photoKey)->setType(photoInfoEntry->getFileType());
                    field<s32>(&dcfNumber, 0x0) = photoInfoEntry->getNumber();
                    ((PhotoKey*)photoKey)->setDcfNumber(dcfNumber);
                    ((PhotoKey*)photoKey)->setDay(rp::calcPhotoDay((nn::fnd::DateTime*)&photoInfoEntry->mTakenTime));
                    insertKey(&mKeys, ((PhotoKey*)photoKey));
                }
                i++;
                if (i >= photoNum) return 0;
            }
        }
    L34:;
        s32 isRootExist = rp::isExistPhotoRootDirectory(archiveType);
        if (isRootExist != 0) mIsBroken[archiveType] = true;
        return isRootExist == 0 ? error : -1;
    }
    return 0;
}

// Returns a PhotoError, or -1 while the archive's caches are broken. With a number, the photo gets that one instead of the next free one.
s32 PhotoDatabase::addPhoto(s32 archiveType, s32 fileType, void* data, u32 dataSize, void* jpegData, u32 jpegSize, PhotoAttribute* attribute, DcfNumber* number, PhotoKey* outKey)
{
    DcfNumber dcfNumber;
    s32 photoKey[2];
    s32 addResult;
    ((PhotoKey*)photoKey)->clear();
    s32 cacheBase = (s32)((u8*)this + archiveType * 72);
    if (((PhotoArchiveCache*)(cacheBase + 8))->isInitialized()) {
        if (((PhotoArchiveCache*)(cacheBase + 8))->isInitialized() && mIsBroken[archiveType]) return -1;
        if (rp::isPhotoInfoCacheReadOnly(archiveType)) return 0xD;
        if (!number) {
            addResult = addEntry(((PhotoKey*)photoKey), archiveType, &attribute->mTakenTime, fileType, attribute, dataSize);
        } else {
            s32 index = ((PhotoArchiveCache*)(cacheBase + 8))->addEntryWithNumber(archiveType, fileType, number);
            if (index < 0) {
                addResult = 3;
            } else {
                PhotoRef* ref = ((PhotoArchiveCache*)(cacheBase + 8))->getRef(index);
                ref->getInfo()->mNoteTime = attribute->mTakenTime;
                ref->getInfo()->mFileSize = dataSize;
                ref->setAttribute(attribute, fileType);
                ((PhotoKey*)photoKey)->setIndex(index);
                field<s32>(&dcfNumber, 0x0) = ref->getInfo()->getNumber();
                ((PhotoKey*)photoKey)->setDcfNumber(dcfNumber);
                ((PhotoKey*)photoKey)->setArchiveType(archiveType);
                ((PhotoKey*)photoKey)->setType(fileType);
                ((PhotoKey*)photoKey)->setDay(rp::calcPhotoDay((nn::fnd::DateTime*)attribute));
                addResult = 0;
            }
        }
        if (addResult == 0) {
            insertKey(&mKeys, ((PhotoKey*)photoKey));
            s32 error = save(archiveType);
            if (error == cPhotoError_None) {
                if (data && (s32)dataSize != 0) {
                    PhotoRef* photoRef = NULL;
                    s32 archiveType2 = ((PhotoKey*)photoKey)->getArchiveType();
                    PhotoRef* ref3 = mCaches[archiveType2].getRef(((PhotoKey*)photoKey)->getIndex());
                    if (ref3->getConstInfo()->isUsed()) photoRef = ref3;
                    error = rp::writePhoto(archiveType, photoRef->getInfo(), data, dataSize, jpegData, jpegSize);
                    if (error != cPhotoError_None) goto L9B;
                }
                if (outKey) *outKey = (*(PhotoKey*)photoKey);
                return error;
            }
        L9B:;
            deletePhoto(((PhotoKey*)photoKey));
            return error;
        }
    } else {
        addResult = 1;
    }
    return addResult;
}

// Forgets all photos and saves empty caches; the files stay.
s32 PhotoDatabase::reset(s32 archiveType)
{
    s32 error = 0;
    if (mCaches[archiveType].isInitialized()) {
        clearArchive(archiveType);
        if (rp::isPhotoInfoCacheReadOnly(archiveType)) return 0xD;
        s32 saveError = save(archiveType);
        error = saveError;
        if (error == 0) mIsBroken[archiveType] = saveError;
    }
    return error;
}

// Makes the caches that cannot be read anew from the files. Returns a PhotoError.
s32 PhotoDatabase::rebuild(s32 archiveType)
{
    s32 photoKey[2];
    DcfNumber dcfNumber;
    s32 result;
    s32 cacheBase = (s32)((u8*)this + archiveType * 72);
    s32 error = 0;
    bool v3 = ((PhotoArchiveCache*)(cacheBase + 8))->isInitialized();
    if (v3) {
        clearArchive(archiveType);
        s32 v6 = field<s32>(cacheBase, 0x3C);
        if (v6 != 0) v6 = ((PhotoArchiveCache*)(cacheBase + 8))->loadIndexCache(archiveType, rp::getPhotoIndexCachePath(archiveType));
        s32 indexError = v6;
        s32 infoError = ((PhotoArchiveCache*)(cacheBase + 8))->loadInfoCache(archiveType, rp::getPhotoInfoCachePath(archiveType));
        ((PhotoArchiveCache*)(cacheBase + 8))->initStates();
        if ((indexError | infoError) != 0) {
            if (indexError != 0) {
                if (infoError != 0) clearArchive(archiveType);
                s32 indexSaveError = saveCache(archiveType, true, true);
                if (indexSaveError != 0) error = indexSaveError;
            }
            if (infoError != 0) {
                s32 infoSaveError = saveCache(archiveType, false, true);
                if (infoSaveError != 0) {
                    error = infoSaveError;
                    goto L87;
                }
            }
            if (error != 0) goto L87;
            result = rp::rebuildPhotoCaches(archiveType, 1 >= (u32)indexError ? 1 - indexError : 0, 1 >= (u32)infoError ? 1 - infoError : 0, (PhotoArchiveCache*)(cacheBase + 8));
            if (result != 0) return result;
        }
        s32 photoNum = field<s32>(cacheBase, 0x10);
        for (s32 i = 0; i < photoNum; i++) {
            PhotoInfoEntry* photoInfoEntry = (((PhotoArchiveCache*)(cacheBase + 8))->getRef(i))->calcInfo();
            bool v25 = photoInfoEntry->isUsed();
            if (v25) {
                ((PhotoKey*)photoKey)->clear();
                new (((PhotoKey*)photoKey)) PhotoKey();
                ((PhotoKey*)photoKey)->setArchiveType(archiveType);
                ((PhotoKey*)photoKey)->setIndex(i);
                ((PhotoKey*)photoKey)->setType(photoInfoEntry->getFileType());
                field<s32>(&dcfNumber, 0x0) = photoInfoEntry->getNumber();
                ((PhotoKey*)photoKey)->setDcfNumber(dcfNumber);
                ((PhotoKey*)photoKey)->setDay(rp::calcPhotoDay((nn::fnd::DateTime*)&photoInfoEntry->mTakenTime));
                insertKey(&mKeys, ((PhotoKey*)photoKey));
            }
        }
        error = save(archiveType);
        if (error == 0) mIsBroken[archiveType] = false;
    }
L87:;
    result = error;
    return result;
}

// Returns a PhotoError, or -1 while the archive's caches are broken.
s32 PhotoDatabase::deletePhoto(PhotoKey* key)
{
    PhotoError error;
    s32 archiveType = key->getArchiveType();
    if (!mCaches[archiveType].isInitialized() || !mIsBroken[archiveType]) {
        if (rp::isPhotoInfoCacheReadOnly(key->getArchiveType())) return 0xD;
        s32 keyArchiveType = key->getArchiveType();
        PhotoRef* photoRef = NULL;
        s32 archiveType2 = key->getArchiveType();
        PhotoRef* ref = mCaches[archiveType2].getRef(key->getIndex());
        if (ref->getConstInfo()->isUsed()) photoRef = ref;
        if (photoRef) {
            error = rp::deletePhotoWithTwl(keyArchiveType, photoRef->getInfo(), true);
            if (error != cPhotoError_None) return error;
            s32 index = key->getIndex();
            removeEntry(key->getArchiveType(), index, photoRef);
            save(keyArchiveType);
        }
        return 0;
    }
    error = (PhotoError)-1;
    return error;
}

// Returns a PhotoError: 3 if the table is full, 4 if no number is left.
s32 PhotoDatabase::addEntry(PhotoKey* outKey, s32 archiveType, PhotoTime* noteTime, s32 fileType, PhotoAttribute* attribute, u32 fileSize)
{
    DcfNumber dcfNumber;
    s32 error;
    s32 cacheBase = (s32)((u8*)this + archiveType * 72);
    s32 index = ((PhotoArchiveCache*)(cacheBase + 8))->addEntry(archiveType, fileType);
    if (index < 0) {
        if (((PhotoArchiveCache*)(cacheBase + 8))->calcFreeEntryNum() <= 0) {
            error = 3;
        } else {
            error = 4;
        }
        return error;
    }
    PhotoRef* ref = ((PhotoArchiveCache*)(cacheBase + 8))->getRef(index);
    ref->getInfo()->mNoteTime = *noteTime;
    ref->getInfo()->mFileSize = fileSize;
    ref->setAttribute(attribute, fileType);
    outKey->setIndex(index);
    field<s32>(&dcfNumber, 0x0) = ref->getInfo()->getNumber();
    outKey->setDcfNumber(dcfNumber);
    outKey->setArchiveType(archiveType);
    outKey->setType(fileType);
    outKey->setDay(rp::calcPhotoDay((nn::fnd::DateTime*)attribute));
    return 0;
}

s32 PhotoDatabase::removeEntry(s32 archiveType, s32 index, PhotoRef* ref)
{
    PhotoKey* begin = mKeys.mBegin;
    if (mKeys.mEnd != begin) {
        while (begin->getIndex() != index || begin->getArchiveType() != archiveType) {
            begin = (PhotoKey*)((u8*)begin + 0x8);
            if (mKeys.mEnd == begin) goto L31;
        }
        s32 nextKey = (s32)((u8*)begin + 0x8);
        PhotoKey* removedKey = begin;
        s32 from = nextKey;
        while ((u32)(s32)mKeys.mEnd != (u32)from) {
            s32 v10 = from;
            PhotoKey* to = begin;
            begin = (PhotoKey*)((u8*)begin + 0x8);
            from += 8;
            copy<2>(to, (void*)v10);
        }
        PhotoKey* begin2 = mKeys.mBegin;
        mKeys.mEnd = &begin2[((s32)((u8*)mKeys.mEnd + -(s32)begin2) >> 3) + (nextKey - (s32)removedKey >> 3) * -1];
        mKeys.shrink();
    }
L31:;
    rp::clearPhotoState(ref->getState());
    ref->calcInfo()->clearAll();
    PhotoIndexEntry* indexEntry = ref->getIndexEntry();
    if (indexEntry) indexEntry->clear();
    return 0;
}

// Takes over what Nintendo DSi software has changed in pit.bin: deletes the photos that are missing there and copies the new ones.
s32 PhotoDatabase::syncWithIndexCache(s32 archiveType)
{
    s32 be4[45];
    s32 error;
    s32 i;
    bool v16;
    bool v20;
    s32 v11;
    s32 cacheBase = (s32)((u8*)this + archiveType * 72);
    if (field<s32>(cacheBase, 0x3C) != 0) {
        s32 photoNum = field<s32>(cacheBase, 0x10);
        field<s32>(be4, 0xB0) = 0;
        field<s32>(be4, 0xAC) = 0;
        if (photoNum > 0) {
            do {
                if (mIsCanceled) goto L77;
                PhotoRef* ref = ((PhotoArchiveCache*)(cacheBase + 8))->getRef(field<s32>(be4, 0xAC));
                PhotoIndexEntry* photoIndexEntry = ref->getIndexEntry();
                PhotoInfoEntry* photoInfoEntry = ref->calcInfo();
            L4F:;
                while ((s32)(photoIndexEntry->mUsedAndNumber & 1) != 0 && photoInfoEntry->isUsed()) {
                    field<s32>(be4, 0xA4) = photoInfoEntry->getNumber();
                    field<s32>(be4, 0xA8) = photoIndexEntry->getNumber();
                    bool v4 = ((DcfNumber*)((s32)be4 + 0xA8))->isNotEqual((DcfNumber*)((s32)be4 + 0xA4));
                    if (!v4) break;
                    s32 otherIndex = 0;
                    if (photoNum <= 0) break;
                    do {
                        PhotoRef* otherRef = ((PhotoArchiveCache*)(cacheBase + 8))->getRef(otherIndex);
                        PhotoIndexEntry* otherEntry = otherRef->getIndexEntry();
                        PhotoInfoEntry* otherInfo = otherRef->calcInfo();
                        bool v8 = otherInfo->isUsed();
                        if (v8) {
                            field<s32>(be4, 0xA0) = photoIndexEntry->getNumber();
                            field<s32>(be4, 0x9C) = otherInfo->getNumber();
                            bool v9 = ((DcfNumber*)((s32)be4 + 0xA0))->isEqual((DcfNumber*)((s32)be4 + 0x9C));
                            if (v9) {
                                copy<4>((void*)((s32)be4 + 0x8C), otherEntry);
                                *otherEntry = *photoIndexEntry;
                                copy<4>(photoIndexEntry, (void*)((s32)be4 + 0x8C));
                                field<s32>(be4, 0xB0) = 1;
                                goto L4F;
                            }
                        }
                        otherIndex++;
                    } while (otherIndex < photoNum);
                    if (0 == 0) break;
                }
                v11 = field<s32>(be4, 0xAC) + 1;
                field<s32>(be4, 0xAC) = v11;
            } while (v11 < photoNum);
            if (field<s32>(be4, 0xB0) != 0) {
                error = save(archiveType);
                if (error != 0) return error;
            }
        }
        i = 0;
        if (photoNum <= 0) return 0;
        while (!mIsCanceled) {
            PhotoRef* ref5 = ((PhotoArchiveCache*)(cacheBase + 8))->getRef(i);
            PhotoIndexEntry* photoIndexEntry3 = ref5->getIndexEntry();
            PhotoInfoEntry* photoInfoEntry3 = ref5->calcInfo();
            if ((s32)(photoIndexEntry3->mUsedAndNumber & 1) != 0) {
                if ((s32)(photoIndexEntry3->mUsedAndNumber & 1) == 0) goto L141;
            } else {
                bool v15 = photoInfoEntry3->isUsed();
                if (v15) {
                    rp::deletePhoto(archiveType, photoInfoEntry3, true);
                    photoInfoEntry3->clearAll();
                    error = ((PhotoArchiveCache*)(cacheBase + 8))->saveInfoCache(archiveType, rp::getPhotoInfoCachePath(archiveType), false);
                    if (error != 0) return error;
                    goto L141;
                }
                if ((s32)(photoIndexEntry3->mUsedAndNumber & 1) == 0) goto L141;
            }
            v16 = photoInfoEntry3->isUsed();
            if (v16) {
                if ((s32)(photoIndexEntry3->mUsedAndNumber & 1) == 0 || !photoInfoEntry3->isUsed()) goto L141;
                field<s32>(be4, 0xB0) = photoIndexEntry3->getNumber();
                field<s32>(be4, 0xAC) = photoInfoEntry3->getNumber();
                bool v17 = ((DcfNumber*)((s32)be4 + 0xB0))->isNotEqual((DcfNumber*)((s32)be4 + 0xAC));
                if (!v17) {
                    s32 isTimeDifferent = photoIndexEntry3->mTakenTime.mSecondsHigh != photoInfoEntry3->mTakenTime.mSecondsHigh || (s32)photoIndexEntry3->mTakenTime.mSecondsLow != (s32)photoInfoEntry3->mTakenTime.mSecondsLow ? 1 : 0;
                    if (isTimeDifferent == 0) goto L141;
                }
            }
            v20 = photoInfoEntry3->isUsed();
            if (v20) rp::deletePhoto(archiveType, photoInfoEntry3, true);
            field<s32>(be4, 0xB0) = photoIndexEntry3->getNumber();
            rp::formatPhotoFileName((const char16*)((s32)be4 + 0x9C), 9, (DcfNumber*)((s32)be4 + 0xB0));
            field<s32>(be4, 0xB0) = photoIndexEntry3->getNumber();
            rp::formatPhotoDirectoryName((const char16*)((s32)be4 + 0x88), 9, (DcfNumber*)((s32)be4 + 0xB0), false);
            photoInfoEntry3->clear();
            ((PhotoAttribute*)((s32)be4 + 0x1C))->clear();
            photoInfoEntry3->setAttribute((PhotoAttribute*)((s32)be4 + 0x1C));
            photoInfoEntry3->setUsed(true);
            photoInfoEntry3->setDirectoryName((const char16*)((s32)be4 + 0x88));
            photoInfoEntry3->setFileName((const char16*)((s32)be4 + 0x9C));
            photoInfoEntry3->setExtensionByType(1);
            photoInfoEntry3->mTakenTime = photoIndexEntry3->mTakenTime;
            photoInfoEntry3->mNoteTime = photoIndexEntry3->mTakenTime;
            field<s32>(be4, 0x84) = photoIndexEntry3->getNumber();
            rp::makePhotoPathByNumber((const char16*)((s32)be4 + 0x2C), 0x2C, 0, 1, (DcfNumber*)((s32)be4 + 0x84), true);
            photoInfoEntry3->mFileSize = rp::getPhotoFileSize(0, (const char16*)((s32)be4 + 0x2C), NULL);
            error = ((PhotoArchiveCache*)(cacheBase + 8))->saveInfoCache(archiveType, rp::getPhotoInfoCachePath(archiveType), false);
            if (error != 0) return error;
            if (archiveType == 0) {
                ((PhotoInfo*)((s32)be4 + 0x64))->copyForDirectory(photoInfoEntry3, true);
                new ((void*)((s32)be4 + 0x24)) PhotoPictureReader(rp::getPhotoFileAllocator(), archiveType, (PhotoInfo*)((s32)be4 + 0x64), true);
                PhotoError readError = ((PhotoPictureReader*)((s32)be4 + 0x24))->readPicture();
                if (readError == cPhotoError_None) {
                    s32 pictureSize = field<s32>(be4, 0x3C);
                    void* picture = (void*)field<s32>(be4, 0x38);
                    new (be4) PhotoPictureWriter(rp::getPhotoFileAllocator(), archiveType, photoInfoEntry3, false, picture, pictureSize);
                    ((PhotoPictureWriter*)be4)->writePicture();
                }
                (((PhotoFileReader*)(PhotoFileReader*)((s32)be4 + 0x24)))->PhotoFileReader::~PhotoFileReader();
            }
        L141:;
            i++;
            if (i >= photoNum) return 0;
        }
    L77:;
        error = 0xB;
        return error;
    }
    return 0;
}

void PhotoRef::setAttribute(PhotoAttribute* attribute, s32 fileType)
{
    PhotoInfo* info = getInfo();
    info->mTakenTime = attribute->mTakenTime;
    info->mUniqueId = attribute->mUniqueId;
    info->setFlags(attribute->mFlags);
    info->setExtensionByType(fileType);
    func_0021CBC4(info, field<u8>(attribute, 0x20));
    info->setCategory(attribute->mCategory);
    info->setType(attribute->mType);
    for (s32 i = 0; i < 4; i++) {
        s32 paramIndex = (u8)i;
        if (!attribute->isParamSet(paramIndex)) {
            info->clearParam(paramIndex);
        } else {
            info->setParam(paramIndex, attribute->getParam(paramIndex));
        }
    }
    PhotoIndexEntry* photoIndexEntry = getIndexEntry();
    if (photoIndexEntry) photoIndexEntry->mTakenTime = getInfo()->mTakenTime;
    PhotoInfoEntry* photoInfoEntry = calcInfo();
    for (s32 j = 0; j < 4; j++) {
        s32 v11 = j * 9;
        memcpy((u8*)photoInfoEntry + v11 * 2 + 0x50, (u8*)attribute + v11 * 2 + 0x24, 0x12);
    }
}

void PhotoDatabase::finalize()
{
    s32 photoKey[2];
    if (mIsInitialized) {
        ((PhotoKey*)photoKey)->clear();
        PhotoKey* end = mKeys.mEnd;
        s32 keysSize = (s32)((u8*)end + -(s32)mKeys.mBegin);
        if (0 < (u32)(keysSize >> 3)) {
            mKeys.mEnd = &end[(keysSize >> 3) * -1];
            mKeys.shrink();
        }
        mKeys.mMinCapacity = 0;
        mKeys.shrink();
        for (s32 i = 0; i < 2; i++) {
            mCaches[(u8)i].finalize();
        }
        mIsInitialized = false;
    }
}
