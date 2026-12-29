bool al::ByamlIter::getByamlDataByKey(al::ByamlData* data, const char* key)
{
    if (!mRootNode || *mRootNode != 0xC1) return false;
    al::ByamlStringTableIter keyTable;
    keyTable.mTable = (u32*)((u8*)mHeader + mHeader->mKeyTableOffset);
    s32 keyIndex = keyTable.findStringIndex(key);
    if (keyIndex < 0) return false;
    al::ByamlHashIter hash;
    hash.mData = (u32*)mRootNode;
    return hash.getDataByKey(data, keyIndex);
}
