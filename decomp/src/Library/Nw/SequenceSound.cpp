#include "Library/Nw/SequenceSoundParts.hpp"

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SequenceSound.hpp"
#include "Library/Nw/SequenceSoundHandle.hpp"
#include "Library/Nw/SoundInstanceManager.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sound/AudioEffect.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

void nw::snd::internal::SequenceSound::detachTempSpecialHandle()
{
    mSequenceSoundHandle->detachSound();
}

void nw::snd::internal::SequenceSound::initialize()
{
    nw::snd::internal::BasicSound::initialize();
    mSequenceSoundHandle = NULL;
    mIsLoading = false;
    mStartInfo.mStartOffset = 0;
    mIsInitialized = true;
}

void nw::snd::internal::SequenceSound::onUpdatePlayerPriority()
{
    nw::snd::internal::SoundInstanceManager* instanceManager = mInstanceManager;
    s32 priority = usat<7>(mPriority + mAmbientPriority);
    instanceManager->mPriorityList.erase(&mInstanceLink);
    nw::ut::internal::LinkListNode* next = instanceManager->mPriorityList.mNode.mNext;
    s32 isEnd = next != &instanceManager->mPriorityList.mNode ? 0 : 1;
    if ((isEnd ^ 1) != 0) {
        while (usat<7>(field<s32>(next, -0x84) + field<u8>(next, -0x3C)) <= priority) {
            next = next->mNext;
            s32 isEnd2 = next != &instanceManager->mPriorityList.mNode ? 0 : 1;
            if ((isEnd2 ^ 1) == 0) break;
        }
    }
    instanceManager->mPriorityList.insert(next, &mInstanceLink);
}

nw::snd::internal::driver::BasicSoundPlayer* nw::snd::internal::SequenceSound::getBasicSoundPlayer()
{
    return &mPlayer;
}

bool nw::snd::internal::SequenceSound::isAttachedTempSpecialHandle()
{
    s32 isAttached = (s32)mSequenceSoundHandle;
    if (isAttached != 0) isAttached = 1;
    return isAttached;
}

void nw::snd::internal::SequenceSound::onDataLoaded(bool isLoaded, nw::snd::internal::LoadItemInfo* sequenceData, nw::snd::internal::LoadItemInfo* banks, nw::snd::internal::SequenceSound* sound)
{
    s32 fileReader[3];
    sound->mIsLoading = false;
    if (!isLoaded) {
        sound->stop(0);
        return;
    }
    new (fileReader) nw::snd::internal::SequenceSoundFileReader((nw::snd::internal::SequenceFileHeader*)sequenceData->mAddress);
    s32 sequenceBody = field<s32>(fileReader, 0x4);
    nw::snd::internal::DriverCommandManager* commandManager = nw::snd::internal::DriverCommandManager::getInstance();
    void* prepareCommand = commandManager->allocCommand(0xC);
    field<s32>(prepareCommand, 0xC) = commandManager->mWriteIndex;
    field<u8>(prepareCommand, 0x4) = 0xD;
    field<s32>(prepareCommand, 0x10) = (s32)&sound->mPlayer;
    field<s32>(prepareCommand, 0x14) = sequenceBody;
    field<s32>(prepareCommand, 0x18) = sound->mStartInfo.mSequenceOffset;
    field<s32>(prepareCommand, 0x1C) = (s32)banks->mAddress;
    field<s32>(prepareCommand, 0x20) = field<s32>(banks, 0xC);
    field<s32>(prepareCommand, 0x24) = field<s32>(banks, 0x14);
    field<s32>(prepareCommand, 0x28) = field<s32>(banks, 0x1C);
    field<u8>(prepareCommand, 0x2C) = 0;
    commandManager->pushCommand(prepareCommand);
    s32 startOffset = sound->mStartInfo.mStartOffset;
    if (startOffset > 0) {
        u8 startOffsetType = sound->mStartInfo.mStartOffsetType;
        nw::snd::internal::DriverCommandManager* commandManager2 = nw::snd::internal::DriverCommandManager::getInstance();
        void* startOffsetCommand = commandManager2->allocCommand(7);
        field<s32>(startOffsetCommand, 0xC) = commandManager2->mWriteIndex;
        field<u8>(startOffsetCommand, 0x4) = 0xE;
        field<s32>(startOffsetCommand, 0x18) = startOffset;
        field<s32>(startOffsetCommand, 0x14) = startOffsetType;
        field<s32>(startOffsetCommand, 0x10) = (s32)&sound->mPlayer;
        commandManager2->pushCommand(startOffsetCommand);
    }
    nw::snd::internal::DriverCommandManager* taskCommandManager = nw::snd::internal::DriverCommandManager::getInstanceForTaskThread();
    void* heapCommand = taskCommandManager->allocCommand(6);
    field<s32>(heapCommand, 0xC) = taskCommandManager->mWriteIndex;
    field<u8>(heapCommand, 0x4) = 0x37;
    field<s32>(heapCommand, 0x14) = (s32)&sound->mPlayerHeapDataManager;
    field<s32>(heapCommand, 0x10) = (s32)&sound->mPlayer;
    taskCommandManager->pushCommand(heapCommand);
    taskCommandManager->flushCommand(true);
}

void nw::snd::internal::SequenceSound::finalize()
{
    if (!mIsInitialized) return;
    mIsInitialized = false;
    if (mIsLoading) {
        nw::snd::internal::TaskManager::getInstance()->cancelTask(&mLoadTask);
        mLoadTask.mFinishedEvent.wait();
    }
    nw::snd::internal::BasicSound::finalize();
    mPlayerHeapDataManager.finalize();
    nw::snd::internal::SoundInstanceManager* instanceManager = mInstanceManager;
    instanceManager->mPriorityList.erase(&mInstanceLink);
    finalize();
    instanceManager->mFreeList.insert(&instanceManager->mFreeList.mNode, &mInstanceLink);
}

nw::snd::internal::SequenceSound::SequenceSound(nw::snd::internal::SoundInstanceManager* instanceManager)
{
    mInstanceManager = instanceManager;
    mLoadTask.mPlayerHeapDataManager = NULL;
    mLoadTask.mPlayerHeap = NULL;
    mLoadTask.mCallback = NULL;
    mLoadTask.mSequenceData.mItemId = -1;
    mLoadTask.mCallbackArg = NULL;
    mLoadTask.mSequenceData.mAddress = NULL;
    constructArray((void*)mLoadTask.mBanks, (void*)&construct<nw::snd::internal::LoadItemInfo>, 8, 4);
    mIsInitialized = false;
}

bool nw::snd::internal::SequenceSound::isPrepared()
{
    return mIsPlayerAvailable ? mPlayer.mIsPrepared : 0;
}

nw::ut::internal::RuntimeTypeInfo* nw::snd::internal::SequenceSound::getRuntimeTypeInfo()
{
    return &sSequenceSoundTypeInfo;
}
