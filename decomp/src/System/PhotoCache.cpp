#include "System/PhotoCache.hpp"

#include "Library/Cfl/CflHiddenDatabaseWrite.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoArchiveTwl.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDatabaseLoad.hpp"
#include "System/PhotoDirectoryFlags.hpp"
#include "System/PhotoDirectoryReader.hpp"
#include "System/PhotoFaceList.hpp"
#include "System/PhotoFileUtil.hpp"
#include "System/PhotoJpegReader.hpp"
#include "System/PhotoJpegReaderMakerNote.hpp"
#include "System/PhotoMpoReader.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoPath.hpp"
#include "System/PhotoTime.hpp"
#include "System/PhotoWriteParam.hpp"
#include "Types.hpp"
#include "Unsorted/PhotoInfoEntry.hpp"

s32 PhotoJpegReader::getHeight()
{
    if (mShrinkShift == 0) return mDecoderBody.getHeight();
    s32 height2 = mDecoderBody.getHeight();
    s32 shrinkShift = mShrinkShift;
    return lsr(height2 + lsl(1, shrinkShift) - 1, shrinkShift);
}

s32 PhotoJpegReader::getWidth()
{
    if (mShrinkShift == 0) return mDecoderBody.getWidth();
    s32 width2 = mDecoderBody.getWidth();
    s32 shrinkShift = mShrinkShift;
    return lsr(width2 + lsl(1, shrinkShift) - 1, shrinkShift);
}

bool PhotoJpegReader::getDateTime(nn::fnd::DateTime* outDateTime)
{
    PhotoTime photoTime;
    s32 dateText[6];
    if (mDecoder->getDateTime((const char*)dateText, 0, 0) != 0x14 || !photoTime.setByString((const char*)dateText)) return false;
    PhotoTime::toDateTime(outDateTime, &photoTime);
    return true;
}

s32 PhotoMpoReader::getHeight()
{
    if (mShrinkShift == 0) return mDecoderBody.getHeight();
    s32 height2 = mDecoderBody.getHeight();
    s32 shrinkShift = mShrinkShift;
    return lsr(height2 + lsl(1, shrinkShift) - 1, shrinkShift);
}

s32 PhotoMpoReader::getWidth()
{
    if (mShrinkShift == 0) return mDecoderBody.getWidth();
    s32 width2 = mDecoderBody.getWidth();
    s32 shrinkShift = mShrinkShift;
    return lsr(width2 + lsl(1, shrinkShift) - 1, shrinkShift);
}

bool PhotoMpoReader::readHeader()
{
    return readHeader(false);
}

bool PhotoMpoReader::readHeader(bool isThumbnail)
{
    s32 maxWidth;
    s32 maxHeight;
    if (mIsImageOwner) {
        if (mImageLeft) {
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            vcall<void>(allocator, 0x4, (s32)mImageLeft);
            mImageLeft = NULL;
        }
        if (mImageRight) {
            PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)mImageRight);
            mImageRight = NULL;
        }
        mImageSize = 0;
    }
    mDecodedSize = 0;
    bool isSuccess = mDecoderBody.readHeader(mData, mDataSize, isThumbnail);
    if (isSuccess) {
        mShrinkShift = 0;
        s32 isShrink = !isThumbnail ? mIsShrinkEnabled : mIsThumbnailShrinkEnabled;
        if (isShrink != 0) {
            s32 width_ = mDecoderBody.getWidth();
            s32 height = mDecoderBody.getHeight();
            if (!isThumbnail) {
                maxWidth = mMaxWidth;
                maxHeight = mMaxHeight;
            } else {
                maxWidth = mThumbnailMaxWidth;
                maxHeight = mThumbnailMaxHeight;
            }
            s32 originalWidth = width_;
            s32 originalHeight = height;
            s32 shrinkShift = 0;
            while (width_ > maxWidth || height > maxHeight) {
                shrinkShift++;
                width_ = asr(lsl(1, shrinkShift) + originalWidth - 1, shrinkShift);
                height = asr(lsl(1, shrinkShift) + originalHeight - 1, shrinkShift);
            }
            mShrinkShift = shrinkShift;
        }
        isSuccess = true;
    }
    return isSuccess;
}

