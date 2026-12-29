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
