#include "System/PhotoNumberArray.hpp"

#include "Layout/PhotoNumberSort.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/S_003D7C0C.hpp"
#include "Library/Crt/WideString.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/FileBaseSetPosition.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RomFileStream.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoArchiveInternal.hpp"
#include "System/PhotoArchiveSdmc.hpp"
#include "System/PhotoArchiveTwl.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoDirectoryReader.hpp"
#include "System/PhotoError.hpp"
#include "System/PhotoFaceList.hpp"
#include "System/PhotoFileListEntryPath.hpp"
#include "System/PhotoFileProperty.hpp"
#include "System/PhotoFileReader.hpp"
#include "System/PhotoFileUtil.hpp"
#include "System/PhotoHeaderReader.hpp"
#include "System/PhotoJpegReader.hpp"
#include "System/PhotoMpoReader.hpp"
#include "System/PhotoPath.hpp"
#include "System/PhotoPictureWriter.hpp"
#include "System/PhotoTime.hpp"
#include "System/PhotoWriteParamSave.hpp"
#include "Types.hpp"
#include "Unsorted/PhotoInfoEntry.hpp"

extern bool sIsPhotoIndexDirectoryPathMade;
extern const char16* sPhotoIndexDirectory;
extern char16 sPhotoIndexDirectoryPathTwl[40];
extern char16 sPhotoIndexDirectoryPathSdmc[40];