bool PhotoInfoCache::init(void* buffer, u32 size, s32 entryNum, s32 extraSize)
{
    mHeader = (PhotoInfoCacheHeader*)buffer;
    mSize = size;
    if (buffer) {
        if ((u32)(extraSize + entryNum * 0x98 + 0x18) > size) return false;
        __aeabi_memclr(buffer, size);
        PhotoInfoCacheHeader* header = mHeader;
        header->mMagic[0] = 0;
        header->mMagic[1] = 0;
        header->mSaveCount = 0;
        field<s32>(header, 0xC) = 0;
        field<s32>(header, 0x10) = 0;
        field<s32>(header, 0x14) = 0;
        header->mMagic[0] = 0x514A5531;
        header->mMagic[1] = 0x315F3030;
        header->mEntryNum = entryNum;
        header->mEntryOffset = extraSize + 0x18;
        for (s32 i = 0; i < entryNum; i++) {
            PhotoInfoCacheHeader* header2 = mHeader;
            PhotoInfoEntry* photoInfo = (PhotoInfoEntry*)((u8*)header2 + header2->mEntryOffset + i * 152);
            photoInfo->clear();
            for (s32 j = 0; j < 4; j++) {
                photoInfo->mFaces[j].clear();
            }
        }
    }
    return true;
}

s32 PhotoInfoCache::calcSize(s32 entryNum, s32 extraSize)
{
    return extraSize + entryNum * 0x98 + 0x18;
}

bool PhotoIndexCache::init(void* buffer, u32 size, s32 entryNum, s32 extraSize)
{
    mHeader = (PhotoIndexCacheHeader*)buffer;
    mSize = size;
    if (buffer) {
        if ((s32)size == 0) return true;
    } else if (!buffer) {
        return true;
    }
    if ((u32)(extraSize + (entryNum << 4) + 0x37 & ~0x1F) > size) return false;
    __aeabi_memclr(buffer, size);
    PhotoIndexCacheHeader* header = mHeader;
    header->mMagic[0] = 0;
    header->mMagic[1] = 0;
    field<s32>(header, 0x8) = 0;
    field<s32>(header, 0xC) = 0;
    header->unk10 = 0;
    field<s32>(header, 0x14) = 0;
    header->mMagic[0] = 0x50495430;
    header->mMagic[1] = 0x315F3030;
    header->mEntryNum = entryNum;
    header->mEntryOffset = extraSize + 0x18;
    s32 i = 0;
    if (entryNum > 0) {
        do {
            PhotoIndexCacheHeader* header2 = mHeader;
            s32 v3 = (s32)((u8*)header2 + header2->mEntryOffset + i * 16);
            field<s32>(v3, 0x0) = 0;
            field<s32>(v3, 0x4) = 0;
            field<s32>(v3, 0x8) = 0;
            field<s32>(v3, 0xC) = 0;
            i++;
            field<s32>(v3, 0xC) = field<s32>(v3, 0xC) & ~0xC00000 | 0x800000;
        } while (i < entryNum);
    }
    return true;
}

s32 PhotoIndexCache::calcSize(s32 entryNum, s32 extraSize)
{
    return extraSize + (entryNum << 4) + 0x37 & ~0x1F;
}

s32 wcscmp(const char16* a, const char16* b)
{
    char16 a2;
    for (;;) {
        a2 = *a;
        if (a2 == 0 || a2 != *b) break;
        a = &a[1];
        b = &b[1];
    }
    return (u16)a2 - *b;
}

