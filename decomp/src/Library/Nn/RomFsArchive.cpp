#include "Library/Nn/RomFsArchive.hpp"

#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003D7F04[];

void nn::fs::RomFsArchive::destroy()
{
    vcall<void>(this, 0x2C);
    sRomFsArchiveHeap->free(this);
}

nn::fs::RomFsArchive::RomFsArchive()
{
    mStorage = NULL;
    mTables.mDirectories.mBucketOffset[0] = 0;
    mTables.mDirectories.mBucketOffset[1] = 0;
    mTables.mDirectories.mBucketNum = 0;
    mTables.mDirectories.mBucketStorage = NULL;
    mTables.mDirectories.mEntryOffset[0] = 0;
    mTables.mDirectories.mEntryOffset[1] = 0;
    mTables.mDirectories.mEntrySize = 0;
    mTables.mDirectories.mEntryStorage = NULL;
    field<s32>(this, 0x28) = 0;
    field<s32>(this, 0x2C) = 0;
    mTables.mFiles.mBucketOffset[0] = 0;
    mTables.mFiles.mBucketOffset[1] = 0;
    mTables.mFiles.mBucketNum = 0;
    mTables.mFiles.mBucketStorage = NULL;
    mTables.mFiles.mEntryOffset[0] = 0;
    mTables.mFiles.mEntryOffset[1] = 0;
    mTables.mFiles.mEntrySize = 0;
    mTables.mFiles.mEntryStorage = NULL;
    field<s32>(this, 0x50) = 0;
    field<s32>(this, 0x54) = 0;
    mFileHeap.unk4 = 0;
    mFileHeap.unk8 = 0;
    mFileHeap.unkC = 0;
    mFileHeap.unk10 = 0;
    mFileHeap.mOptions = 0;
    mFileHeap.mFreeUnits = NULL;
    mFileHeap.mLock.mLock = 0;
    mFileHeap.mLock.mOwner = 0;
    mFileHeap.mLock.mLockCount = -1;
    field<s32>(this, 0xA0) = (s32)data_003D7F04;
    mDirectoryHeap.unk4 = 0;
    mDirectoryHeap.unk8 = 0;
    mDirectoryHeap.unkC = 0;
    mDirectoryHeap.unk10 = 0;
    mDirectoryHeap.mOptions = 0;
    mDirectoryHeap.mFreeUnits = NULL;
    mDirectoryHeap.mLock.mLock = 0;
    mDirectoryHeap.mLock.mOwner = 0;
    mDirectoryHeap.mLock.mLockCount = -1;
    field<s32>(this, 0xDC) = (s32)data_003D7F04;
}
