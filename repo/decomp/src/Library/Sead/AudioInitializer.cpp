#include "Library/Sead/AudioInitializer.hpp"

#include "Library/Cfl/CflManager.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Nw/MemorySoundArchive.hpp"
#include "Library/Nw/RomSoundArchive.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundFileTable.hpp"
#include "Library/Nw/SoundSystem.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Sead/AudioDataMgr.hpp"
#include "Library/Sead/AudioInitializer/SoundArchiveSource.hpp"
#include "Library/Sead/AudioInitializerBase.hpp"
#include "Library/Sead/AudioMgr.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/AudioPlayerBase.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/RomSoundArchiveImpl.hpp"
#include "Library/Sead/SoundArchiveBase.hpp"
#include "Library/Sead/TickTimeParts.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003DA69C[];
extern u8 data_003DA6B8[];
extern u8 data_003DA6D4[];

bool nw::snd::SoundDataManager::initialize(nw::snd::SoundArchive* archive, void* buffer, u32 size)
{
    s32 requiredFileCount = archive->getFileNum();
    if ((s32)(((s32)((u8*)buffer + requiredFileCount * 4 + 0x7) & ~3) - (s32)((u8*)buffer + size)) > 0) return false;
    mFileTable = (nw::snd::SoundFileTable*)buffer;
    s32 fileCount = archive->getFileNum();
    mFileTable->mFileCount = fileCount;
    nw::snd::SoundFileTable* fileTable = mFileTable;
    if (fileCount != 0) {
        s32 clearedCount = fileCount & 1;
        s32 v2 = clearedCount;
        if (v2 == 1) fileTable->mAddresses[0] = NULL;
        nw::snd::SoundFileTable* fileTable2 = mFileTable;
        s32 index = v2 == 1 ? 1 : 0;
        if ((u32)fileTable2->mFileCount > (u32)clearedCount) {
            do {
                clearedCount += 2;
                mFileTable->mAddresses[index] = NULL;
                s32 offset = (index + 1) * 4 + 4;
                index += 2;
                field<s32>(mFileTable, offset) = 0;
            } while ((u32)mFileTable->mFileCount > (u32)clearedCount);
        }
    }
    nw::snd::internal::SoundArchiveLoader::mSoundArchive = archive;
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(5);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x30;
    field<s32>(command, 0x10) = (s32)this;
    instance->pushCommand(command);
    return true;
}

bool nw::snd::SoundArchivePlayer::initialize(nw::snd::SoundArchive* archive, nw::snd::SoundDataManager* dataManager, void* setupBuffer, u32 setupBufferSize, void* streamBuffer, u32 streamBufferSize)
{
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo2;
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo;
    if (nw::snd::isInitialized()) {
        if ((s32)streamBufferSize != 0) {
            void* deviceMemory = nn::os::getDeviceMemoryAddress();
            s32 deviceMemoryEnd = (s32)((u8*)deviceMemory + nn::os::getDeviceMemorySize());
            if (deviceMemory > streamBuffer || (s32)((u8*)streamBuffer + streamBufferSize) > (u32)deviceMemoryEnd) return false;
        }
        if (setupInstances(archive, setupBuffer, setupBufferSize)) {
            s32 streamChannelCount = 0;
            if (archive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo2)) streamChannelCount = soundArchivePlayerInfo2.mStreamChannelCount;
            if ((u32)(streamChannelCount * 0xA000) <= streamBufferSize) {
                s32 streamChannelCount2 = 0;
                if (archive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo)) streamChannelCount2 = soundArchivePlayerInfo.mStreamChannelCount;
                mStreamBufferPool.setup(streamBuffer, streamBufferSize, streamChannelCount2);
                mSequenceTrackAllocator = &mMmlSequenceTrackAllocator;
                mSoundDataManager = dataManager;
                return true;
            }
        }
    }
    return false;
}

void nw::snd::internal::driver::StreamBufferPool::setup(void* buffer, u32 size, s32 blockCount)
{
    if (blockCount == 0) return;
    mBufferSize = size;
    mBlockCount = blockCount;
    mBuffer = buffer;
    mBlockSize = size / (u32)blockCount & ~0x1F;
    mAllocCount = 0;
    field<s32>(this, 0x14) = 0;
}