// The console puts at most 100 photos into a directory.
bool rp::findFreeDcfNumber(DcfNumber* outNumber, s32 archiveType, bool isTwl, DcfNumber* start)
{
    s32 fileNumber[88];
    rp::makePhotoRootPath((const char16*)((s32)fileNumber + 0x4C), 0x15, archiveType, isTwl);
    if (rp::isExistPhotoDirectory(archiveType, (const char16*)((s32)fileNumber + 0x4C))) {
        __aeabi_memclr((void*)((s32)fileNumber + 0x7C), 0xE2);
        rp::collectPhotoDirectories((PhotoDirectoryFlags*)((s32)fileNumber + 0x7C), archiveType, isTwl);
        s32 isFirst = 1;
        field<u16>(fileNumber, 0x78) = start->mDirectoryIndex;
        s32 one = isFirst;
        field<u16>(fileNumber, 0x7A) = start->mFileIndex;
        for (;;) {
            u16 v10 = field<u16>(fileNumber, 0x78);
            s32 v11 = v10 + (v10 >> 0x1F >> 0x1D);
            s32 directoryMask = lsl(one, v10 - (v11 & ~7));
            s32 isUsed = field<u8>(fileNumber, (v11 >> 3) + 0x7C) & directoryMask;
            if (isUsed != 0) isUsed = 1;
            if ((isUsed ^ 1) != 0 || (field<u8>(v11 >> 3, (s32)fileNumber + 0xED) & directoryMask) != 0) {
                ((DcfNumber*)((s32)fileNumber + 0x74))->clear();
                ((DcfNumber*)((s32)fileNumber + 0x74))->setDirectoryIndex(field<u16>(fileNumber, 0x78));
                __aeabi_memclr((void*)((s32)fileNumber + 0x64), 0xD);
                rp::makePhotoDirectoryPath((const char16*)((s32)fileNumber + 0x28), 0x1E, archiveType, (DcfNumber*)((s32)fileNumber + 0x74), isTwl);
                ((PhotoDirectoryReader*)((s32)fileNumber + 4))->open(rp::getPhotoAllocator(), archiveType, (const char16*)((s32)fileNumber + 0x28), 0x1770);
                if (field<u8>(fileNumber, 0x8) != 0) {
                    while (((PhotoDirectoryReader*)((s32)fileNumber + 4))->readNext()) {
                        if (((PhotoDirectoryReader*)((s32)fileNumber + 4))->isFile()) {
                            const char16* entryName = ((PhotoDirectoryReader*)((s32)fileNumber + 4))->getEntryName();
                            s32 nameLength = al::getStringLength(entryName);
                            if (nameLength >= 8 && (nameLength < 9 || entryName[8] == 0x2E) && rp::parsePhotoFileNumber(entryName, (s32*)fileNumber)) {
                                s32 usedIndex = field<s32>(fileNumber, 0x0) - 1;
                                if ((u32)usedIndex <= 0x63) {
                                    s32 v36 = usedIndex + ((u32)(usedIndex >> 0x1F) >> 0x1D);
                                    field<u8>(fileNumber, (v36 >> 3) + 0x64) = field<u8>(fileNumber, (v36 >> 3) + 0x64) | lsl(one, usedIndex - (v36 & ~7));
                                }
                            }
                        }
                    }
                }
                ((PhotoDirectoryReader*)((s32)fileNumber + 4))->close();
                s32 v23 = field<u16>(fileNumber, 0x7A);
                s32 v24 = v23;
                s32 v25 = 0x63;
                if (v24 <= v25) {
                    for (;;) {
                        s32 v26 = v23 + ((u32)(v23 >> 0x1F) >> 0x1D);
                        s32 isFileUsed = field<u8>(fileNumber, (v26 >> 3) + 0x64) & lsl(one, v23 - (v26 & ~7));
                        if (isFileUsed != 0) isFileUsed = 1;
                        if (isFileUsed == 0) break;
                        v23++;
                        v24 = v23;
                        v25 = 0x63;
                        if (v24 > v25) goto L93;
                    }
                    outNumber->setDirectoryIndex(field<u16>(fileNumber, 0x78));
                    outNumber->setFileIndex(v23);
                    return true;
                }
            }
        L93:;
            if (isFirst != 0) {
                isFirst = 0;
            } else if (start->mDirectoryIndex == field<u16>(fileNumber, 0x78)) {
                break;
            }
            ((DcfNumber*)((s32)fileNumber + 0x78))->nextDirectory();
        }
        return false;
    }
    outNumber->mDirectoryIndex = start->mDirectoryIndex;
    outNumber->mFileIndex = start->mFileIndex;
    return true;
}

