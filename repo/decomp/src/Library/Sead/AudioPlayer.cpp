#include "Library/Sead/AudioPlayer.hpp"

#include "Library/Crt/WideString.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/LinkListConstruct.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/MmlSequenceTrackAllocator.hpp"
#include "Library/Nw/SoundActor.hpp"
#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundFileTable.hpp"
#include "Library/Nw/SoundPauseState.hpp"
#include "Library/Nw/SoundPlayer.hpp"
#include "Library/Nw/SoundSystem.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Sead/AudioDataMgr.hpp"
#include "Library/Sead/AudioInitializer.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/SoundArchiveBase.hpp"
#include "Library/Sead/SoundHeap.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern s32 sPriorityListsGuard;

void nw::snd::internal::driver::MmlSequenceTrackAllocator::destroy(void* buffer, u32 size)
{
    mTrackPool.destroy((s32)buffer, size);
}

void nw::snd::SoundPlayer::update()
{
    s32 isEnd;
    nw::ut::internal::LinkListNode* next = mSoundList.mNext;
    s32 isListEnd = next != &mSoundList ? 0 : 1;
    if ((isListEnd ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* soundLink = next;
            next = next->mNext;
            ((nw::snd::internal::BasicSound*)((u8*)soundLink + -0xDC))->update();
            isEnd = next != &mSoundList ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
    if (mPriorityList.mCount >= 2) {
        if ((sPriorityListsGuard & 1) == 0 && __cxa_guard_acquire(&sPriorityListsGuard)) constructArray((void*)sPriorityLists, (void*)&nw::snd::constructPriorityList, 0xC, 128);
        while ((s32)mPriorityList.mCount != 0) {
            nw::ut::internal::LinkListNode* unsortedLink = mPriorityList.mNode.mNext;
            mPriorityList.eraseNode(unsortedLink);
            s32 priority = usat<7>(field<u8>(unsortedLink, -0x4C) + field<s32>(unsortedLink, -0x94));
            nw::ut::internal::LinkListImpl* priorityList = &sPriorityLists[priority];
            priorityList->insert(&priorityList->mNode, unsortedLink);
        }
        s32 i = 0;
        for (;;) {
            nw::ut::internal::LinkListImpl* sortedList = &sPriorityLists[i];
            if ((s32)sortedList->mCount != 0) {
                nw::ut::internal::LinkListNode* sortedLink = sortedList->mNode.mNext;
                sortedList->eraseNode(sortedLink);
                mPriorityList.insert(&mPriorityList.mNode, sortedLink);
            } else {
                i++;
                if (i >= 128) break;
            }
        }
    }
}

void nw::snd::SoundArchivePlayer::update()
{
    s32 priorityLists[384];
    for (s32 i = 0; (u32)mSoundPlayerCount > (u32)i; i++) {
        mSoundPlayers[(i & 0xFFFFFF)].update();
    }
    if (mSequenceSoundInstances.mPriorityList.mCount >= 2) {
        constructArray(priorityLists, (void*)&nw::snd::constructSequencePriorityList, 0xC, 128);
        while ((s32)mSequenceSoundInstances.mPriorityList.mCount != 0) {
            nw::ut::internal::LinkListNode* next6 = mSequenceSoundInstances.mPriorityList.mNode.mNext;
            mSequenceSoundInstances.mPriorityList.eraseNode(next6);
            s32 sequencePriority = usat<7>(field<u8>(next6, -0x3C) + field<s32>(next6, -0x84));
            nw::ut::internal::LinkListImpl* linkListImpl6 = (nw::ut::internal::LinkListImpl*)((s32)priorityLists + sequencePriority * 0xC);
            linkListImpl6->insert(&linkListImpl6->mNode, next6);
        }
        s32 j = 0;
        for (;;) {
            nw::ut::internal::LinkListImpl* linkListImpl = (nw::ut::internal::LinkListImpl*)((s32)priorityLists + j * 0xC);
            if ((s32)linkListImpl->mCount != 0) {
                nw::ut::internal::LinkListNode* next = linkListImpl->mNode.mNext;
                linkListImpl->eraseNode(next);
                mSequenceSoundInstances.mPriorityList.insert(&mSequenceSoundInstances.mPriorityList.mNode, next);
            } else {
                j++;
                if (j >= 128) break;
            }
        }
        __aeabi_vec_dtor(priorityLists, (void*)&destruct<nw::ut::internal::LinkListImpl>, 0xC, 128);
    }
    if (mWaveSoundInstances.mPriorityList.mCount >= 2) {
        constructArray(priorityLists, (void*)&nw::snd::constructWavePriorityList, 0xC, 128);
        while ((s32)mWaveSoundInstances.mPriorityList.mCount != 0) {
            nw::ut::internal::LinkListNode* next5 = mWaveSoundInstances.mPriorityList.mNode.mNext;
            mWaveSoundInstances.mPriorityList.eraseNode(next5);
            s32 wavePriority = usat<7>(field<u8>(next5, -0x3C) + field<s32>(next5, -0x84));
            nw::ut::internal::LinkListImpl* linkListImpl5 = (nw::ut::internal::LinkListImpl*)((s32)priorityLists + wavePriority * 0xC);
            linkListImpl5->insert(&linkListImpl5->mNode, next5);
        }
        s32 k = 0;
        for (;;) {
            nw::ut::internal::LinkListImpl* linkListImpl2 = (nw::ut::internal::LinkListImpl*)((s32)priorityLists + k * 0xC);
            if ((s32)linkListImpl2->mCount != 0) {
                nw::ut::internal::LinkListNode* next2 = linkListImpl2->mNode.mNext;
                linkListImpl2->eraseNode(next2);
                mWaveSoundInstances.mPriorityList.insert(&mWaveSoundInstances.mPriorityList.mNode, next2);
            } else {
                k++;
                if (k >= 128) break;
            }
        }
        __aeabi_vec_dtor(priorityLists, (void*)&destruct<nw::ut::internal::LinkListImpl>, 0xC, 128);
    }
    if (mStreamSoundInstances.mPriorityList.mCount >= 2) {
        constructArray(priorityLists, (void*)&nw::snd::constructStreamPriorityList, 0xC, 128);
        while ((s32)mStreamSoundInstances.mPriorityList.mCount != 0) {
            nw::ut::internal::LinkListNode* next4 = mStreamSoundInstances.mPriorityList.mNode.mNext;
            mStreamSoundInstances.mPriorityList.eraseNode(next4);
            s32 streamPriority = usat<7>(field<u8>(next4, -0x3C) + field<s32>(next4, -0x84));
            nw::ut::internal::LinkListImpl* linkListImpl4 = (nw::ut::internal::LinkListImpl*)((s32)priorityLists + streamPriority * 0xC);
            linkListImpl4->insert(&linkListImpl4->mNode, next4);
        }
        s32 m = 0;
        for (;;) {
            nw::ut::internal::LinkListImpl* linkListImpl3 = (nw::ut::internal::LinkListImpl*)((s32)priorityLists + m * 0xC);
            if ((s32)linkListImpl3->mCount != 0) {
                nw::ut::internal::LinkListNode* next3 = linkListImpl3->mNode.mNext;
                linkListImpl3->eraseNode(next3);
                mStreamSoundInstances.mPriorityList.insert(&mStreamSoundInstances.mPriorityList.mNode, next3);
            } else {
                m++;
                if (m >= 128) break;
            }
        }
        __aeabi_vec_dtor(priorityLists, (void*)&destruct<nw::ut::internal::LinkListImpl>, 0xC, 128);
    }
    nw::snd::internal::DriverCommandManager* commandManager = nw::snd::internal::DriverCommandManager::getInstance();
    commandManager->recvCommandReply();
    commandManager->flushCommand(false);
}

void nw::snd::SoundArchivePlayer::finalize()
{
    mSoundArchive = NULL;
    mSequenceTrackAllocator = NULL;
    for (s32 playerIndex = 0; (u32)mSoundPlayerCount > (u32)playerIndex; playerIndex++) {
        mSoundPlayers[playerIndex].stopAllSound(0);
    }
    nw::snd::internal::DriverCommandManager* commandManager = nw::snd::internal::DriverCommandManager::getInstance();
    commandManager->waitCommandReply(commandManager->flushCommand(true));
    mSoundPlayerCount = 0;
    mSoundPlayers = NULL;
    mStreamBufferPool.finalize();
    if (mSetupBuffer != 0) {
        mSequenceSoundInstances.mFreeList.eraseRange(mSequenceSoundInstances.mFreeList.mNode.mNext, &mSequenceSoundInstances.mFreeList.mNode);
        mSequenceSoundInstances.mPriorityList.eraseRange(mSequenceSoundInstances.mPriorityList.mNode.mNext, &mSequenceSoundInstances.mPriorityList.mNode);
        mMmlSequenceTrackAllocator.destroy((void*)mSetupBuffer, mSetupBufferSize);
        mWaveSoundInstances.mFreeList.eraseRange(mWaveSoundInstances.mFreeList.mNode.mNext, &mWaveSoundInstances.mFreeList.mNode);
        mWaveSoundInstances.mPriorityList.eraseRange(mWaveSoundInstances.mPriorityList.mNode.mNext, &mWaveSoundInstances.mPriorityList.mNode);
        mStreamSoundInstances.mFreeList.eraseRange(mStreamSoundInstances.mFreeList.mNode.mNext, &mStreamSoundInstances.mFreeList.mNode);
        mStreamSoundInstances.mPriorityList.eraseRange(mStreamSoundInstances.mPriorityList.mNode.mNext, &mStreamSoundInstances.mPriorityList.mNode);
        mSetupBuffer = 0;
        mSetupBufferSize = 0;
    }
}

void nw::snd::internal::BasicSound::update()
{
    s32 ambientParam[10];
    u32 updateCounter;
    nw::snd::internal::driver::BasicSoundPlayer* basicSoundPlayer = getBasicSoundPlayer();
    if (basicSoundPlayer->unkC == 0) {
        if (mIsAutoStop) {
            s32 autoStopCounter = mAutoStopCounter;
            if (autoStopCounter != 0) {
                mAutoStopCounter = autoStopCounter - 1;
            } else {
                SoundPauseState pauseState = mPauseState;
                if (pauseState == cSoundPauseState_Normal || pauseState == cSoundPauseState_Unpausing) {
                    stop(0);
                    return;
                }
            }
        }
        s32 isStarting = 0;
        if (mIsStarted) {
            if (mPlayerState != 1) goto L32;
        } else {
            if (!mIsStart || !isPrepared()) return;
            isStarting = 1;
            mPlayerState = 1;
        }
        updateCounter = mUpdateCounter;
        if ((s32)updateCounter != -1) mUpdateCounter = (s32)updateCounter + 1;
    L32:;
        if (mIsPlayerAvailable) {
            nw::snd::internal::driver::BasicSoundPlayer* basicSoundPlayer7 = getBasicSoundPlayer();
            if (basicSoundPlayer7->mIsFinished) goto L3C;
        }
        SoundPauseState pauseState2 = mPauseState;
        if (pauseState2 != cSoundPauseState_Normal) {
            if (pauseState2 == cSoundPauseState_Pausing) {
                s32 pauseFadeCounter = mPauseFadeCounter;
                if (pauseFadeCounter >= mPauseFadeFrame) goto L52;
                mPauseFadeCounter = pauseFadeCounter + 1;
                goto L52;
            }
            if (pauseState2 != cSoundPauseState_Unpausing) goto L52;
            s32 pauseFadeCounter2 = mPauseFadeCounter;
            if (pauseFadeCounter2 < mPauseFadeFrame) mPauseFadeCounter = pauseFadeCounter2 + 1;
        }
        updateMoveValue();
    L52:;
        s32 argUpdateCallback = mAmbientInfo.mArgUpdateCallback;
        if (argUpdateCallback != 0) vcall<void>(argUpdateCallback, 0x8, (s32)mAmbientInfo.mArg, (s32)this);
        if (mAmbientInfo.mParamUpdateCallback) {
            field<f32>(ambientParam, 0x0) = 1.0f;
            field<f32>(ambientParam, 0x4) = 1.0f;
            field<f32>(ambientParam, 0x8) = 0.0f;
            field<f32>(ambientParam, 0xC) = 0.0f;
            field<f32>(ambientParam, 0x10) = 0.0f;
            field<f32>(ambientParam, 0x14) = 0.0f;
            field<f32>(ambientParam, 0x18) = 0.0f;
            field<s32>(ambientParam, 0x1C) = 0;
            field<s32>(ambientParam, 0x20) = 0;
            field<s32>(ambientParam, 0x24) = 0;
            if ((s32)mUpdateCounter != 0) {
                field<f32>(ambientParam, 0x0) = mAmbientVolume;
                field<f32>(ambientParam, 0x4) = mAmbientPitch;
                field<f32>(ambientParam, 0x8) = mAmbientPan;
                field<f32>(ambientParam, 0xC) = mAmbientSurroundPan;
                field<f32>(ambientParam, 0x10) = mAmbientFxSend;
                field<f32>(ambientParam, 0x14) = mAmbientLpfFreq;
                field<f32>(ambientParam, 0x18) = mAmbientBiquadFilterValue;
                field<s32>(ambientParam, 0x1C) = mAmbientBiquadFilterType;
                field<s32>(ambientParam, 0x20) = mAmbientPriority;
                field<s32>(ambientParam, 0x24) = mAmbientUserData;
            }
            S_0022ABB8__0* paramUpdateCallback = mAmbientInfo.mParamUpdateCallback;
            vcall<void>(paramUpdateCallback, 0x8, (s32)mAmbientInfo.mArg, mSoundId, (s32)ambientParam);
            mAmbientVolume = field<f32>(ambientParam, 0x0);
            mAmbientPitch = field<f32>(ambientParam, 0x4);
            mAmbientPan = field<f32>(ambientParam, 0x8);
            mAmbientSurroundPan = field<f32>(ambientParam, 0xC);
            mAmbientFxSend = field<f32>(ambientParam, 0x10);
            mAmbientLpfFreq = field<f32>(ambientParam, 0x14);
            mAmbientBiquadFilterValue = field<f32>(ambientParam, 0x18);
            mAmbientBiquadFilterType = field<s32>(ambientParam, 0x1C);
            mAmbientPriority = field<s32>(ambientParam, 0x20);
            mAmbientUserData = field<s32>(ambientParam, 0x24);
        }
        nw::snd::SoundActor* soundActor = mSoundActor;
        if (soundActor) copy<3>(&mActorVolume, &soundActor->mVolume);
        updateParam();
        if (mIsFadeOut && mFadeVolumeCounter >= mFadeVolumeFrame) {
            mIsFadeOut = false;
            goto L3C;
        }
        nw::snd::internal::DriverCommandManager* commandManager = nw::snd::internal::DriverCommandManager::getInstance();
        if (isStarting != 0) {
            void* startCommand = commandManager->allocCommand(6);
            field<s32>(startCommand, 0xC) = commandManager->mWriteIndex;
            field<u8>(startCommand, 0x4) = 5;
            field<s32>(startCommand, 0x10) = (s32)getBasicSoundPlayer();
            commandManager->pushCommand(startCommand);
            mIsStarted = true;
            mIsStart = false;
        }
        SoundPauseState pauseState3 = mPauseState;
        if (pauseState3 != cSoundPauseState_Pausing) {
            if (pauseState3 == cSoundPauseState_Unpausing && mPauseFadeCounter >= mPauseFadeFrame) mPauseState = cSoundPauseState_Normal;
        } else if (mPauseFadeCounter >= mPauseFadeFrame) {
            void* pauseCommand = commandManager->allocCommand(6);
            field<s32>(pauseCommand, 0xC) = commandManager->mWriteIndex;
            field<u8>(pauseCommand, 0x4) = 7;
            field<s32>(pauseCommand, 0x10) = (s32)getBasicSoundPlayer();
            field<u8>(pauseCommand, 0x14) = 1;
            commandManager->pushCommand(pauseCommand);
            mPauseState = cSoundPauseState_Paused;
        }
        if (mIsUnpause) {
            void* unpauseCommand = commandManager->allocCommand(6);
            field<s32>(unpauseCommand, 0xC) = commandManager->mWriteIndex;
            field<u8>(unpauseCommand, 0x4) = 7;
            field<s32>(unpauseCommand, 0x10) = (s32)getBasicSoundPlayer();
            field<u8>(unpauseCommand, 0x14) = 0;
            commandManager->pushCommand(unpauseCommand);
            mIsUnpause = false;
        }
        return;
    }
L3C:;
    finalize();
}

void nw::snd::internal::driver::StreamBufferPool::finalize()
{
    mBuffer = NULL;
    mBufferSize = 0;
    mBlockSize = 0;
    mBlockCount = 0;
}

void sead::AudioPlayer::initialize()
{

}

void sead::AudioPlayer::update()
{
    if (!nw::snd::isInitialized()) return;
    ((nw::snd::SoundArchivePlayer&)*this).update();
}

void sead::AudioPlayer::finalize()
{
    if (!((nw::snd::SoundArchivePlayer&)*this).isAvailable()) return;
    s32 playerNum = nw::snd::SoundArchivePlayer::mSoundPlayerCount;
    if (playerNum != 0) {
        for (s32 i = 0; (u32)playerNum > (u32)i; i++) {
            (((nw::snd::SoundArchivePlayer&)*this).getSoundPlayer(i + 0x4000000))->stopAllSound(0);
        }
    }
    mAudioDataMgr->setSoundHeap(NULL);
    sead::SoundHeap* soundHeap = mSoundHeap;
    if (soundHeap) {
        delete soundHeap;
        mSoundHeap = NULL;
    }
    ((nw::snd::SoundArchivePlayer&)*this).finalize();
    ((nw::snd::SoundArchivePlayer&)*this).finalize();
    void* streamBuffer = mStreamBuffer;
    if (streamBuffer) {
        deleteArray(streamBuffer);
        mStreamBuffer = NULL;
    }
    void* setupBuffer = mSetupBuffer;
    if (setupBuffer) {
        deleteArray(setupBuffer);
        mSetupBuffer = NULL;
    }
    mAudioDataMgr->finalize();
}

sead::AudioPlayer::AudioPlayer()
{
    mSetupBuffer = NULL;
    mStreamBuffer = NULL;
    mAudioDataMgr = NULL;
    mSoundHeap = NULL;
    unkBC = 0;
    mAudioDataMgr = new sead::AudioDataMgr();
}

void sead::AudioDataMgr::setSoundHeap(sead::SoundHeap* heap)
{
    mSoundHeap = heap;
    if (!heap) return;
    nw::snd::SoundArchive* soundArchive6 = getSoundArchive();
    if (!soundArchive6) return;
    mSoundHeap->setDataMgr(this, (s32)soundArchive6);
}

void sead::AudioDataMgr::finalize()
{
    if (mIsInitialized) {
        nw::snd::SoundDataManager::finalize();
        mIsInitialized = false;
    }
    sead::SoundArchive* soundArchive = mSoundArchive;
    if (soundArchive) {
        delete soundArchive;
        mSoundArchive = NULL;
    }
    void* buffer = mBuffer;
    if (buffer) {
        deleteArray(buffer);
        mBuffer = NULL;
    }
}

bool nw::snd::SoundArchivePlayer::isAvailable()
{
    nw::snd::SoundArchive* soundArchive = mSoundArchive;
    if (soundArchive && soundArchive->isAvailable()) return true;
    return false;
}

const char* nw::snd::SoundArchive::getItemLabel(u32 itemId)
{
    return mFileReader->getItemLabel(itemId);
}

const char* sead::AudioPlayer::getItemLabel(u32 itemId)
{
    nw::snd::SoundArchive* soundArchive = mAudioDataMgr->getSoundArchive();
    if (!soundArchive) return (const char*)soundArchive;
    return soundArchive->getItemLabel(itemId);
}
