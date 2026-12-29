#include "Library/Nw/SoundArchiveLoaderItem.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/DisposeCallback.hpp"
#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/MultiVoiceManagerDestroy.hpp"
#include "Library/Nw/S_0042A4D4.hpp"
#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/SoundArchiveReadFile.hpp"
#include "Library/Nw/SoundType.hpp"
#include "Library/Nw/TaskManagerExecute.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* nw::snd::internal::SoundArchiveLoader::getFileAddressOfItem(u32 itemId)
{
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    nw::snd::SoundArchiveGroupInfo fileIdInfo;
    nw::snd::SoundInfo soundInfo;
    s32 fileId;
    nw::snd::SoundArchive* soundArchive = mSoundArchive;
    if (soundArchive) {
        void* fileAddress_ = NULL;
        if ((s32)(itemId >> 0x18) == 1) {
            soundArchive->readSoundInfo(itemId, &soundInfo);
            fileId = soundInfo.mFileId;
        } else {
            if ((s32)(itemId >> 0x18) == 3) {
                fileIdInfo.mFileId = -1;
                soundArchive->readBankInfo(itemId, (s32*)&fileIdInfo);
            } else {
                if ((s32)(itemId >> 0x18) == 5) {
                    waveArchiveInfo.mFileId = -1;
                    waveArchiveInfo.mIsLoadIndividual = false;
                    mSoundArchive->readWaveArchiveInfo(itemId, &waveArchiveInfo);
                    fileId = waveArchiveInfo.mFileId;
                    goto L28;
                }
                if ((s32)(itemId >> 0x18) != 6) return NULL;
                fileIdInfo.mFileId = -1;
                soundArchive->readGroupInfo(itemId, &fileIdInfo);
            }
            fileId = fileIdInfo.mFileId;
        }
    L28:;
        if (fileId != -1) fileAddress_ = getFileAddress(fileId);
        return fileAddress_;
    }
    return NULL;
}

bool nw::snd::internal::SoundArchiveLoader::loadItem(u32 itemId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize)
{
    bool isLoaded;
    SoundType soundType;
    void* groupFile;
    nw::snd::SoundArchive* soundArchive = mSoundArchive;
    if (!soundArchive || !soundArchive->isAvailable() || (s32)itemId == -1 || !allocator) return false;
    mLoadingCount++;
    if (!mIsCanceled) {
        switch (itemId >> 0x18) {
        case 1:
            soundType = mSoundArchive->getSoundType(itemId);
            if (soundType == cSoundType_Sequence) {
                isLoaded = loadSequenceSound(itemId, allocator, loadFlag, loadBlockSize);
                goto L7C;
            }
            if (soundType != cSoundType_Wave) goto L7B;
            isLoaded = loadWaveSound(itemId, allocator, loadFlag, loadBlockSize, -1);
            goto L7C;
        case 2:
            isLoaded = loadSoundGroup(itemId, allocator, loadFlag, loadBlockSize);
            goto L7C;
        case 3:
            isLoaded = loadBank(itemId, allocator, loadFlag, loadBlockSize);
            goto L7C;
        case 5:
            if ((s32)(loadFlag & 8) == 0 || loadFile(mSoundArchive->getItemFileId(itemId), allocator, loadBlockSize, true)) {
                isLoaded = true;
                goto L7C;
            }
            break;
        case 6:
            groupFile = loadFile(mSoundArchive->getItemFileId(itemId), allocator, loadBlockSize, true);
            if (groupFile) {
                isLoaded = postProcessGroupFile((nw::ut::BinaryFileHeader*)groupFile, allocator, 0);
                goto L7C;
            }
            break;
        case 0: case 4: default:
            goto L7B;
        }
        isLoaded = false;
        goto L7C;
    }
L7B:;
    isLoaded = false;
L7C:;
    s32 shiftedCount = mLoadingCount - 1 << 16;
    mLoadingCount = (u32)shiftedCount >> 16;
    if ((s32)((u32)shiftedCount >> 16) == 0) mIsCanceled = false;
    return isLoaded;
}

void nw::snd::internal::TaskManager::appendTask(nw::snd::internal::Task* task, s32 priority)
{
    s32 lock[1];
    new (lock) nn::os::ScopedLock(&mLock);
    task->mFinishedEvent.clearSignal();
    task->mState = 1;
    nw::ut::internal::LinkListImpl* taskList = &mLists[priority];
    taskList->insert(&taskList->mNode, &task->mLink);
    mQueue.tryEnqueue(0);
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
}

void nw::snd::internal::driver::MultiVoiceManager::requestSync(s32 flags)
{
    s32 isEnd;
    nw::ut::internal::LinkListNode* next = mPriorityList.mNode.mNext;
    s32 isListEnd = next != &mPriorityList.mNode ? 0 : 1;
    if ((isListEnd ^ 1) == 0) return;
    do {
        nw::ut::internal::LinkListNode* voiceLink = next;
        next = next->mNext;
        nw::ut::internal::LinkListNode* nextLink = next;
        if (field<u8>(voiceLink, -0x44) != 0) field<u16>(voiceLink, -0x38) |= flags;
        isEnd = nextLink != &mPriorityList.mNode ? 0 : 1;
    } while ((isEnd ^ 1) != 0);
}

void nw::snd::internal::driver::DisposeCallbackManager::unregisterDisposeCallback(nw::snd::internal::driver::DisposeCallback* callback)
{
    ((nw::ut::internal::LinkListImpl*)this)->erase(&callback->mDisposeLink);
}

void nw::snd::internal::driver::DisposeCallbackManager::registerDisposeCallback(nw::snd::internal::driver::DisposeCallback* callback)
{
    ((nw::ut::internal::LinkListImpl*)this)->insert(&mCallbackList.mNode, &callback->mDisposeLink);
}

nw::snd::internal::driver::DisposeCallbackManager* nw::snd::internal::driver::DisposeCallbackManager::getInstance()
{
    if ((sDisposeCallbackManagerGuard & 1) == 0 && __cxa_guard_acquire(&sDisposeCallbackManagerGuard)) {
        sDisposeCallbackManager.mCallbackList.mCount = 0;
        data_0042A4D4 = (S_0042A4D4*)&data_0042A4D4;
        data_0042A4D8 = (S_0042A4D4*)&data_0042A4D4;
    }
    return &sDisposeCallbackManager;
}