// The console's own memory has two directories for photos, one of them shared with the Nintendo DSi software: the number has to be free in both.
bool rp::findFreeDcfNumberInternal(DcfNumber* outNumber, DcfNumber* start)
{
    s32 fileNumber2;
    s32 fileNumber;
    s32 photoDirectoryReader[9];
    s32 directoryPath[15];
    s32 rootPath[11];
    s32 usedFilesTwl[4];
    s32 usedFiles[4];
    DcfNumber directoryNumber;
    DcfNumber current;
    PhotoDirectoryFlags photoDirectoryFlags2;
    PhotoDirectoryFlags photoDirectoryFlags;
    PhotoArchiveTwl* sPhotoArchiveTwl4;
    s32 fileIndex;
    PhotoAllocator* photoAllocator;
    s32 isExistTwl = 0;
    rp::makePhotoRootPath((const char16*)rootPath, 0x15, isExistTwl, isExistTwl);
    s32 isExist = rp::isExistPhotoDirectory(0, (const char16*)rootPath);
    PhotoArchiveTwl* sPhotoArchiveTwl2 = sPhotoArchiveTwl;
    s32 isTwlMounted = sPhotoArchiveTwl2->isMounted();
    if (isTwlMounted != 0) {
        rp::makePhotoRootPath((const char16*)rootPath, 0x15, 0, true);
        isExistTwl = rp::isExistPhotoDirectory(0, (const char16*)rootPath);
    }
    if ((isExist | isExistTwl) != 0) {
        __aeabi_memclr(&photoDirectoryFlags, 0xE2);
        __aeabi_memclr(&photoDirectoryFlags2, 0xE2);
        rp::collectPhotoDirectories(&photoDirectoryFlags, 0, false);
        PhotoArchiveTwl* sPhotoArchiveTwl3 = sPhotoArchiveTwl;
        s32 isTwlMounted2 = sPhotoArchiveTwl3->isMounted();
        if (isTwlMounted2 != 0) rp::collectPhotoDirectories(&photoDirectoryFlags2, 0, true);
        s32 isFirst = 1;
        current.mDirectoryIndex = start->mDirectoryIndex;
        s32 one = isFirst;
        current.mFileIndex = start->mFileIndex;
        for (;;) {
            u16 directoryIndex = current.mDirectoryIndex;
            s32 v23 = directoryIndex + (directoryIndex >> 0x1F >> 0x1D);
            s32 directoryMask = lsl(one, directoryIndex - (v23 & ~7));
            u8 isUsed = photoDirectoryFlags2.mIsUsed[(v23 >> 3)];
            s32 v25 = photoDirectoryFlags.mIsUsed[(v23 >> 3)] & directoryMask;
            s32 v26 = v25;
            if (v26 != 0) v25 = 1;
            s32 isTwlUsed = isUsed & directoryMask;
            if (isTwlUsed != 0) isTwlUsed = 1;
            s32 isUsable = v25 ^ 1;
            s32 isTwlUnused = isTwlUsed ^ 1;
            if (isUsable == 0 && (photoDirectoryFlags.mIsOwn[(v23 >> 3)] & directoryMask) != 0) isUsable = 1;
            if (isTwlUnused != 0) {
                if ((isUsable & isTwlUnused) == 0) goto L10A;
            } else if ((directoryMask & photoDirectoryFlags2.mIsOwn[(v23 >> 3)]) != 0) {
                if ((isUsable & 1) == 0) goto L10A;
            } else if ((isUsable & isTwlUnused) == 0) {
                goto L10A;
            }
            directoryNumber.clear();
            directoryNumber.setDirectoryIndex(current.mDirectoryIndex);
            __aeabi_memclr(usedFiles, 0xD);
            __aeabi_memclr(usedFilesTwl, 0xD);
            rp::makePhotoDirectoryPath((const char16*)directoryPath, 0x1E, 0, &directoryNumber, false);
            photoAllocator = rp::getPhotoAllocator();
            fileNumber = 0x1770;
            ((PhotoDirectoryReader*)photoDirectoryReader)->open(photoAllocator, 0, (const char16*)directoryPath, fileNumber);
            if (((PhotoDirectoryReader*)photoDirectoryReader)->mIsOpened) {
                while (((PhotoDirectoryReader*)photoDirectoryReader)->readNext()) {
                    if (((PhotoDirectoryReader*)photoDirectoryReader)->isFile()) {
                        const char16* entryName3 = ((PhotoDirectoryReader*)photoDirectoryReader)->getEntryName();
                        s32 nameLength = al::getStringLength(entryName3);
                        if (nameLength >= 8 && (nameLength < 9 || entryName3[8] == 0x2E) && rp::parsePhotoFileNumber(entryName3, &fileNumber)) {
                            s32 usedIndex = fileNumber - 1;
                            if ((u32)usedIndex <= 0x63) {
                                s32 v63 = usedIndex + ((u32)(usedIndex >> 0x1F) >> 0x1D);
                                field<u8>(usedFiles, (v63 >> 3)) = field<u8>(usedFiles, (v63 >> 3)) | lsl(one, usedIndex - (v63 & ~7));
                            }
                        }
                    }
                }
            }
            ((PhotoDirectoryReader*)photoDirectoryReader)->close();
            sPhotoArchiveTwl4 = sPhotoArchiveTwl;
            if (sPhotoArchiveTwl4->isMounted()) {
                rp::makePhotoDirectoryPath((const char16*)directoryPath, 0x1E, 0, &directoryNumber, true);
                PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
                fileNumber2 = 0x1770;
                ((PhotoDirectoryReader*)photoDirectoryReader)->open(photoAllocator2, 0, (const char16*)directoryPath, fileNumber2);
                if (((PhotoDirectoryReader*)photoDirectoryReader)->mIsOpened) {
                    while (((PhotoDirectoryReader*)photoDirectoryReader)->readNext()) {
                        if (((PhotoDirectoryReader*)photoDirectoryReader)->isFile()) {
                            const char16* entryName = ((PhotoDirectoryReader*)photoDirectoryReader)->getEntryName();
                            s32 nameLengthTwl = al::getStringLength(entryName);
                            if (nameLengthTwl >= 8 && (nameLengthTwl < 9 || entryName[8] == 0x2E) && rp::parsePhotoFileNumber(entryName, &fileNumber2)) {
                                s32 usedIndexTwl = fileNumber2 - 1;
                                if ((u32)usedIndexTwl <= 0x63) {
                                    s32 v57 = usedIndexTwl + ((u32)(usedIndexTwl >> 0x1F) >> 0x1D);
                                    field<u8>(usedFilesTwl, (v57 >> 3)) = field<u8>(usedFilesTwl, (v57 >> 3)) | lsl(one, usedIndexTwl - (v57 & ~7));
                                }
                            }
                        }
                    }
                }
                ((PhotoDirectoryReader*)photoDirectoryReader)->close();
            }
            fileIndex = current.mFileIndex;
            if (fileIndex <= 0x63) {
                for (;;) {
                    s32 v47 = fileIndex + ((u32)(fileIndex >> 0x1F) >> 0x1D);
                    s32 fileMask = lsl(one, fileIndex - (v47 & ~7));
                    if ((field<u8>(usedFiles, (v47 >> 3)) & fileMask) == 0 && (fileMask & field<u8>(usedFilesTwl, (v47 >> 3))) == 0) break;
                    fileIndex++;
                    if (fileIndex > 0x63) goto L10A;
                }
                outNumber->setDirectoryIndex(current.mDirectoryIndex);
                outNumber->setFileIndex(fileIndex);
                return true;
            }
        L10A:;
            if (isFirst != 0) {
                isFirst = 0;
            } else if (start->mDirectoryIndex == current.mDirectoryIndex) {
                return false;
            }
            current.nextDirectory();
        }
        outNumber->setDirectoryIndex(current.mDirectoryIndex);
        outNumber->setFileIndex(fileIndex);
    } else {
        outNumber->mDirectoryIndex = start->mDirectoryIndex;
        outNumber->mFileIndex = start->mFileIndex;
    }
    return true;
}

// Type 4 is a flat picture, 5 one with both eyes; bit 7 of the category says so, too.
void PhotoWriteParam::setStereo(bool isStereo)
{
    PhotoMakerNote* makerNote = mMakerNote;
    s32 category = makerNote->getCategory();
    if (!isStereo) {
        makerNote->mType = 4;
        makerNote->setCategory(category & 0x7F);
        return;
    }
    makerNote->mType = 5;
    makerNote->setCategory((u8)category | 128);
}

void PhotoMakerNote::setCategory(s32 category)
{
    mCategory = mCategory & (s32)0xF0000FFF | category << 0xC;
}

s32 PhotoMakerNote::getCategory()
{
    return mCategory << 0xC >> 0x18;
}
