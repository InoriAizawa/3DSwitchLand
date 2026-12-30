#include "Library/Nw/SoundDataManager.hpp"

#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/SoundFileTable.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nw::snd::SoundDataManager::invalidateData(void* start, void* end)
{
    s32 waveArchiveReader[3];
    nw::snd::SoundFileTable* fileTable = mFileTable;
    if (fileTable) {
        s32 i = 0;
        if (fileTable->mFileCount != 0) {
            do {
                nw::snd::SoundFileTable* fileTable2 = mFileTable;
                s32 offset = (i << 2) + 4;
                i++;
                s32 fileAddress = field<s32>(fileTable2, offset);
                if ((u32)(s32)start <= (u32)fileAddress && (u32)fileAddress <= (u32)(s32)end) field<s32>(fileTable2, offset) = 0;
            } while ((u32)mFileTable->mFileCount > (u32)i);
        }
    }
    if ((u32)(s32)((u8*)end + -(s32)start) >= 32 && start && field<s32>(start, 0x0) == 0x56574943) {
        void* fileAddressFromTable = getFileAddressFromTable(field<s32>(start, 0x4));
        if (fileAddressFromTable) {
            new (waveArchiveReader) nw::snd::internal::WaveArchiveFileReader(fileAddressFromTable, true);
            ((nw::snd::internal::WaveArchiveFileReader*)waveArchiveReader)->setWaveAddress(field<s32>(start, 0x8), NULL);
        }
    }
}

void nw::snd::SoundDataManager::finalize()
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(5);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x31;
    field<s32>(command, 0x10) = (s32)this;
    instance->pushCommand(command);
    instance->waitCommandReply(instance->flushCommand(true));
    mExternalFileManager = 0;
    mFileTable = NULL;
}

nw::snd::SoundDataManager::SoundDataManager()
{
    field<s32>(this, 0x4) = 0;
    field<s32>(this, 0x8) = 0;
    mFileTable = NULL;
    mExternalFileManager = 0;
}

void* nw::snd::SoundDataManager::getFileAddress(u32 fileId)
{
    void* fileAddressFromTable;
    s32 externalFileManager = mExternalFileManager;
    if (externalFileManager != 0) {
        fileAddressFromTable = (void*)vcall<s32>(externalFileManager, 0x0, fileId);
        if (fileAddressFromTable) return fileAddressFromTable;
    }
    fileAddressFromTable = ((nw::snd::internal::SoundArchiveLoader&)*this).getFileAddressFromArchive(fileId);
    if (!fileAddressFromTable) fileAddressFromTable = getFileAddressFromTable(fileId);
    return fileAddressFromTable;
}

u32 nw::snd::SoundDataManager::getRequiredMemorySize(nw::snd::SoundArchive* archive)
{
    return (archive->getFileNum() << 2) + 7 & ~3;
}

void* nw::snd::SoundDataManager::getFileAddressFromTable(u32 fileId)
{
    nw::snd::SoundFileTable* fileTable = mFileTable;
    if (fileTable && (u32)fileTable->mFileCount > fileId) return fileTable->mAddresses[fileId];
    return NULL;
}