void PhotoFileNumberArray::collectByTypes(s32 archiveType, const char16* path, s32 fileTypeBits)
{
    s32 reader[9];
    bool v26;
    s32 fileType;
    u32* end = mEnd;
    s32 v = (s32)((u8*)end + -(s32)mBegin);
    if (0 < (u32)(v >> 2)) {
        mEnd = &end[(v >> 2) * -1];
        shrink();
    }
    mMinCapacity = 0x64;
    if ((u32)mCapacity < 0x64) reallocate(0x64);
    shrink();
    ((PhotoDirectoryReader*)reader)->open(rp::getPhotoAllocator(), archiveType, path, 0x1770);
    if (((PhotoDirectoryReader*)reader)->mIsOpened) {
        bool v9 = ((PhotoDirectoryReader*)reader)->readNext();
        if (v9) {
            do {
                bool v11 = ((PhotoDirectoryReader*)reader)->isFile();
                if (v11) {
                    const char16* entryName = ((PhotoDirectoryReader*)reader)->getEntryName();
                    s32 nameLength = al::getStringLength(entryName);
                    if (nameLength >= 8 && wcsncmp(entryName, sPhotoFileNamePrefix, 4) == 0) {
                        const char16* digit = &entryName[4];
                        s32 i = 4;
                        s32 number = 0;
                        for (;;) {
                            i--;
                            if (i < 0) break;
                            char16 p2 = *digit;
                            if (p2 == 0) break;
                            if ((u32)(p2 - 0x30) >= 0xA) goto LAC;
                            digit = &digit[1];
                            number = p2 + number * 0xA - 0x30;
                        }
                        bool v16 = rp::isValidPhotoFileIndex(number - 1);
                        if (v16) {
                            s32 j = 0;
                            for (;;) {
                                if ((fileTypeBits & lsl(1, j)) != 0) {
                                    fileType = (u8)j;
                                    s32 cPhotoExtensionLengths2 = cPhotoExtensionLengths[fileType];
                                    if (cPhotoExtensionLengths2 + 8 == nameLength && wcsncmp(&entryName[nameLength + cPhotoExtensionLengths2 * -1], sPhotoExtensions[fileType], cPhotoExtensionLengths2) == 0) break;
                                }
                                j++;
                                if (j >= 4) goto LAC;
                            }
                            u32* begin = mBegin;
                            u32* end2 = mEnd;
                            if (end2 != begin) {
                                while ((s32)(*begin & 0x3FFF) != number) {
                                    begin = &begin[1];
                                    if (end2 == begin) goto L7E;
                                }
                                u32 begin2 = *begin;
                                if (1 == (s32)(begin2 << 0xF >> 0x1D)) *begin = begin2 & ~0x1C000 | 0x1C000 & fileType << 0xE;
                            }
                        L7E:;
                            u32* end3 = mEnd;
                            if (end3 == begin) {
                                s32 element = number & 0x3FFF | 0x1C000 & fileType << 0xE;
                                s32 v20 = (s32)((u8*)end3 + -(s32)mBegin);
                                if ((u32)((v20 >> 2) + 1) > (u32)mCapacity) reallocate((v20 >> 2) + 1);
                                s32 v23 = (s32)((u8*)mEnd + -(s32)mBegin);
                                s32 v24 = (v23 >> 2) - (v20 >> 2);
                                if (v23 >> 2 != v20 >> 2) {
                                    s32 k = 0;
                                    do {
                                        u32* begin3 = mBegin;
                                        v24--;
                                        s32 v25 = k + ((s32)((u8*)mEnd + -(s32)begin3) >> 2);
                                        k--;
                                        begin3[v25] = begin3[v25 - 1];
                                    } while (v24 != 0);
                                }
                                mEnd = &mEnd[1];
                                mBegin[(v20 >> 2)] = element;
                            }
                        }
                    }
                }
            LAC:;
                v26 = ((PhotoDirectoryReader*)reader)->readNext();
            } while (v26);
        }
        u32* begin4 = mBegin;
        u32* end4 = mEnd;
        if (begin4 != end4) {
            rp::introSortPhotoFileNumbers(begin4, end4, (s32)((u8*)end4 + -(s32)begin4) >> 2);
            if (16 >= (s32)((u8*)end4 + -(s32)begin4) >> 2) {
                u32* p3 = &begin4[1];
                while (p3 != end4) {
                    u32 p32 = *p3;
                    u32* p4 = p3;
                    s32 v30 = (p32 & 0x3FFF) >= (*begin4 & 0x3FFF) ? 0 : 1;
                    if (v30 == 0) {
                        u32* p5 = p4;
                        for (;;) {
                            u32 p52 = p5[-1];
                            p5 = &p5[-1];
                            if ((p32 & 0x3FFF) >= (p52 & 0x3FFF)) break;
                            *p4 = p52;
                            p4 = p5;
                        }
                        *p4 = p32;
                    } else {
                        u32* p6 = p4;
                        u32* p7 = &p4[1];
                        s32 v31 = (s32)((u8*)p4 + -(s32)begin4);
                        if (v31 >> 2 > 0) {
                            if (v31 << 0x1D < 0) {
                                u32 p62 = p6[-1];
                                p6 = &p6[-1];
                                p7[-1] = p62;
                                p7 = &p7[-1];
                            }
                            s32 v32 = v31 >> 3;
                            if (v32 != 0) {
                                do {
                                    v32--;
                                    p7[-1] = p6[-1];
                                    u32 p63 = p6[-2];
                                    p6 = &p6[-2];
                                    p7[-2] = p63;
                                    p7 = &p7[-2];
                                } while (v32 != 0);
                            }
                        }
                        *begin4 = p32;
                    }
                    p3 = &p3[1];
                }
            } else {
                u32* p8 = &begin4[1];
                do {
                    u32 p82 = *p8;
                    u32* p9 = p8;
                    s32 v33 = (p82 & 0x3FFF) >= (*begin4 & 0x3FFF) ? 0 : 1;
                    if (v33 == 0) {
                        u32* p10 = p9;
                        for (;;) {
                            u32 p102 = p10[-1];
                            p10 = &p10[-1];
                            if ((p82 & 0x3FFF) >= (p102 & 0x3FFF)) break;
                            *p9 = p102;
                            p9 = p10;
                        }
                        *p9 = p82;
                    } else {
                        u32* p11 = p9;
                        u32* p12 = &p9[1];
                        s32 v34 = (s32)((u8*)p9 + -(s32)begin4);
                        if (v34 >> 2 > 0) {
                            if (v34 << 0x1D < 0) {
                                u32 p112 = p11[-1];
                                p11 = &p11[-1];
                                p12[-1] = p112;
                                p12 = &p12[-1];
                            }
                            s32 v35 = v34 >> 3;
                            if (v35 != 0) {
                                do {
                                    v35--;
                                    p12[-1] = p11[-1];
                                    u32 p113 = p11[-2];
                                    p11 = &p11[-2];
                                    p12[-2] = p113;
                                    p12 = &p12[-2];
                                } while (v35 != 0);
                            }
                        }
                        *begin4 = p82;
                    }
                    p8 = &p8[1];
                } while (p8 != &begin4[16]);
                u32* p13 = &begin4[16];
                while (p13 != end4) {
                    u32 p132 = *p13;
                    u32* p14 = p13;
                    u32* p15 = p13;
                    for (;;) {
                        u32 p152 = p15[-1];
                        p15 = &p15[-1];
                        if ((p132 & 0x3FFF) >= (p152 & 0x3FFF)) break;
                        *p14 = p152;
                        p14 = p15;
                    }
                    p13 = &p13[1];
                    *p14 = p132;
                }
            }
        }
    }
    ((PhotoDirectoryReader*)reader)->close();
}

void PhotoFileNumberArray::collectByType(s32 archiveType, const char16* path, s32 fileType, bool isTwl)
{
    collectByTypes(archiveType, path, (u8)lsl(1, fileType));
}

