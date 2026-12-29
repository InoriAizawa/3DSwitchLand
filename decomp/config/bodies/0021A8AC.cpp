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