void sead::AudioPlayer::setup(u32 extraStreamBufferSize, sead::Heap* heap)
{
    nw::snd::SoundArchive* soundArchive = mAudioDataMgr->getSoundArchive();
    u32 requiredMemorySize = ((nw::snd::SoundArchivePlayer&)*this).getRequiredMemorySize(soundArchive);
    mSetupBuffer = allocFromHeap(requiredMemorySize, heap, 32);
    s32 streamBufferSize = extraStreamBufferSize + ((nw::snd::SoundArchivePlayer&)*this).getRequiredStreamBufferSize(soundArchive);
    void* streamBuffer = allocFromHeap(streamBufferSize, heap, 32);
    mStreamBuffer = streamBuffer;
    ((nw::snd::SoundArchivePlayer&)*this).initialize(soundArchive, mAudioDataMgr, mSetupBuffer, requiredMemorySize, streamBuffer, streamBufferSize);
}

static sead::RomSoundArchiveImpl* makeRomSoundArchive(sead::Heap* heap)
{
    enum { cType_Rom = 0 };

    void* memory = newFromHeap(sizeof(sead::RomSoundArchiveImpl), heap, 32);
    if (memory == NULL) return NULL;
    // Its second parent is this class with some functions of its own.
    new ((u8*)memory + sizeof(sead::SoundArchive)) nw::snd::RomSoundArchive();
    sead::RomSoundArchiveImpl* archive = new (memory) sead::RomSoundArchiveImpl;
    archive->mType = cType_Rom;
    archive->mHeap = heap;
    archive->mInfoBlockBuffer = NULL;
    archive->mStringBlockBuffer = NULL;
    archive->mIsStringBlockNeeded = false;
    return archive;
}

void sead::AudioDataMgr::loadFromRom(const sead::SafeString& path, sead::Heap* heap, bool isStringBlockNeeded)
{
    mSoundArchive = makeRomSoundArchive(heap);
    sead::DynamicCast<sead::RomSoundArchiveImpl>(mSoundArchive)->mIsStringBlockNeeded = isStringBlockNeeded;
    mSoundArchive->open(path.cstr());

    const u32 size = getRequiredMemorySize(getSoundArchive());
    mBuffer = allocFromHeap(size, heap, 32);
    initialize(getSoundArchive(), mBuffer, size);
    mIsInitialized = true;
}

void sead::AudioDataMgr::loadFromMemory(void* data, sead::Heap* heap)
{
    void* newArchive = newFromHeap(0x15C, heap, 32);
    if (newArchive) {
        field<s32>(newArchive, 0x0) = (s32)data_003DA69C;
        field<u8>(newArchive, 0x4) = 1;
        new ((u8*)newArchive + 0x8) nw::snd::MemorySoundArchive();
        field<s32>(newArchive, 0x8) = (s32)data_003DA6D4;
        field<s32>(newArchive, 0x0) = (s32)data_003DA6B8;
    }
    mSoundArchive = (sead::SoundArchive*)newArchive;
    vcall<void>(newArchive, 0xC, (s32)data);
    u32 requiredMemorySize = getRequiredMemorySize(getSoundArchive());
    mBuffer = allocFromHeap(requiredMemorySize, heap, 32);
    nw::snd::SoundArchive* archive = getSoundArchive();
    initialize(archive, mBuffer, requiredMemorySize);
    mIsInitialized = true;
}

void sead::AudioInitializer::loadSoundArchive(sead::AudioMgr* audioMgr)
{
    mAudioMgr = audioMgr;
    loadSoundArchiveImpl(mHeap);
}

void sead::AudioInitializer::loadSoundArchiveImpl(sead::Heap* heap)
{
    sead::Heap* loadHeap = heap;
    sead::AudioPlayerBase* audioPlayer = mAudioMgr->mAudioPlayer;
    sead::AudioPlayer* audioPlayer2 = sead::DynamicCast<sead::AudioPlayer>(audioPlayer);
    if (!loadHeap) loadHeap = sead::Heap::getCurrent();
    SoundArchiveSource source = mSource;
    if (source == cSoundArchiveSource_RomFile) {
        audioPlayer2->mAudioDataMgr->loadFromRom(mArchivePath, loadHeap, true);
        return;
    }
    if (source != cSoundArchiveSource_Memory) return;
    audioPlayer2->mAudioDataMgr->loadFromMemory(mArchiveData, loadHeap);
}

void sead::AudioInitializer::setupPlayer()
{
    sead::Heap* heap = mHeap;
    sead::AudioPlayerBase* audioPlayer = mAudioMgr->mAudioPlayer;
    sead::AudioPlayer* audioPlayer2 = sead::DynamicCast<sead::AudioPlayer>(audioPlayer);
    if (!heap) heap = sead::Heap::getCurrent();
    audioPlayer2->setup(mExtraStreamBufferSize, heap);
    audioPlayer2->createSoundHeap(mSoundHeapSize, heap);
}

void sead::AudioInitializer::vf14()
{

}