PhotoError rp::writePhotoJpg(s32 archiveType, PhotoInfo* photoInfo, void* data, u32 dataSize)
{
    PhotoInfo photoInfo2;
    PhotoTime now;
    u32 b1020;
    void* b101c;
    DcfNumber dcfNumber;
    s32 twlWriter[22];
    s32 writer[9];
    new (writer) PhotoPictureWriter(rp::getPhotoFileAllocator(), archiveType, photoInfo, false, data, dataSize);
    PhotoError error = ((PhotoPictureWriter*)writer)->writePicture();
    if ((error | archiveType) == 0) {
        PhotoArchiveTwl* sPhotoArchiveTwl2 = sPhotoArchiveTwl;
        if (sPhotoArchiveTwl2->isMounted()) {
            b101c = NULL;
            b1020 = 0;
            now.setNow();
            if (rp::createPhotoTwl(&b101c, &b1020, data, dataSize, &now)) {
                memcpy(&photoInfo2, photoInfo, 0x50);
                field<s32>(&dcfNumber, 0x0) = photoInfo2.getNumber();
                photoInfo2.setDirectory(&dcfNumber, true);
                photoInfo2.setExtensionByType(1);
                PhotoAllocator* photoAllocator = rp::getPhotoFileAllocator();
                new (twlWriter) PhotoPictureWriter(photoAllocator, archiveType, &photoInfo2, true, b101c, b1020);
                ((PhotoPictureWriter*)twlWriter)->writePicture();
            }
            if (b101c) {
                PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
                nn::fnd::IAllocator* allocator = photoAllocator2->mAllocator;
                vcall<void>(allocator, 0x4, (s32)b101c);
            }
        }
    }
    if (error != cPhotoError_None) rp::deletePhotoWithTwl(archiveType, photoInfo, true);
    return error;
}

