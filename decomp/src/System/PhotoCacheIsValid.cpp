#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDatabaseLoad.hpp"
#include "System/PhotoFileReader.hpp"
#include "System/PhotoJpegReaderMakerNote.hpp"
#include "System/PhotoNumberArray.hpp"
#include "Types.hpp"
#include "Unsorted/PhotoInfoEntry.hpp"

s64 PhotoFileReader::getFileSize()
{
    return join(field<s32>(this, 0x20), field<s32>(this, 0x24));
}

bool PhotoIndexCache::isValid()
{
    s32 b1c[2];
    PhotoIndexCacheHeader* header = mHeader;
    if (header) {
        u32 size = mSize;
        if (size >= 0x18) {
            u16 entryOffset = header->mEntryOffset;
            if (entryOffset >= 0x18 && size >= (u32)((u16)(entryOffset - 0x18) + (header->mEntryNum << 4) + 0x37 & ~0x1F) && (s32)header->mMagic[0] == 0x50495430 && (s32)header->mMagic[1] == 0x315F3030) {
                u16 crc = header->mCrc;
                header->mCrc = 0;
                new (b1c) PhotoCrc16(mHeader, mSize);
                header->mCrc = crc;
                u16 calculatedCrc = field<u16>(b1c, 0x6);
                (((PhotoCrc16*)(PhotoCrc16*)b1c))->~PhotoCrc16();
                if (crc == calculatedCrc && header->mNextNumber.isValidDirectoryIndex() && header->mNextNumber.isValidFileIndex() && ((DcfNumber*)&header->unk10)->isValidDirectoryIndex() && ((DcfNumber*)&header->unk10)->isValidFileIndex()) {
                    for (s32 i = 0; header->mEntryNum > i; i++) {
                        PhotoIndexCacheHeader* header2 = mHeader;
                        s32 entry = (s32)((u8*)header2 + header2->mEntryOffset + i * 16);
                        s32 entryNumber = field<s32>(entry, 0xC);
                        if ((entryNumber & 1) != 0) {
                            ((DcfNumber*)b1c)->setDirectoryIndex((u32)(entryNumber << 0x15) >> 0x16);
                            ((DcfNumber*)b1c)->setFileIndex((u32)(field<s32>(entry, 0xC) << 0xE) >> 0x19);
                            field<s32>(b1c, 0x4) = field<s32>(b1c, 0x0);
                            if (!((DcfNumber*)((s32)b1c + 4))->isValidDirectoryIndex()) return false;
                            ((DcfNumber*)b1c)->setDirectoryIndex((u32)(field<s32>(entry, 0xC) << 0x15) >> 0x16);
                            ((DcfNumber*)b1c)->setFileIndex((u32)(field<s32>(entry, 0xC) << 0xE) >> 0x19);
                            field<s32>(b1c, 0x4) = field<s32>(b1c, 0x0);
                            if (!((DcfNumber*)((s32)b1c + 4))->isValidFileIndex()) return false;
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

bool PhotoInfoCache::isValid()
{
    s32 crc16[2];
    PhotoInfoCacheHeader* header = mHeader;
    if (header) {
        u32 size = mSize;
        if (size >= 0x18) {
            u16 entryOffset = header->mEntryOffset;
            if (entryOffset >= 0x18) {
                u16 entryNum = header->mEntryNum;
                if (size >= (u32)((u16)(entryOffset - 0x18) + entryNum * 0x98 + 0x18) && (s32)header->mMagic[0] == 0x514A5531 && (s32)header->mMagic[1] == 0x315F3030 && header->mArchiveType < 2) {
                    u16 crc = header->mCrc;
                    header->mCrc = 0;
                    new (crc16) PhotoCrc16(mHeader, mSize);
                    header->mCrc = crc;
                    u16 calculatedCrc = field<u16>(crc16, 0x6);
                    (((PhotoCrc16*)(PhotoCrc16*)crc16))->~PhotoCrc16();
                    if (crc == calculatedCrc && header->mNextNumber.isValidDirectoryIndex() && header->mNextNumber.isValidFileIndex()) {
                        for (s32 i = 0; header->mEntryNum > i; i++) {
                            PhotoInfoCacheHeader* header2 = mHeader;
                            PhotoInfoEntry* photoInfo = (PhotoInfoEntry*)((u8*)header2 + header2->mEntryOffset + i * 152);
                            if (!photoInfo->isValid()) return false;
                            for (s32 j = 0; j < 4; j++) {
                                if (!photoInfo->mFaces[j].isValid()) return false;
                            }
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
