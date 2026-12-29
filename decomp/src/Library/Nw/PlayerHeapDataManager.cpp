#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Library/Nw/PlayerHeapFile.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::PlayerHeapDataManager::invalidateData(void* start, void* end)
{
    s32 index = 0;
    mFiles[0].mFileId = -1;
    nw::snd::internal::PlayerHeapFile* playerHeapFile = &mFiles[0];
    s32 v2 = index;
    s32 i = 4;
    mFiles[0].mAddress = (void*)index;
    do {
        s32 v3 = (s32)((u8*)this + index * 8);
        field<s32>(playerHeapFile, 0x8) = -1;
        field<s32>(v3, 0x21C) = v2;
        field<s32>(playerHeapFile, 0x10) = -1;
        playerHeapFile = (nw::snd::internal::PlayerHeapFile*)((u8*)playerHeapFile + 0x10);
        i--;
        index += 2;
        field<s32>(v3, 0x224) = v2;
    } while (i != 0);
}

void nw::snd::internal::PlayerHeapDataManager::finalize()
{
    if (mIsFinalized) return;
    mIsInitialized = false;
    mIsFinalized = true;
    ((nw::snd::internal::SoundArchiveLoader&)*this).setSoundArchive(NULL);
}

nw::snd::internal::PlayerHeapDataManager::PlayerHeapDataManager()
{
    field<s32>(this, 0x4) = 0;
    field<s32>(this, 0x8) = 0;
    mIsInitialized = false;
    mIsFinalized = true;
}

void* nw::snd::internal::PlayerHeapDataManager::getFileAddressFromTable(u32 fileId)
{
    void* address;
    s32 i = 0;
    for (;;) {
        if (mFiles[i].mFileId != (s32)fileId) {
            i++;
            if (i < 1) continue;
            break;
        }
    LD:;
        address = mFiles[i].mAddress;
        return address;
    }
    for (i = 1; i < 9; i += 2) {
        s32 entry = (s32)((u8*)this + i * 8);
        if (field<s32>(entry, 0x218) == (s32)fileId) goto LD;
        if (field<s32>(entry, 0x220) == (s32)fileId) {
            address = mFiles[i + 1].mAddress;
            return address;
        }
    }
    return NULL;
}