void PhotoDirectoryNumberArray::collect(s32 archiveType, const char16* path)
{
    s32 reader[9];
    s32* end = mEnd;
    s32 v = (s32)((u8*)end + -(s32)mBegin);
    if (0 < (u32)(v >> 2)) {
        mEnd = &end[(v >> 2) * -1];
        shrink();
    }
    mMinCapacity = 0x384;
    if ((u32)mCapacity < 0x384) reallocate(0x384);
    shrink();
    ((PhotoDirectoryReader*)reader)->open(rp::getPhotoAllocator(), archiveType, path, 0x3E8);
    if (((PhotoDirectoryReader*)reader)->mIsOpened) {
        s32 suffix = field<s32>(0 == 0 ? (void*)&sPhotoDirectorySuffix : (void*)&sPhotoDirectorySuffixTwl, 0x0);
    L2D:;
        for (;;) {
            bool v10 = ((PhotoDirectoryReader*)reader)->readNext();
            if (!v10) break;
            bool v21 = ((PhotoDirectoryReader*)reader)->isDirectory();
            if (v21) {
                const char16* entryName = ((PhotoDirectoryReader*)reader)->getEntryName();
                const char16* digit = entryName;
                s32 nameLength = al::getStringLength(entryName);
                if (nameLength == 8 && wcsncmp(&digit[3], (const char16*)suffix, 5) == 0) {
                    s32 i = 3;
                    s32 number = 0;
                    for (;;) {
                        i--;
                        if (i < 0) break;
                        char16 p152 = *digit;
                        if (p152 == 0) break;
                        if ((u32)(p152 - 0x30) >= 0xA) goto L2D;
                        digit = &digit[1];
                        number = p152 + number * 0xA - 0x30;
                    }
                    bool v26 = rp::isValidPhotoDirectoryIndex(number - 0x64);
                    if (v26) {
                        s32 v27 = (s32)((u8*)mEnd + -(s32)mBegin);
                        if ((u32)((v27 >> 2) + 1) > (u32)mCapacity) reallocate((v27 >> 2) + 1);
                        s32 v30 = (s32)((u8*)mEnd + -(s32)mBegin);
                        s32 v31 = (v30 >> 2) - (v27 >> 2);
                        if (v30 >> 2 != v27 >> 2) {
                            s32 j = 0;
                            do {
                                s32* begin2 = mBegin;
                                v31--;
                                s32 v32 = ((s32)((u8*)mEnd + -(s32)begin2) >> 2) - j;
                                j++;
                                begin2[v32] = begin2[v32 - 1];
                            } while (v31 != 0);
                        }
                        mEnd = &mEnd[1];
                        mBegin[(v27 >> 2)] = number;
                    }
                }
            }
        }
        s32* begin = mBegin;
        s32* end2 = mEnd;
        if (begin != end2) {
            rp::introSortPhotoDirectoryNumbers(begin, end2, (s32)((u8*)end2 + -(s32)begin) >> 2);
            if (16 >= (s32)((u8*)end2 + -(s32)begin) >> 2) {
                s32* p = &begin[1];
                while (p != end2) {
                    s32 p2 = *p;
                    s32* p3 = p;
                    s32 v14 = *begin <= p2 ? 0 : 1;
                    if (v14 == 0) {
                        s32* p4 = p3;
                        for (;;) {
                            s32 p42 = p4[-1];
                            p4 = &p4[-1];
                            if (p42 <= p2) break;
                            *p3 = p42;
                            p3 = p4;
                        }
                        *p3 = p2;
                    } else {
                        s32* p5 = p3;
                        s32* p6 = &p3[1];
                        s32 v15 = (s32)((u8*)p3 + -(s32)begin);
                        if (v15 >> 2 > 0) {
                            if (v15 << 0x1D < 0) {
                                s32 p52 = p5[-1];
                                p5 = &p5[-1];
                                p6[-1] = p52;
                                p6 = &p6[-1];
                            }
                            s32 v16 = v15 >> 3;
                            if (v16 != 0) {
                                do {
                                    v16--;
                                    p6[-1] = p5[-1];
                                    s32 p53 = p5[-2];
                                    p5 = &p5[-2];
                                    p6[-2] = p53;
                                    p6 = &p6[-2];
                                } while (v16 != 0);
                            }
                        }
                        *begin = p2;
                    }
                    p = &p[1];
                }
            } else {
                s32* p7 = &begin[1];
                do {
                    s32 p72 = *p7;
                    s32* p8 = p7;
                    s32 v17 = *begin <= p72 ? 0 : 1;
                    if (v17 == 0) {
                        s32* p9 = p8;
                        for (;;) {
                            s32 p92 = p9[-1];
                            p9 = &p9[-1];
                            if (p92 <= p72) break;
                            *p8 = p92;
                            p8 = p9;
                        }
                        *p8 = p72;
                    } else {
                        s32* p10 = p8;
                        s32* p11 = &p8[1];
                        s32 v18 = (s32)((u8*)p8 + -(s32)begin);
                        if (v18 >> 2 > 0) {
                            if (v18 << 0x1D < 0) {
                                s32 p102 = p10[-1];
                                p10 = &p10[-1];
                                p11[-1] = p102;
                                p11 = &p11[-1];
                            }
                            s32 v19 = v18 >> 3;
                            if (v19 != 0) {
                                do {
                                    v19--;
                                    p11[-1] = p10[-1];
                                    s32 p103 = p10[-2];
                                    p10 = &p10[-2];
                                    p11[-2] = p103;
                                    p11 = &p11[-2];
                                } while (v19 != 0);
                            }
                        }
                        *begin = p72;
                    }
                    p7 = &p7[1];
                } while (p7 != &begin[16]);
                s32* p12 = &begin[16];
                while (p12 != end2) {
                    s32 p122 = *p12;
                    s32* p13 = p12;
                    s32* p14 = p12;
                    for (;;) {
                        s32 p142 = p14[-1];
                        p14 = &p14[-1];
                        if (p142 <= p122) break;
                        *p13 = p142;
                        p13 = p14;
                    }
                    p12 = &p12[1];
                    *p13 = p122;
                }
            }
        }
    }
    ((PhotoDirectoryReader*)reader)->close();
}

// Leaves 3654 blocks of the console's own memory free.
s64 rp::getPhotoFreeSize(s32 archiveType, bool isTwl)
{
    s32 blockSize;
    s32 freeBlockNum[2];
    s32 totalBlockNum[2];
    s64 q1;
    s64 q2;
    if (archiveType != 0) {
        if (archiveType == 1) {
            PhotoArchiveSdmc* sPhotoArchiveSdmc2 = sPhotoArchiveSdmc;
            q1 = sPhotoArchiveSdmc2->getFreeSize();
            s64 freeSize = (s32)q1;
            s32 freeSize2 = (s32)(q1 >> 32);
            return join(freeSize, freeSize2);
        }
    } else {
        if (isTwl) {
            PhotoArchiveTwl* sPhotoArchiveTwl2 = sPhotoArchiveTwl;
            q2 = sPhotoArchiveTwl2->getFreeSize();
            s64 freeSize7 = (s32)q2;
            s32 freeSize8 = (s32)(q2 >> 32);
            return join(freeSize7, freeSize8);
        }
        if (sPhotoArchiveInternal->getSize((s64*)totalBlockNum, (s64*)freeBlockNum, &blockSize)) {
            s32 v = field<s32>(freeBlockNum, 0x0);
            s32 v2 = field<s32>(freeBlockNum, 0x4) - (((u32)(v - 0xE46) < (u32)-0xE46) ^ 1);
            s32 freeBlockNum2 = v - 0xE46;
            s32 v4 = v2;
            s32 v5 = (s32)((join(v2, 0) + join(-1, 0) + join(((u32)(v - 0xE46) >= 0), 0)) >> 32);
            s32 v6 = v2 - (((u32)(v - 0xE46) >= 0) ^ 1);
            s32 blockSize2 = blockSize;
            if (v6 < 0) freeBlockNum2 = 0;
            s32 v7 = freeBlockNum2;
            if (v6 < 0) v4 = 0;
            return join((s32)((s64)((u64)(u32)blockSize2 * (u32)v7)), blockSize2 * v4 + ((blockSize2 >> 0x1F) * v7 + (s32)(((s64)((u64)(u32)blockSize2 * (u32)v7)) >> 32)));
        }
    }
    return join(0, 0);
}

// HNI_ and four digits.
void rp::formatPhotoFileName(const char16* outName, s32 maxLength, DcfNumber* number)
{
    swprintf(outName, maxLength, L"%ls%04d", sPhotoFileNamePrefix, number->mFileIndex + 1);
}

bool rp::findPhotoFileAttributes(PhotoFileAttributes* outAttributes, s32 archiveType, const char16* path, bool isDirectory)
{
    s32 reader[9];
    s32 v8;
    s32 v9;
    const char16* entry;
    s32 isFound = 0;
    s32 pathSize = al::getStringLength(path) + 1;
    PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
    nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
    const char16* parentPath = (const char16*)vcall<s32>(allocator, 0x0, pathSize << 1, 4);
    s32 slashIndex = al::getStringLength(path) - 1;
    s32 v7 = slashIndex + 2;
    s32 i = 1;
    if (v7 > 1) {
        do {
            v8 = path[slashIndex];
            v9 = 0x2F;
            if (v8 != v9) {
                slashIndex--;
                i++;
                v8 = i;
                v9 = v7;
            }
        } while (v8 < v9);
    }
    if (slashIndex >= 0) {
        wmemcpy(parentPath, path, slashIndex);
        ((char16*)parentPath)[slashIndex] = 0;
    }
    const char16* name = &path[al::getStringLength(parentPath) + 1];
    ((PhotoDirectoryReader*)reader)->open(rp::getPhotoAllocator(), archiveType, parentPath, 0x1770);
    if (((PhotoDirectoryReader*)reader)->mIsOpened && ((PhotoDirectoryReader*)reader)->readNext()) {
        for (;;) {
            entry = ((PhotoDirectoryReader*)reader)->getEntryName();
            if (((PhotoDirectoryReader*)reader)->isDirectory() == isDirectory) {
                const char16* entryPos = entry;
                const char16* namePos = name;
                for (;;) {
                    s32 p52 = *entryPos;
                    if (p52 == 0) break;
                    s32 p62 = *namePos;
                    if (p62 == 0) break;
                    if ((u32)(p52 - 0x41) <= 0x19) p52 += 32;
                    if ((u32)(p62 - 0x41) <= 0x19) p62 += 32;
                    if ((u16)p52 != (u16)p62) break;
                    entryPos = &entryPos[1];
                    namePos = &namePos[1];
                }
                s32 p53 = *entryPos;
                if ((u32)(p53 - 0x41) <= 0x19) p53 += 32;
                s32 v15 = (u16)p53;
                s32 p63 = *namePos;
                if ((u32)(p63 - 0x41) <= 0x19) p63 += 32;
                if (v15 == (u16)p63) break;
            }
            if (!((PhotoDirectoryReader*)reader)->readNext()) goto L7A;
        }
        outAttributes->mIsDirectory = field<u8>(entry, 0x21C);
        outAttributes->mIsHidden = field<u8>(entry, 0x21D);
        outAttributes->mIsArchive = field<u8>(entry, 0x21E);
        outAttributes->mIsReadOnly = field<u8>(entry, 0x21F);
        if (archiveType != 1) {
            bool isDirectory2 = outAttributes->mIsDirectory;
            outAttributes->mIsHidden = false;
            outAttributes->mIsArchive = false;
            outAttributes->mIsReadOnly = false;
            outAttributes->mIsDirectory = isDirectory2;
        }
        isFound = 1;
    }
L7A:;
    PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
    nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
    vcall<void>(allocator2, 0x4, (s32)parentPath);
    ((PhotoDirectoryReader*)reader)->close();
    return isFound;
}

bool rp::isFreePhotoNumber(s32 archiveType, DcfNumber* number, bool isTwl)
{
    s32 directoryNumber[21];
    rp::makePhotoDirectoryPath((const char16*)((s32)directoryNumber + 0x18), 0x1E, archiveType, number, isTwl);
    if (!rp::isExistPhotoDirectory(archiveType, (const char16*)((s32)directoryNumber + 0x18))) {
        s32 isFree = 1;
        rp::makePhotoRootPath((const char16*)((s32)directoryNumber + 0x28), 0x15, archiveType, isTwl);
        ((PhotoDirectoryReader*)((s32)directoryNumber + 4))->open(rp::getPhotoAllocator(), archiveType, (const char16*)((s32)directoryNumber + 0x28), 0x3E8);
        if (field<u8>(directoryNumber, 0x8) != 0 && ((PhotoDirectoryReader*)((s32)directoryNumber + 4))->readNext()) {
            for (;;) {
                if (((PhotoDirectoryReader*)((s32)directoryNumber + 4))->isDirectory()) {
                    const char16* entryName = ((PhotoDirectoryReader*)((s32)directoryNumber + 4))->getEntryName();
                    if (al::getStringLength(entryName) == 8 && rp::parsePhotoDirectoryNumber(entryName, (s32*)directoryNumber) && number->mDirectoryIndex + 0x64 == field<s32>(directoryNumber, 0x0)) break;
                }
                if (!((PhotoDirectoryReader*)((s32)directoryNumber + 4))->readNext()) goto L43;
            }
            isFree = 0;
        }
    L43:;
        ((PhotoDirectoryReader*)((s32)directoryNumber + 4))->close();
        if (isFree == 0) return false;
    }
    rp::makePhotoDirectoryPath((const char16*)((s32)directoryNumber + 0x18), 0x1E, archiveType, number, isTwl);
    if (!rp::isExistPhotoDirectory(archiveType, (const char16*)((s32)directoryNumber + 0x18)) || rp::isFreePhotoFile(archiveType, number, isTwl)) return true;
    return false;
}

bool rp::createPhotoTwlNow(void** outData, u32* outSize, void* data, u32 dataSize)
{
    PhotoTime now;
    now.setNow();
    return rp::createPhotoTwl(outData, outSize, data, dataSize, &now);
}

// Three digits and NIN03, or NIN02 for Nintendo DSi software.
void rp::formatPhotoDirectoryName(const char16* outName, s32 maxLength, DcfNumber* number, bool isTwl)
{
    swprintf(outName, maxLength, L"%03d%ls", number->mDirectoryIndex + 0x64, field<s32>(!isTwl ? (void*)&sPhotoDirectorySuffix : (void*)&sPhotoDirectorySuffixTwl, 0x0));
}

s32 rp::makePhotoDirectoryPath(const char16* outPath, s32 maxLength, s32 archiveType, PhotoInfo* photoInfo, bool isTwl)
{
    s32 rootLength = rp::makePhotoRootPath(outPath, maxLength, archiveType, isTwl);
    wcscpy(&outPath[rootLength], L"/");
    return photoInfo->copyDirectoryName(&outPath[rootLength + 1]) + rootLength + 1;
}

s32 rp::calcPhotoNumLeft(s32 archiveType, u32 photoSize, bool isTwl)
{
    return rp::calcPhotoNumLeftInSize(archiveType, rp::getPhotoFreeSize(archiveType, isTwl), photoSize, isTwl);
}

// The four digits at the end, or -1.
s32 rp::parsePhotoFileName(const char* name)
{
    s32 number;
    if (*name != 0 && name[1] != 0 && name[2] != 0) {
        s32 name2 = name[3];
        s32 v = name2;
        s32 v2 = 0;
        if (v != v2) {
            name2 = (s8)name[4];
            v = name2 - 0x30;
            v2 = 0xA;
        }
        if ((u32)v < (u32)v2) {
            s32 name3 = (s8)name[5];
            s32 v3 = name2 - 0x30;
            if ((u32)(name3 - 0x30) < 0xA) {
                s32 v4 = v3 * 0xA + name3 - 0x30;
                s32 name4 = (s8)name[6];
                if ((u32)(name4 - 0x30) < 0xA) {
                    s32 name5 = (s8)name[7];
                    s32 v5 = v4 * 0xA + name4 - 0x30;
                    if ((u32)(name5 - 0x30) < 0xA) {
                        number = name5 + v5 * 0xA - 0x30;
                        return number;
                    }
                }
            }
        }
    }
    number = -1;
    return number;
}

s32 rp::parsePhotoFileName(const char16* name)
{
    s32 number;
    if (*name != 0 && name[1] != 0 && name[2] != 0) {
        char16 name2 = name[3];
        s32 v = name2;
        s32 v2 = 0;
        if (v != v2) {
            name2 = name[4];
            v = name2 - 0x30;
            v2 = 0xA;
        }
        if ((u32)v < (u32)v2) {
            char16 name3 = name[5];
            s32 v3 = name2 - 0x30;
            if ((u32)(name3 - 0x30) < 0xA) {
                s32 v4 = v3 * 0xA + name3 - 0x30;
                char16 name4 = name[6];
                if ((u32)(name4 - 0x30) < 0xA) {
                    char16 name5 = name[7];
                    s32 v5 = v4 * 0xA + name4 - 0x30;
                    if ((u32)(name5 - 0x30) < 0xA) {
                        number = name5 + v5 * 0xA - 0x30;
                        return number;
                    }
                }
            }
        }
    }
    number = -1;
    return number;
}

bool rp::isFreePhotoFile(s32 archiveType, DcfNumber* number, bool isTwl)
{
    s32 b90[6];
    s32 path[22];
    s32 v22;
    s32 isExist;
    field<s32>(b90, 0x0) = isTwl;
    wcscpy((const char16*)((s32)path + (rp::makePhotoDirectoryPath((const char16*)path, 0x2C, archiveType, number, field<s32>(b90, 0x0)) << 1)), L"/");
    s32 directoryLength = al::getStringLength((const char16*)path);
    field<s32>(b90, 0x0) = number->mFileIndex + 1;
    swprintf((const char16*)((s32)path + (directoryLength << 1)), 0x2C - directoryLength, L"%ls%04d", sPhotoFileNamePrefix, field<s32>(b90, 0x0));
    s32 i = 0;
    s32 v8 = i;
    const char16* p2 = (const char16*)((s32)path + (al::getStringLength((const char16*)path) << 1));
    do {
        s32 fileType = (u8)i;
        if (fileType != 0) {
            wcscpy(p2, sPhotoExtensions[fileType]);
            field<s32>(b90, 0x4) = v8;
            field<s32>(b90, 0x8) = v8;
            field<s32>(b90, 0xC) = v8;
            field<s32>(b90, 0x10) = v8;
            field<s32>(b90, 0x14) = v8;
            S_003D7C0C* s_003D7C0C = data_003D7C0C;
            field<s32>(b90, 0x0) = (s32)s_003D7C0C;
            field<s32>(b90, field<s32>(s_003D7C0C, -0x30)) = data_003D7C18;
            field<s32>(b90, 0x10) = v8;
            field<s32>(b90, 0x14) = v8;
            field<s32>(b90, 0x8) = v8;
            field<s32>(b90, 0xC) = v8;
            s32 openResult = ((nn::fs::FileBase*)((s32)b90 + 4))->tryOpen((const char16*)path, 1);
            if ((openResult >> 0x1F) + 1 == 0) {
                if (archiveType == 0) {
                    rp::handlePhotoResult(openResult);
                    isExist = (openResult >> 0x1F) + 1;
                    if ((field<s32>(b90, 0x4) & ~1) == 0) goto L4F;
                } else {
                    isExist = (openResult >> 0x1F) + 1;
                    if ((field<s32>(b90, 0x4) & ~1) == 0) goto L4F;
                }
            } else {
                s32 v16 = ((u32)((openResult >> 0x1F) + 1) < (u32)1);
                s32 v17 = field<s32>(b90, 0x4) & ~1;
                if (v17 == 0) {
                    isExist = (openResult >> 0x1F) + 1;
                    if ((field<s32>(b90, 0x4) & ~1) == 0) goto L4F;
                } else {
                    nn::fs::closeFile((void*)(field<s32>(b90, 0x4) & ~1));
                    field<s32>(b90, 0x4) = v8;
                    isExist = (openResult >> 0x1F) + 1;
                    if ((field<s32>(b90, 0x4) & ~1) == 0) goto L4F;
                }
            }
            nn::fs::closeFile((void*)(field<s32>(b90, 0x4) & ~1));
            field<s32>(b90, 0x4) = v8;
        L4F:;
            if (isExist != 0) return false;
        }
        i++;
        v22 = i;
    } while (v22 < 4);
    return true;
}

bool rp::isExistPhotoRootDirectory(s32 archiveType)
{
    s32 rootPath[11];
    if (archiveType != 0) {
        if (archiveType != 1) return false;
        rp::makePhotoRootPath((const char16*)rootPath, 0x15, archiveType, false);
        return rp::isExistPhotoDirectory(archiveType, (const char16*)rootPath);
    }
    s32 isTwlExist = 0;
    rp::makePhotoRootPath((const char16*)rootPath, 0x15, archiveType, isTwlExist);
    s32 isExist = rp::isExistPhotoDirectory(archiveType, (const char16*)rootPath);
    PhotoArchiveTwl* sPhotoArchiveTwl2 = sPhotoArchiveTwl;
    if (sPhotoArchiveTwl2->isMounted()) {
        rp::makePhotoRootPath((const char16*)rootPath, 0x15, archiveType, true);
        isTwlExist = rp::isExistPhotoDirectory(archiveType, (const char16*)rootPath);
    }
    return isExist | isTwlExist;
}

const char16* rp::getPhotoIndexDirectoryPath(s32 archiveType)
{
    if (!sIsPhotoIndexDirectoryPathMade) {
        PhotoArchiveTwl* sPhotoArchiveTwl2 = sPhotoArchiveTwl;
        bool isMounted = sPhotoArchiveTwl2->isMounted();
        if (!isMounted) {
            sPhotoIndexDirectoryPathTwl[0] = isMounted;
        } else {
            if (!sIsPhotoTwlRootPathMade) {
                wcscpy(&sPhotoTwlRootPath[0], sPhotoTwlArchiveName16);
                wcscat(&sPhotoTwlRootPath[0], L":/");
                sIsPhotoTwlRootPathMade = true;
            }
            wcscpy(&sPhotoIndexDirectoryPathTwl[0], &sPhotoTwlRootPath[0]);
            s32 twlRootLength = rp::getPhotoTwlRootLength();
            wcscpy(&sPhotoIndexDirectoryPathTwl[twlRootLength], sPhotoIndexDirectory);
        }
        if (!sIsPhotoSdmcRootPathMade) {
            wcscpy(&sPhotoSdmcRootPath[0], sPhotoSdmcArchiveName16);
            wcscat(&sPhotoSdmcRootPath[0], L":/");
            sIsPhotoSdmcRootPathMade = true;
        }
        wcscpy(&sPhotoIndexDirectoryPathSdmc[0], &sPhotoSdmcRootPath[0]);
        s32 sdmcRootLength = rp::getPhotoSdmcRootLength();
        wcscpy(&sPhotoIndexDirectoryPathSdmc[sdmcRootLength], sPhotoIndexDirectory);
        sIsPhotoIndexDirectoryPathMade = true;
    }
    if (archiveType == 0) return &sPhotoIndexDirectoryPathTwl[0];
    return archiveType == 1 ? &sPhotoIndexDirectoryPathSdmc[0] : L"";
}

bool PhotoInfoEntry::setByFile(s32 archiveType, PhotoInfo* photoInfo, bool isTwl)
{
    s32 jpegReader[26];
    s32 mpoReader[27];
    s32 headerReader[16];
    new (headerReader) PhotoHeaderReader(rp::getPhotoAllocator(), archiveType, photoInfo, isTwl);
    if (((PhotoHeaderReader*)headerReader)->readHeader() == cPhotoError_None) {
        if (photoInfo->getFileType() != 1) {
            if (photoInfo->getFileType() == 2) {
                new (mpoReader) PhotoMpoReader((void*)field<s32>(headerReader, 0x14), field<s32>(headerReader, 0x18));
                if (((PhotoMpoReader*)mpoReader)->readHeader()) {
                    setByPicture((PhotoJpegReader*)mpoReader);
                    (((PhotoMpoReader*)(PhotoMpoReader*)mpoReader))->PhotoMpoReader::~PhotoMpoReader();
                    (((PhotoFileReader*)(PhotoFileReader*)headerReader))->PhotoFileReader::~PhotoFileReader();
                    return true;
                }
                (((PhotoMpoReader*)(PhotoMpoReader*)mpoReader))->PhotoMpoReader::~PhotoMpoReader();
            }
        } else {
            new (jpegReader) PhotoJpegReader((void*)field<s32>(headerReader, 0x14), field<s32>(headerReader, 0x18));
            if (((PhotoJpegReader*)jpegReader)->readHeader()) {
                setByPicture((PhotoJpegReader*)jpegReader);
                (((PhotoJpegReader*)(PhotoJpegReader*)jpegReader))->PhotoJpegReader::~PhotoJpegReader();
                (((PhotoFileReader*)(PhotoFileReader*)headerReader))->PhotoFileReader::~PhotoFileReader();
                return true;
            }
            (((PhotoJpegReader*)(PhotoJpegReader*)jpegReader))->PhotoJpegReader::~PhotoJpegReader();
        }
    }
    (((PhotoFileReader*)(PhotoFileReader*)headerReader))->PhotoFileReader::~PhotoFileReader();
    return false;
}

void rp::copyPhotoParentPath(const char16* outPath, s32 maxLength, const char16* path)
{
    s32 v4;
    s32 v5;
    s32 slashIndex = al::getStringLength(path) - 1;
    s32 v3 = slashIndex + 2;
    s32 i = 1;
    if (v3 > 1) {
        do {
            v4 = path[slashIndex];
            v5 = 0x2F;
            if (v4 != v5) {
                slashIndex--;
                i++;
                v4 = i;
                v5 = v3;
            }
        } while (v4 < v5);
    }
    if (slashIndex >= 0) {
        wmemcpy(outPath, path, slashIndex);
        i = 0;
        ((char16*)outPath)[slashIndex] = i;
    }
}

bool PhotoInfo::isValidFileName()
{
    return rp::parsePhotoFileNumber(&mFileName[0], NULL);
}
