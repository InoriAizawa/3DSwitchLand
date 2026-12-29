#include "Library/Nw/WaveArchiveInfo.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/InternalPoolImpl.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/MmlSequenceTrackAllocator.hpp"
#include "Library/Nw/PlayerHeap.hpp"
#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Library/Nw/PlayerHeapFile.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/SequenceFileBlockReference.hpp"
#include "Library/Nw/SequenceLabelTable.hpp"
#include "Library/Nw/SequenceNoteOnCallback.hpp"
#include "Library/Nw/SequenceSound.hpp"
#include "Library/Nw/Sound3DActorSetup.hpp"
#include "Library/Nw/SoundActor.hpp"
#include "Library/Nw/SoundActorStop.hpp"
#include "Library/Nw/SoundArchiveBankEntry.hpp"
#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Library/Nw/SoundArchiveInfoBlockFileTable.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundArchiveSoundGroupEntry.hpp"
#include "Library/Nw/SoundFileTable.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/SoundPauseState.hpp"
#include "Library/Nw/SoundPlayer.hpp"
#include "Library/Nw/SoundStartResult.hpp"
#include "Library/Nw/SoundStartable.hpp"
#include "Library/Nw/SoundType.hpp"
#include "Library/Nw/StreamSound.hpp"
#include "Library/Nw/WaveArchiveCheck.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveSound.hpp"
#include "Library/Sead/AudioInitializer.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sound/AudioEffect.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern s32 sDriverCommandManagerGuard;
extern nw::snd::internal::DriverCommandManager sDriverCommandManager;

nw::snd::internal::SoundArchiveSoundGroupEntry* nw::snd::internal::SoundArchiveInfoBlock::getSoundGroupInfo(u32 soundGroupId)
{
    s32 v;
    if ((s32)(soundGroupId >> 0x18) == 2) {
        s32 soundGroupTableOffset = mSoundGroupTableOffset;
        if ((u32)field<s32>(this, soundGroupTableOffset) > (soundGroupId & 0xFFFFFF)) {
            v = (s32)((u8*)this + soundGroupTableOffset + field<s32>(this, soundGroupTableOffset + (soundGroupId & 0xFFFFFF) * 8 + 0x8));
            return (nw::snd::internal::SoundArchiveSoundGroupEntry*)v;
        }
    }
    v = 0;
    return (nw::snd::internal::SoundArchiveSoundGroupEntry*)v;
}

nw::snd::internal::SequenceSoundFileReader::SequenceSoundFileReader(nw::snd::internal::SequenceFileHeader* file)
{
    mHeader = NULL;
    mSequenceData = NULL;
    mLabelTable = NULL;
    if ((s32)file->mSignature == 0x51455343) {
        s32 isVersionSupported = (s32)file->mVersion == 0x1000000 ? 1 : 0;
        if (isVersionSupported != 0) {
            mHeader = file;
            mSequenceData = &nw::snd::internal::getSequenceDataBlock(file)->mSequenceData[0];
            mLabelTable = &nw::snd::internal::getSequenceLabelBlock(mHeader)->mTable;
        }
    }
}

void nw::snd::internal::BasicSound::setAmbientInfo(nw::snd::internal::AmbientInfo* info)
{
    S_0022ABB8__8* argAllocator = info->mArgAllocator;
    void* argBuffer = (void*)vcall<s32>(argAllocator, 0x8, info->mArgSize);
    if (argBuffer) {
        memcpy(argBuffer, info->mArg, info->mArgSize);
        mAmbientInfo = *info;
        mAmbientInfo.mArg = argBuffer;
    }
}

void nw::snd::internal::BasicSound::setPriority(s32 priority, s32 ambientPriority)
{
    mPriority = priority;
    mAmbientPriority = ambientPriority;
}

bool nw::snd::SoundArchive::isAvailable()
{
    s32 fileReader = (s32)mFileReader;
    if (fileReader != 0) fileReader = 1;
    return fileReader;
}

void nw::snd::internal::BasicSound::setInitialVolume(f32 volume)
{
    if (volume < 0.0f) volume = 0.0f;
    mInitialVolume = volume;
}

void* nw::snd::SoundDataManager::getFileAddressOf(u32 fileId)
{
    return getFileAddress(fileId);
}

void nw::snd::internal::driver::MmlSequenceTrackAllocator::create(void* buffer, u32 size)
{
    mTrackPool.create((s32)buffer, size, 0xCC);
}

s32 nw::snd::internal::PoolImpl::create(s32 buffer, u32 size, u32 objectSize)
{
    s32 address = buffer + 3 & ~3;
    s32 alignedSize = (s32)objectSize + 3 & ~3;
    s32 objectNum = (size - (address - buffer)) / (u32)alignedSize;
    s32 i = 0;
    if (objectNum != 0) {
        do {
            s32 object = address;
            i++;
            field<s32>(object, 0x0) = (s32)mNext;
            address += alignedSize;
            mNext = (nw::snd::internal::PoolImpl*)object;
        } while ((u32)i < (u32)objectNum);
    }
    return objectNum;
}

void nw::snd::internal::BasicSound::setPanCurve(s32 panCurve)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(6);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0xA;
    field<s32>(command, 0x10) = (s32)getBasicSoundPlayer();
    field<u8>(command, 0x15) = panCurve;
    instance->pushCommand(command);
}

void nw::snd::internal::BasicSound::setPanMode(s32 panMode)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(6);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 9;
    field<s32>(command, 0x10) = (s32)getBasicSoundPlayer();
    field<u8>(command, 0x14) = panMode;
    instance->pushCommand(command);
}

void nw::snd::internal::DriverCommandManager::pushCommand(void* command)
{
    s32 commandListEnd = mCommandListEnd;
    if (commandListEnd != 0) {
        field<s32>(commandListEnd, 0x0) = (s32)command;
    } else {
        mCommandListBegin = (s32)command;
    }
    mCommandListEnd = (s32)command;
    field<s32>(command, 0x0) = 0;
}

void* nw::snd::internal::DriverCommandManager::allocCommand(s32 wordNum)
{
    s32 receivedCommand;
    s32 finishedCommand;
    u32* commandMemory2;
    u32* commandMemory = tryAllocMemory(wordNum);
    if (!commandMemory) {
        while (mReplyQueue.tryDequeue_002298DC(&receivedCommand)) {
            s32 lastCommand = receivedCommand;
            mFinishedTag = field<s32>(lastCommand, 0x8);
            if (lastCommand != 0) {
                for (;;) {
                    s32 nextCommand = field<s32>(lastCommand, 0x0);
                    if (nextCommand == 0) break;
                    lastCommand = nextCommand;
                }
                s32 endIndex = field<s32>(lastCommand, 0xC);
                mReadIndex = endIndex;
                mIsMemoryFull = false;
                if ((s32)mWriteIndex == endIndex) {
                    mReadIndex = 0;
                    mWriteIndex = 0;
                }
            }
        }
        commandMemory = tryAllocMemory(wordNum);
        while (!commandMemory) {
            u32 tag = flushCommand(true);
            do {
                finishedCommand = mReplyQueue.dequeue_0039285C();
                mFinishedTag = field<s32>(finishedCommand, 0x8);
                s32 lastCommand2 = finishedCommand;
                if (lastCommand2 != 0) {
                    for (;;) {
                        s32 nextCommand2 = field<s32>(lastCommand2, 0x0);
                        if (nextCommand2 == 0) break;
                        lastCommand2 = nextCommand2;
                    }
                    s32 endIndex2 = field<s32>(lastCommand2, 0xC);
                    mReadIndex = endIndex2;
                    mIsMemoryFull = false;
                    if ((s32)mWriteIndex == endIndex2) {
                        mReadIndex = 0;
                        mWriteIndex = 0;
                    }
                }
            } while (field<s32>(finishedCommand, 0x8) != (s32)tag);
            commandMemory = NULL;
            if (mIsMemoryFull) {
                commandMemory = NULL;
            } else {
                u32 writeIndex = mWriteIndex;
                u32 readIndex = mReadIndex;
                if (readIndex <= writeIndex) {
                    if (writeIndex + wordNum > mCommandMemoryWordCount) {
                        if (readIndex < (u32)wordNum) goto L5C;
                        commandMemory = mCommandMemory;
                        mWriteIndex = wordNum;
                        goto L57;
                    }
                } else if (writeIndex + wordNum > readIndex) {
                    goto L5C;
                }
                commandMemory2 = mCommandMemory;
                mWriteIndex = writeIndex + wordNum;
                commandMemory = &commandMemory2[writeIndex];
            L57:;
                if (commandMemory && (s32)mWriteIndex == (s32)readIndex) mIsMemoryFull = true;
            }
        L5C:;
        }
    }
    return commandMemory;
}

nw::snd::internal::DriverCommandManager* nw::snd::internal::DriverCommandManager::getInstance()
{
    if ((sDriverCommandManagerGuard & 1) == 0 && __cxa_guard_acquire(&sDriverCommandManagerGuard)) sDriverCommandManager.construct();
    return &sDriverCommandManager;
}

void nw::snd::internal::BasicSound::stop(s32 fadeFrames)
{
    f32 fadeVolumeTarget;
    f32 fadeVolumeTarget2;
    if (fadeFrames == 0 || mPauseState == cSoundPauseState_Paused) {
        finalize();
        return;
    }
    s32 fadeVolumeFrame = mFadeVolumeFrame;
    s32 fadeVolumeCounter = mFadeVolumeCounter;
    if (fadeVolumeCounter >= fadeVolumeFrame) {
        fadeVolumeTarget = mFadeVolumeTarget;
    } else {
        f32 fadeVolumeOrigin = mFadeVolumeOrigin;
        fadeVolumeTarget = (mFadeVolumeTarget - fadeVolumeOrigin) * (f32)fadeVolumeCounter / (f32)fadeVolumeFrame + fadeVolumeOrigin;
    }
    s32 remainingFrames = toInt(fadeVolumeTarget * (f32)fadeFrames);
    if (fadeVolumeCounter >= fadeVolumeFrame) {
        fadeVolumeTarget2 = mFadeVolumeTarget;
    } else {
        f32 fadeVolumeOrigin2 = mFadeVolumeOrigin;
        fadeVolumeTarget2 = (mFadeVolumeTarget - fadeVolumeOrigin2) * (f32)fadeVolumeCounter / (f32)fadeVolumeFrame + fadeVolumeOrigin2;
    }
    mFadeVolumeOrigin = fadeVolumeTarget2;
    mFadeVolumeTarget = 0.0f;
    mFadeVolumeFrame = remainingFrames;
    mFadeVolumeCounter = 0;
    mPriority = 0;
    nw::snd::SoundPlayer* soundPlayer = mSoundPlayer;
    if (soundPlayer) soundPlayer->sortPriorityList(this);
    onUpdatePlayerPriority();
    mIsAutoStop = false;
    mPauseState = cSoundPauseState_Normal;
    mIsUnpause = false;
    mIsFadeOut = true;
}

// Finds a free sound object (or takes the one with the lowest priority), and prepares it with the sound's data.
SoundStartResult nw::snd::SoundArchivePlayer::setupSoundImpl(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::internal::AmbientInfo* ambientInfo, nw::snd::SoundActor* actor, bool isHold, nw::snd::SoundStartInfo* startInfo)
{
    nw::snd::WaveSoundInfo waveSoundInfo;
    nw::snd::StreamSoundInfo streamSoundInfo;
    nw::snd::SequenceSoundInfo sequenceSoundInfo;
    nw::snd::SoundInfo soundInfo;
    u32 count;
    s32 missingNum;
    nw::snd::internal::BasicSound* sound;
    u32 count3;
    s32 missingNum2;
    u32 count5;
    s32 missingNum3;
    nw::ut::internal::LinkListNode* next6;
    s32 v47;
    s32 bankIds;
    s32 i;
    bool isSequenceFound;
    s32 sequenceResult;
    s32 streamOffsetType;
    s32 result;
    nw::snd::SoundArchive* soundArchive = mSoundArchive;
    if (!soundArchive || !soundArchive->isAvailable()) return cSoundStartResult_NotAvailable;
    if (handle->mSound) handle->detachSound();
    bool isSoundFound = mSoundArchive->readSoundInfo(soundId, &soundInfo);
    if (isSoundFound) {
        s32 startOffsetType = 0;
        s32 startOffset = 0;
        s32 playerId = soundInfo.mPlayerId;
        s32 playerPriority = soundInfo.mPlayerPriority;
        s32 actorPlayerId = soundInfo.mActorPlayerId;
        void** sequenceDataInfo = NULL;
        if (startInfo) {
            u32 enableFlag = startInfo->mEnableFlag;
            if ((s32)(enableFlag & 1) != 0) {
                startOffsetType = field<u8>(startInfo, 0x4);
                startOffset = startInfo->mStartOffset;
            }
            if ((s32)(enableFlag & 4) != 0) playerPriority = startInfo->mPlayerPriority;
            if ((s32)(enableFlag & 2) != 0) playerId = startInfo->mPlayerId;
            if ((s32)(enableFlag & 8) != 0) actorPlayerId = startInfo->mActorPlayerId;
            if ((s32)(enableFlag & 16) != 0) sequenceDataInfo = &startInfo->mSequenceData;
        }
        s32 priority = playerPriority;
        if (isHold) priority--;
        s32 ambientPriority_ = 0;
        if (ambientInfo) ambientPriority_ = nw::snd::internal::BasicSound::getAmbientPriority(ambientInfo, soundId);
        s32 totalPriority = priority + ambientPriority_;
        nw::snd::internal::ExternalSoundPlayer* externalSoundPlayer = NULL;
        if (actor) {
            nw::snd::internal::ExternalSoundPlayer* externalSoundPlayer2 = (u32)actorPlayerId < 4 ? &actor->mExternalSoundPlayers[actorPlayerId] : NULL;
            externalSoundPlayer = externalSoundPlayer2;
            if (!externalSoundPlayer2) return cSoundStartResult_InvalidActorPlayer;
        }
        nw::snd::SoundPlayer* soundPlayer = &mSoundPlayers[(playerId & 0xFFFFFF)];
        bool canPlay = soundPlayer->canPlaySound(usat<7>(totalPriority));
        if (!canPlay || (externalSoundPlayer && !externalSoundPlayer->canPlaySound(usat<7>(totalPriority)))) return cSoundStartResult_LowPriority;
        nw::snd::internal::BasicSound* sequenceSound = NULL;
        nw::snd::internal::BasicSound* streamSound = sequenceSound;
        nw::snd::internal::BasicSound* waveSound = sequenceSound;
        SoundType soundType = mSoundArchive->getSoundType(soundId);
        if (soundType == cSoundType_Sequence) {
            sequenceSound = NULL;
            for (;;) {
                count = mSequenceSoundInstances.mFreeList.mCount;
                missingNum = 1 >= count ? (s32)(1 - count) : 0;
                if (missingNum != 0) {
                    u32 count2 = mSequenceSoundInstances.mPriorityList.mCount;
                    s32 v12 = 1 >= count2 ? (s32)(1 - count2) : 0;
                    nw::snd::internal::BasicSound* lowestPrioritySound = v12 == 0 ? (nw::snd::internal::BasicSound*)((u8*)mSequenceSoundInstances.mPriorityList.mNode.mNext + -0xD4) : NULL;
                    if (!lowestPrioritySound || usat<7>(totalPriority) < usat<7>(lowestPrioritySound->mPriority + lowestPrioritySound->mAmbientPriority)) {
                        sequenceSound = NULL;
                        goto LBF;
                    }
                    lowestPrioritySound->stop(0);
                } else {
                    nw::ut::internal::LinkListNode* next = mSequenceSoundInstances.mFreeList.mNode.mNext;
                    sequenceSound = (nw::snd::internal::BasicSound*)((u8*)next + -0xD4);
                    mSequenceSoundInstances.mFreeList.eraseNode(next);
                }
                if (!sequenceSound) continue;
                break;
            LBF:;
                if (!sequenceSound) {
                    sequenceSound = NULL;
                } else {
                    sequenceSound->mSoundId = soundId;
                    if (ambientInfo) sequenceSound->setAmbientInfo(ambientInfo);
                }
                if (!sequenceSound) return cSoundStartResult_NotEnoughInstance;
                sound = sequenceSound;
                goto L171;
            }
            sequenceSound->initialize();
            sequenceSound->setPriority(priority, ambientPriority_);
            nw::ut::internal::LinkListNode* next2 = mSequenceSoundInstances.mPriorityList.mNode.mNext;
            s32 v19 = next2 != &mSequenceSoundInstances.mPriorityList.mNode ? 0 : 1;
            if ((v19 ^ 1) != 0) {
                while (usat<7>(field<s32>(next2, -0x84) + field<u8>(next2, -0x3C)) <= usat<7>(totalPriority)) {
                    next2 = next2->mNext;
                    s32 v20 = next2 != &mSequenceSoundInstances.mPriorityList.mNode ? 0 : 1;
                    if ((v20 ^ 1) == 0) break;
                }
            }
            mSequenceSoundInstances.mPriorityList.insert(next2, &sequenceSound->mInstanceLink);
            goto LBF;
        }
        if (soundType == cSoundType_Stream) {
            streamSound = NULL;
            for (;;) {
                count3 = mStreamSoundInstances.mFreeList.mCount;
                missingNum2 = 1 >= count3 ? (s32)(1 - count3) : 0;
                if (missingNum2 != 0) {
                    u32 count4 = mStreamSoundInstances.mPriorityList.mCount;
                    s32 v26 = 1 >= count4 ? (s32)(1 - count4) : 0;
                    nw::snd::internal::BasicSound* lowestPrioritySound2 = v26 == 0 ? (nw::snd::internal::BasicSound*)((u8*)mStreamSoundInstances.mPriorityList.mNode.mNext + -0xD4) : NULL;
                    if (!lowestPrioritySound2 || usat<7>(totalPriority) < usat<7>(lowestPrioritySound2->mPriority + lowestPrioritySound2->mAmbientPriority)) {
                        streamSound = NULL;
                        goto L111;
                    }
                    lowestPrioritySound2->stop(0);
                } else {
                    nw::ut::internal::LinkListNode* next3 = mStreamSoundInstances.mFreeList.mNode.mNext;
                    streamSound = (nw::snd::internal::BasicSound*)((u8*)next3 + -0xD4);
                    mStreamSoundInstances.mFreeList.eraseNode(next3);
                }
                if (!streamSound) continue;
                break;
            L111:;
                if (!streamSound) {
                    streamSound = NULL;
                } else {
                    streamSound->mSoundId = soundId;
                    if (ambientInfo) streamSound->setAmbientInfo(ambientInfo);
                }
                if (!streamSound) return cSoundStartResult_NotEnoughInstance;
                sound = streamSound;
                goto L171;
            }
            streamSound->initialize();
            streamSound->setPriority(priority, ambientPriority_);
            nw::ut::internal::LinkListNode* next4 = mStreamSoundInstances.mPriorityList.mNode.mNext;
            s32 v33 = next4 != &mStreamSoundInstances.mPriorityList.mNode ? 0 : 1;
            if ((v33 ^ 1) != 0) {
                while (usat<7>(field<s32>(next4, -0x84) + field<u8>(next4, -0x3C)) <= usat<7>(totalPriority)) {
                    next4 = next4->mNext;
                    s32 v34 = next4 != &mStreamSoundInstances.mPriorityList.mNode ? 0 : 1;
                    if ((v34 ^ 1) == 0) break;
                }
            }
            mStreamSoundInstances.mPriorityList.insert(next4, &streamSound->mInstanceLink);
            goto L111;
        }
        if (soundType != cSoundType_Wave) return cSoundStartResult_InvalidSoundId;
        waveSound = NULL;
        for (;;) {
            count5 = mWaveSoundInstances.mFreeList.mCount;
            missingNum3 = 1 >= count5 ? (s32)(1 - count5) : 0;
            if (missingNum3 != 0) {
                u32 count6 = mWaveSoundInstances.mPriorityList.mCount;
                s32 v40 = 1 >= count6 ? (s32)(1 - count6) : 0;
                nw::snd::internal::BasicSound* lowestPrioritySound3 = v40 == 0 ? (nw::snd::internal::BasicSound*)((u8*)mWaveSoundInstances.mPriorityList.mNode.mNext + -0xD4) : NULL;
                if (!lowestPrioritySound3 || usat<7>(totalPriority) < usat<7>(lowestPrioritySound3->mPriority + lowestPrioritySound3->mAmbientPriority)) {
                    waveSound = NULL;
                    goto L160;
                }
                lowestPrioritySound3->stop(0);
            } else {
                nw::ut::internal::LinkListNode* next5 = mWaveSoundInstances.mFreeList.mNode.mNext;
                waveSound = (nw::snd::internal::BasicSound*)((u8*)next5 + -0xD4);
                mWaveSoundInstances.mFreeList.eraseNode(next5);
            }
            if (!waveSound) continue;
            break;
        L160:;
            if (!waveSound) {
                waveSound = NULL;
            } else {
                waveSound->mSoundId = soundId;
                if (ambientInfo) waveSound->setAmbientInfo(ambientInfo);
            }
            if (!waveSound) return cSoundStartResult_NotEnoughInstance;
            sound = waveSound;
            goto L171;
        }
        waveSound->initialize();
        waveSound->setPriority(priority, ambientPriority_);
        next6 = mWaveSoundInstances.mPriorityList.mNode.mNext;
        v47 = next6 != &mWaveSoundInstances.mPriorityList.mNode ? 0 : 1;
        if ((v47 ^ 1) != 0) {
            while (usat<7>(field<s32>(next6, -0x84) + field<u8>(next6, -0x3C)) <= usat<7>(totalPriority)) {
                next6 = next6->mNext;
                s32 v48 = next6 != &mWaveSoundInstances.mPriorityList.mNode ? 0 : 1;
                if ((v48 ^ 1) == 0) break;
            }
        }
        mWaveSoundInstances.mPriorityList.insert(next6, &waveSound->mInstanceLink);
        goto L160;
    L171:;
        bool isAppended = soundPlayer->appendSound(sound);
        if (isAppended) {
            sound->setFrontBypass(soundInfo.mIsFrontBypass);
            SoundType soundType3 = mSoundArchive->getSoundType(soundId);
            if (soundType3 != cSoundType_Sequence) {
                if (soundType3 == cSoundType_Stream) {
                    streamSoundInfo.mAllocateTrackFlags = 0;
                    streamSoundInfo.mAllocateChannelCount = 0;
                    bool isStreamFound = mSoundArchive->readStreamSoundInfo(soundId, &streamSoundInfo);
                    if (!isStreamFound) {
                        streamSound->finalize();
                        return cSoundStartResult_InvalidSoundId;
                    }
                    s32 streamOffset = startOffset;
                    ((nw::snd::internal::StreamSound*)streamSound)->setup(&mStreamBufferPool, streamSoundInfo.mAllocateChannelCount, streamSoundInfo.mAllocateTrackFlags);
                    s32 v72 = startOffsetType;
                    if (v72 == 0) {
                        streamOffsetType = 1;
                    } else if (v72 != 1 && v72 == 2) {
                        streamOffsetType = 0;
                    } else {
                        streamOffsetType = 0;
                        streamOffset = streamOffsetType;
                    }
                    ((nw::snd::internal::StreamSound*)streamSound)->prepare(streamOffsetType, streamOffset, mSoundArchive, soundInfo.mFileId);
                    streamSound->setInitialVolume((f32)soundInfo.mVolume * 0.007874016f);
                    streamSound->setPanMode(soundInfo.mPanMode);
                    streamSound->setPanCurve(soundInfo.mPanCurve);
                    if (0 == 0) goto L22F;
                    streamSound->finalize();
                    result = 0;
                } else {
                    if (soundType3 != cSoundType_Wave) {
                        sound->finalize();
                        return cSoundStartResult_InvalidSoundId;
                    }
                    soundPlayer->allocPlayerHeap(waveSound);
                    waveSoundInfo.mChannelPriority = 0;
                    waveSoundInfo.mAllocateTrackCount = 0;
                    waveSoundInfo.mIsReleasePriorityFix = false;
                    bool v88 = mSoundArchive->readWaveSoundInfo(soundId, &waveSoundInfo);
                    if (!v88) {
                        waveSound->finalize();
                        return cSoundStartResult_InvalidSoundId;
                    }
                    s32 waveResult = (u8)prepareWaveSound((nw::snd::internal::WaveSound*)waveSound, &soundInfo, &waveSoundInfo, startOffsetType, startOffset);
                    if (waveResult == 0) goto L22F;
                    waveSound->finalize();
                    result = waveResult;
                }
                return (SoundStartResult)result;
            }
            soundPlayer->allocPlayerHeap(sequenceSound);
            sequenceSoundInfo.mStartOffset = 0;
            sequenceSoundInfo.mChannelPriority = 0;
            bankIds = (s32)&sequenceSoundInfo;
            i = 2;
            sequenceSoundInfo.mAllocateTrackFlags = 0;
            sequenceSoundInfo.mIsReleasePriorityFix = false;
            do {
                field<s32>(bankIds, 0x4) = -1;
                i--;
                field<s32>(bankIds, 0x8) = -1;
                bankIds += 8;
            } while (i != 0);
            isSequenceFound = mSoundArchive->readSequenceSoundInfo(soundId, &sequenceSoundInfo);
            if (!isSequenceFound) {
                sequenceSound->finalize();
                return cSoundStartResult_InvalidSoundId;
            }
            if (sequenceDataInfo) {
                void* bankId = sequenceDataInfo[2];
                if ((s32)bankId != -1) sequenceSoundInfo.mBankIds[0] = (s32)bankId;
                void* bankId2 = sequenceDataInfo[3];
                if ((s32)bankId2 != -1) sequenceSoundInfo.mBankIds[1] = (s32)bankId2;
                void* bankId3 = sequenceDataInfo[4];
                if ((s32)bankId3 != -1) sequenceSoundInfo.mBankIds[2] = (s32)bankId3;
                void* bankId4 = sequenceDataInfo[5];
                if ((s32)bankId4 != -1) sequenceSoundInfo.mBankIds[3] = (s32)bankId4;
            }
            sequenceResult = (u8)prepareSequenceSound((nw::snd::internal::SequenceSound*)sequenceSound, &soundInfo, &sequenceSoundInfo, startOffsetType, startOffset, (nw::snd::SequenceDataInfo*)sequenceDataInfo);
            if (sequenceResult != 0) {
                sequenceSound->finalize();
                return (SoundStartResult)sequenceResult;
            }
        L22F:;
            if (!externalSoundPlayer || externalSoundPlayer->appendSound(sound)) {
                if (actor) sound->mSoundActor = actor;
                if (isHold) sound->setPlayerPriority(playerPriority);
                handle->attachSound(sound);
                return cSoundStartResult_Success;
            }
        }
        sound->finalize();
        return cSoundStartResult_Unknown;
    }
    return cSoundStartResult_InvalidSoundId;
}

void nw::ut::internal::LinkListImpl::eraseNode(nw::ut::internal::LinkListNode* node)
{
    nw::ut::internal::LinkListNode* next2;
    nw::ut::internal::LinkListNode* next = node->mNext;
    if (node != next) {
        do {
            next2 = node->mNext;
            nw::ut::internal::LinkListNode* prev = node->mPrev;
            next2->mPrev = prev;
            prev->mNext = next2;
            mCount = (s32)mCount - 1;
            node->mNext = NULL;
            node->mPrev = NULL;
            node = next2;
        } while (next2 != next);
    }
}

s32 strncmp(const char* a, const char* b, u32 length)
{
    char a3;
    char b2;
    s32 v;
    s32 v2;
    s32 v3;
    if ((((s32)a | (s32)b) & 3) == 0) {
        do {
            if (length < 4) goto L22;
            v = field<s32>(a, 0x0);
            a = &a[4];
            v2 = field<s32>(b, 0x0);
            b = &b[4];
            length = (s32)length - 4;
            v3 = v + (s32)(s32)0xFEFEFEFF & ~v & (s32)0x80808080;
        } while (v3 == 0 && v == v2);
        s32 v4 = (u8)v - (u8)v2;
        if ((v4 | v3 << 0x18) != 0) return v4;
        s32 v5 = (u16)v - (u16)v2;
        if ((v5 | v3 << 16) != 0) return v5;
        s32 v6 = (v & 0xFFFFFF) - (v2 & 0xFFFFFF);
        if ((v6 | v3 << 8) == 0) v6 = ((u32)v >> 0x18) - ((u32)v2 >> 0x18);
        return v6;
    }
L22:;
    if ((s32)length == 0) return 0;
    do {
        a3 = *a;
        const char* p = &a[1];
        b2 = *b;
        const char* p2 = &b[1];
        if (a3 == 0 || a3 != b2) break;
        s32 v7 = (s32)length - 1;
        if (v7 == 0) break;
        a3 = *p;
        a = &p[1];
        b2 = *p2;
        b = &p2[1];
        if (a3 == 0 || a3 != b2) break;
        length = v7 - 1;
    } while ((s32)length != 0);
    return a3 - b2;
}

void nw::snd::SoundHandle::attachSound(nw::snd::internal::BasicSound* sound)
{
    mSound = sound;
    if (sound->isAttachedGeneralHandle()) mSound->detachGeneralHandle();
    mSound->mGeneralHandle = this;
}

void nw::snd::SoundPlayer::sortPriorityList(nw::snd::internal::BasicSound* sound)
{
    mPriorityList.erase(&sound->mPriorityLink);
    insertPriorityList(sound);
}

void nw::snd::SoundPlayer::insertPriorityList(nw::snd::internal::BasicSound* sound)
{
    nw::ut::internal::LinkListNode* next = mPriorityList.mNode.mNext;
    s32 v = next != &mPriorityList.mNode ? 0 : 1;
    if ((v ^ 1) != 0) {
        s32 priority = sound->mAmbientPriority + sound->mPriority;
        while (usat<7>(priority) >= usat<7>(field<s32>(next, -0x94) + field<u8>(next, -0x4C))) {
            next = next->mNext;
            s32 v3 = next != &mPriorityList.mNode ? 0 : 1;
            if ((v3 ^ 1) == 0) break;
        }
    }
    mPriorityList.insert(next, &sound->mPriorityLink);
}

bool nw::snd::SoundPlayer::appendSound(nw::snd::internal::BasicSound* sound)
{
    s32 priority = usat<7>(sound->mPriority + sound->mAmbientPriority);
    if (mPlayableSoundCount != 0) {
        while (mSoundCount >= mPlayableSoundCount) {
            s32 lowestPrioritySound = (s32)((u8*)mPriorityList.mNode.mNext + -0xE4);
            if (lowestPrioritySound == 0 || priority < usat<7>(field<u8>(lowestPrioritySound, 0x98) + field<s32>(lowestPrioritySound, 0x50))) return false;
            vcall<void>(lowestPrioritySound, 0x10);
        }
        ((nw::ut::internal::LinkListImpl*)this)->insert(&mSoundList, &sound->mPlayerLink);
        insertPriorityList(sound);
        sound->mSoundPlayer = this;
        return true;
    }
    return false;
}

bool nw::snd::SoundPlayer::canPlaySound(s32 priority)
{
    s32 playableSoundCount = mPlayableSoundCount;
    if (playableSoundCount != 0) {
        if (mSoundCount >= playableSoundCount) {
            s32 lowestPrioritySound = (s32)((u8*)mPriorityList.mNode.mNext + -0xE4);
            if (lowestPrioritySound == 0 || usat<7>(field<s32>(lowestPrioritySound, 0x50) + field<u8>(lowestPrioritySound, 0x98)) > priority) return false;
        }
        return true;
    }
    return false;
}

void nw::snd::SoundPlayer::setPlayableSoundCount(s32 count)
{
    s32 playableSoundLimit = mPlayableSoundLimit;
    if (playableSoundLimit < count) {
        count = playableSoundLimit;
    } else if (count < 0) {
        count = 0;
    }
    mPlayableSoundCount = count;
    while (mSoundCount > mPlayableSoundCount) {
        nw::ut::internal::LinkListNode* next = mPriorityList.mNode.mNext;
        vcall<void>(((u8*)next + -0xE4), 0x10);
    }
}

nw::snd::internal::PlayerHeap* nw::snd::SoundPlayer::allocPlayerHeap(nw::snd::internal::BasicSound* sound)
{
    if ((s32)mHeapList.mCount == 0) return NULL;
    nw::ut::internal::LinkListNode* next = mHeapList.mNode.mNext;
    mHeapList.eraseNode(next);
    field<s32>(next, -0x14) = (s32)sound;
    sound->mPlayerHeap = (nw::snd::internal::PlayerHeap*)((u8*)next + -0x18);
    return (nw::snd::internal::PlayerHeap*)((u8*)next + -0x18);
}

void nw::snd::SoundPlayer::appendPlayerHeap(nw::snd::internal::PlayerHeap* heap)
{
    heap->mSoundPlayer = this;
    mHeapList.insert(&mHeapList.mNode, &heap->mPlayerLink);
}

nw::snd::SoundPlayer::SoundPlayer()
{
    mSoundCount = 0;
    mSoundList.mNext = &mSoundList;
    mSoundList.mPrev = &mSoundList;
    mPriorityList.mCount = 0;
    mPriorityList.mNode.mNext = &mPriorityList.mNode;
    mPriorityList.mNode.mPrev = &mPriorityList.mNode;
    mHeapList.mCount = 0;
    mHeapList.mNode.mNext = &mHeapList.mNode;
    mPlayableSoundCount = 1;
    mPlayableSoundLimit = 0x7FFFFFFF;
    mHeapList.mNode.mPrev = &mHeapList.mNode;
    mVolume = 1.0f;
    mLpfFreq = 0.0f;
    mBiquadFilterType = 0;
    mBiquadFilterValue = 0.0f;
    mMainSend = 0.0f;
    mFxSends[0] = 0.0f;
    mFxSends[1] = 0.0f;
}

// Makes the sound players and, for those that load data themselves, their heaps.
bool nw::snd::SoundArchivePlayer::setupSoundPlayers(nw::snd::SoundArchive* archive, void** buffer, void* bufferEnd)
{
    s32 b44[4];
    void* createdHeap;
    s32 playerCount = archive->getPlayerCount();
    field<s32>(b44, 0xC) = playerCount;
    void* buffer2 = *buffer;
    s32 playersEnd = (s32)((u8*)buffer2 + playerCount * 72 + 0x3) & ~3;
    if (playersEnd - (s32)bufferEnd <= 0) {
        *buffer = (void*)playersEnd;
        mSoundPlayers = (nw::snd::SoundPlayer*)buffer2;
        s32 i = 0;
        mSoundPlayerCount = field<s32>(b44, 0xC);
        s32 v2 = field<s32>(b44, 0xC);
        s32 v3 = 0;
        if ((u32)v2 > (u32)v3) {
            do {
                void* soundPlayer = buffer2;
                if (soundPlayer) new (soundPlayer) nw::snd::SoundPlayer();
                field<s32>(b44, 0x8) = (s32)soundPlayer;
                field<s32>(b44, 0x0) = 0;
                field<s32>(b44, 0x4) = 0;
                if (archive->readPlayerInfo(i | 0x4000000, (nw::snd::PlayerInfo*)b44)) {
                    ((nw::snd::SoundPlayer*)field<s32>(b44, 0x8))->setPlayableSoundCount(field<s32>(b44, 0x0));
                    if (field<s32>(b44, 0x4) != 0) {
                        s32 v8 = field<s32>(b44, 0x0);
                        for (s32 j = 0; v8 > j; j++) {
                            void* heapAddress = *buffer;
                            s32 v9 = field<s32>(b44, 0x4);
                            s32 heapEnd = (s32)((u8*)heapAddress + 0x23) & ~3;
                            if (heapEnd - (s32)bufferEnd <= 0) {
                                *buffer = (void*)heapEnd;
                                void* playerHeap = heapAddress;
                                if (heapAddress) {
                                    playerHeap = heapAddress;
                                    new (playerHeap) nw::snd::internal::PlayerHeap();
                                }
                                void* playerHeap2 = playerHeap;
                                void* heapMemory = (void*)((s32)((u8*)*buffer + 0x1F) & ~0x1F);
                                s32 heapMemoryEnd = (s32)((u8*)heapMemory + v9 + 0x3) & ~3;
                                *buffer = heapMemory;
                                if (heapMemoryEnd - (s32)bufferEnd <= 0) {
                                    *buffer = (void*)heapMemoryEnd;
                                    if (((nw::snd::internal::PlayerHeap*)playerHeap2)->create(heapMemory, v9)) {
                                        createdHeap = playerHeap2;
                                        goto L4E;
                                    }
                                }
                            }
                            createdHeap = NULL;
                        L4E:;
                            if (!createdHeap) return false;
                            ((nw::snd::SoundPlayer*)field<s32>(b44, 0x8))->appendPlayerHeap((nw::snd::internal::PlayerHeap*)createdHeap);
                            v8 = field<s32>(b44, 0x0);
                        }
                        field<s32>(field<s32>(b44, 0x8), 0x28) = v8;
                    }
                }
                i++;
                buffer2 = (u8*)buffer2 + 0x48;
                v2 = i;
                v3 = field<s32>(b44, 0xC);
            } while ((u32)v2 < (u32)v3);
        }
        return true;
    }
    return false;
}

SoundStartResult nw::snd::SoundArchivePlayer::setupSound(nw::snd::SoundHandle* handle, u32 soundId, bool isHold, nw::snd::SoundStartInfo* startInfo)
{
    return (SoundStartResult)(u8)setupSoundImpl(handle, soundId, NULL, NULL, isHold, startInfo);
}

u32 nw::snd::SoundArchivePlayer::getRequiredMemorySize(nw::snd::SoundArchive* archive)
{
    nw::snd::PlayerInfo playerInfo;
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo;
    s32 playerCount = archive->getPlayerCount();
    s32 requiredSize = playerCount * 0x48 + 3 & ~3;
    for (s32 i = 0; (u32)i < (u32)playerCount; i++) {
        playerInfo.mPlayableSoundCount = 0;
        playerInfo.mHeapSize = 0;
        if (archive->readPlayerInfo(i | 0x4000000, &playerInfo) && playerInfo.mHeapSize != 0) {
            s32 playableSoundCount = playerInfo.mPlayableSoundCount;
            if (playableSoundCount > 0) {
                if ((playableSoundCount & 1) != 0) requiredSize = (playerInfo.mHeapSize + 3 & ~3) + (requiredSize + 0x3F & ~0x1F);
                s32 playableSoundCount2 = playerInfo.mPlayableSoundCount;
                s32 pairNum = playableSoundCount2 >> 1;
                if (pairNum != 0) {
                    s32 alignedHeapSize = playerInfo.mHeapSize + 3 & ~3;
                    do {
                        pairNum--;
                        requiredSize = alignedHeapSize + ((requiredSize + 0x3F & ~0x1F) + alignedHeapSize + 0x3F & ~0x1F);
                    } while (pairNum != 0);
                }
            }
        }
    }
    if (archive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo)) {
        s32 sequenceTrackCount = soundArchivePlayerInfo.mSequenceTrackCount;
        s32 v6 = sequenceTrackCount * 0x11;
        requiredSize = (v6 * 0xC + 3 & ~3) + ((soundArchivePlayerInfo.mStreamSoundCount * 0x22F0 + 3 & ~3) + ((soundArchivePlayerInfo.mSequenceSoundCount * 0x4C4 + 3 & ~3) + requiredSize + (soundArchivePlayerInfo.mWaveSoundCount * 0x450 + 3 & ~3)));
    }
    return requiredSize;
}

SoundStartResult nw::snd::SoundArchivePlayer::prepareWaveSound(nw::snd::internal::WaveSound* sound, nw::snd::SoundInfo* soundInfo, nw::snd::WaveSoundInfo* waveSoundInfo, s32 startOffsetType, s32 startOffset)
{
    nw::snd::internal::WaveSoundLoadInfo waveSoundLoadInfo;
    nw::snd::internal::driver::WaveSoundStartInfo waveSoundStartInfo;
    s32 loadItemInfo[2];
    s32 offsetType;
    s32 isNeedLoad = 0;
    nw::snd::internal::PlayerHeap* playerHeap = sound->mPlayerHeap;
    ((nw::snd::internal::LoadItemInfo*)loadItemInfo)->mItemId = -1;
    ((nw::snd::internal::LoadItemInfo*)loadItemInfo)->mAddress = (void*)isNeedLoad;
    s32 offset = startOffset;
    void* waveSoundFile = mSoundDataManager->getFileAddressOf(soundInfo->mFileId);
    s32 soundId = sound->mSoundId;
    ((nw::snd::internal::LoadItemInfo*)loadItemInfo)->mAddress = waveSoundFile;
    ((nw::snd::internal::LoadItemInfo*)loadItemInfo)->mItemId = soundId;
    if (waveSoundFile) {
        nw::snd::SoundDataManager* soundDataManager = mSoundDataManager;
        bool isWaveArchiveLoaded = nw::snd::internal::isWaveSoundWaveArchiveLoaded((nw::ut::BinaryFileHeader*)waveSoundFile, waveSoundInfo->mIndex, mSoundArchive, soundDataManager ? &((nw::snd::internal::SoundArchiveLoader&)*soundDataManager) : (nw::snd::internal::SoundArchiveLoader*)(void*)soundDataManager);
        if (isWaveArchiveLoaded) goto L29;
        if (!playerHeap) return cSoundStartResult_NoWaveArchiveData;
    } else if (!playerHeap) {
        return cSoundStartResult_NoWaveSoundData;
    }
    isNeedLoad = 1;
L29:;
    if (startOffsetType == 0) {
        offsetType = 1;
    } else if (startOffsetType != 1 && startOffsetType == 2) {
        offsetType = 0;
    } else {
        offsetType = 0;
        offset = offsetType;
    }
    s32 index = waveSoundInfo->mIndex;
    waveSoundStartInfo.mStartOffsetType = offsetType;
    waveSoundStartInfo.mIndex = index;
    waveSoundStartInfo.mCallback = &mWaveSoundCallback;
    waveSoundStartInfo.mStartOffset = offset;
    waveSoundStartInfo.mCallbackArg = soundInfo->mFileId;
    if (isNeedLoad == 0) {
        sound->prepare(waveSoundFile, &waveSoundStartInfo, true);
    } else {
        waveSoundLoadInfo.mSoundArchive = mSoundArchive;
        waveSoundLoadInfo.mSoundDataManager = mSoundDataManager;
        waveSoundLoadInfo.mWaveSoundData = ((nw::snd::internal::LoadItemInfo*)loadItemInfo);
        sound->registerDataLoadTask(&waveSoundLoadInfo, &waveSoundStartInfo);
    }
    sound->setInitialVolume((f32)soundInfo->mVolume * 0.007874016f);
    sound->setPanMode(soundInfo->mPanMode);
    sound->setPanCurve(soundInfo->mPanCurve);
    sound->setChannelPriority(waveSoundInfo->mChannelPriority);
    sound->setReleasePriorityFix(waveSoundInfo->mIsReleasePriorityFix);
    return cSoundStartResult_Success;
}

SoundStartResult nw::snd::SoundArchivePlayer::prepareSequenceSound(nw::snd::internal::SequenceSound* sound, nw::snd::SoundInfo* soundInfo, nw::snd::SequenceSoundInfo* sequenceSoundInfo, s32 startOffsetType, s32 startOffset, nw::snd::SequenceDataInfo* dataInfo)
{
    nw::snd::internal::SequenceSoundLoadInfo sequenceSoundLoadInfo;
    s32 fileReader[3];
    s32 bankFileId;
    s32 labelReader[3];
    nw::snd::internal::driver::SequenceSoundStartInfo sequenceSoundStartInfo;
    nw::snd::internal::LoadItemInfo banks[4];
    s32 loadItemInfo[2];
    u32 b40;
    u32 b3c;
    s32 offsetType;
    s32 bankIds;
    void* sequenceFile = mSoundDataManager->getFileAddressOf(soundInfo->mFileId);
    b3c = sequenceSoundInfo->mStartOffset;
    b40 = sequenceSoundInfo->mAllocateTrackFlags;
    if (dataInfo) {
        void* sequenceData = dataInfo->mSequenceData;
        if (sequenceData) sequenceFile = sequenceData;
        new (labelReader) nw::snd::internal::SequenceSoundFileReader((nw::snd::internal::SequenceFileHeader*)sequenceFile);
        const char* startLabel = dataInfo->mStartLabel;
        if (startLabel) {
            bool offsetByLabel = ((nw::snd::internal::SequenceSoundFileReader*)labelReader)->getOffsetByLabel(startLabel, &b3c);
            if (!offsetByLabel) return cSoundStartResult_LabelNotFound;
            b3c = nw::snd::internal::parseAllocateTracks((void*)field<s32>(labelReader, 0x4), b3c, &b40);
        }
    }
    s32 isNeedLoad = 0;
    nw::snd::internal::PlayerHeap* playerHeap = sound->mPlayerHeap;
    ((nw::snd::internal::LoadItemInfo*)loadItemInfo)->mAddress = (void*)isNeedLoad;
    ((nw::snd::internal::LoadItemInfo*)loadItemInfo)->mItemId = -1;
    constructArray(banks, (void*)&construct<nw::snd::internal::LoadItemInfo>, 8, 4);
    ((nw::snd::internal::LoadItemInfo*)loadItemInfo)->mItemId = sound->mSoundId;
    ((nw::snd::internal::LoadItemInfo*)loadItemInfo)->mAddress = sequenceFile;
    if (!sequenceFile) {
        if (!playerHeap) return cSoundStartResult_NoSequenceData;
        isNeedLoad = 1;
    }
    if (!dataInfo) {
        banks[0].mItemId = sequenceSoundInfo->mBankIds[0];
        banks[1].mItemId = sequenceSoundInfo->mBankIds[1];
        banks[2].mItemId = sequenceSoundInfo->mBankIds[2];
        bankIds = sequenceSoundInfo->mBankIds[3];
    } else {
        banks[0].mItemId = dataInfo->mBankIds[0];
        banks[1].mItemId = dataInfo->mBankIds[1];
        banks[2].mItemId = dataInfo->mBankIds[2];
        bankIds = dataInfo->mBankIds[3];
    }
    banks[3].mItemId = bankIds;
    for (s32 i = 0; (u32)i < 4; i++) {
        nw::snd::internal::LoadItemInfo* bank = &banks[i];
        bankFileId = -1;
        bool isBankFound = mSoundArchive->readBankInfo(bank->mItemId, &bankFileId);
        if (isBankFound) {
            void* bankFile = mSoundDataManager->getFileAddressOf(bankFileId);
            bank->mAddress = bankFile;
            if (bankFile) {
                nw::snd::SoundDataManager* soundDataManager = mSoundDataManager;
                bool isWaveArchiveLoaded = nw::snd::internal::isBankWaveArchiveLoaded((nw::ut::BinaryFileHeader*)bankFile, mSoundArchive, soundDataManager ? &((nw::snd::internal::SoundArchiveLoader&)*soundDataManager) : (nw::snd::internal::SoundArchiveLoader*)(void*)soundDataManager);
                if (isWaveArchiveLoaded) goto L7F;
                if (!playerHeap) return cSoundStartResult_NoWaveArchiveData;
            } else if (!playerHeap) {
                return cSoundStartResult_NoBankData;
            }
            isNeedLoad = 1;
            break;
        }
    L7F:;
    }
    sound->setup(mSequenceTrackAllocator, b40, &mSequenceCallback);
    sound->setInitialVolume((f32)soundInfo->mVolume * 0.007874016f);
    sound->setPanMode(soundInfo->mPanMode);
    sound->setPanCurve(soundInfo->mPanCurve);
    sound->setChannelPriority(sequenceSoundInfo->mChannelPriority);
    sound->setReleasePriorityFix(sequenceSoundInfo->mIsReleasePriorityFix);
    sound->setUserProcCallback(mSequenceUserProcCallback, mSequenceUserProcArg);
    if (startOffsetType == 0) {
        offsetType = 1;
    } else {
        offsetType = 0;
        if (startOffsetType != 1) startOffset = 0;
    }
    sequenceSoundStartInfo.mStartOffsetType = offsetType;
    sequenceSoundStartInfo.mSequenceOffset = b3c;
    sequenceSoundStartInfo.mStartOffset = startOffset;
    if (isNeedLoad == 0) {
        new (fileReader) nw::snd::internal::SequenceSoundFileReader((nw::snd::internal::SequenceFileHeader*)sequenceFile);
        sound->prepare((void*)field<s32>(fileReader, 0x4), &sequenceSoundStartInfo, (nw::snd::internal::LoadItemInfo*)banks, true);
    } else {
        sequenceSoundLoadInfo.mSoundArchive = mSoundArchive;
        nw::snd::SoundDataManager* soundDataManager2 = mSoundDataManager;
        sequenceSoundLoadInfo.mBanks = (nw::snd::internal::LoadItemInfo*)banks;
        sequenceSoundLoadInfo.mSoundDataManager = soundDataManager2;
        sequenceSoundLoadInfo.mSequenceData = ((nw::snd::internal::LoadItemInfo*)loadItemInfo);
        bool isRegistered = sound->registerDataLoadTask(&sequenceSoundLoadInfo, &sequenceSoundStartInfo);
        if (!isRegistered) return cSoundStartResult_CannotLoadData;
    }
    return cSoundStartResult_Success;
}

u32 nw::snd::SoundArchivePlayer::getRequiredStreamBufferSize(nw::snd::SoundArchive* archive)
{
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo;
    s32 streamChannelCount = 0;
    if (archive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo)) streamChannelCount = soundArchivePlayerInfo.mStreamChannelCount;
    return streamChannelCount * 0xA000;
}

// Divides the buffer among the players, the sound objects of all three types and the sequence tracks.
bool nw::snd::SoundArchivePlayer::setupInstances(nw::snd::SoundArchive* archive, void* buffer, u32 size)
{
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo;
    void* nextAddress;
    nw::snd::internal::StreamSound* streamSound2;
    nw::snd::internal::SequenceSound* sequenceSound2;
    nw::snd::internal::WaveSound* waveSound2;
    nextAddress = buffer;
    if (setupSoundPlayers(archive, &nextAddress, (u8*)buffer + size)) {
        if (archive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo)) {
            s32 sequenceSoundAddress = (s32)nextAddress;
            s32 sequenceSoundSize = soundArchivePlayerInfo.mSequenceSoundCount * 0x4C4;
            s32 sequenceSoundEnd = sequenceSoundAddress + sequenceSoundSize + 3 & ~3;
            if ((s32)(sequenceSoundEnd - (s32)((u8*)buffer + size)) > 0) return false;
            s32 i = 0;
            s32 sequenceSoundNum = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xD6DF43FD * (u32)sequenceSoundSize)) >> 32) >> 0xA;
            s32 v6 = sequenceSoundNum;
            s32 v7 = 0;
            if ((u32)v6 > (u32)v7) {
                do {
                    nw::snd::internal::SequenceSound* sequenceSound = (nw::snd::internal::SequenceSound*)sequenceSoundAddress;
                    if (!sequenceSound) {
                        sequenceSound2 = NULL;
                    } else {
                        new (sequenceSound) nw::snd::internal::SequenceSound(&mSequenceSoundInstances);
                        sequenceSound2 = sequenceSound;
                    }
                    mSequenceSoundInstances.mFreeList.insert(&mSequenceSoundInstances.mFreeList.mNode, &sequenceSound2->mInstanceLink);
                    i++;
                    v6 = i;
                    v7 = sequenceSoundNum;
                    sequenceSoundAddress += 0x4C4;
                } while ((u32)v6 < (u32)v7);
            }
            s32 waveSoundCount = soundArchivePlayerInfo.mWaveSoundCount;
            s32 waveSoundAddress = sequenceSoundEnd;
            nextAddress = (void*)sequenceSoundEnd;
            s32 waveSoundEnd = sequenceSoundEnd + waveSoundCount * 0x450 + 3 & ~3;
            if ((s32)(waveSoundEnd - (s32)((u8*)buffer + size)) > 0) return false;
            s32 j = 0;
            s32 waveSoundNum = (u32)(s32)(((s64)((u64)(u32)0x76B981DB * (u32)(waveSoundCount * 0x450))) >> 32) >> 9;
            s32 v14 = waveSoundNum;
            s32 v15 = 0;
            if ((u32)v14 > (u32)v15) {
                do {
                    nw::snd::internal::WaveSound* waveSound = (nw::snd::internal::WaveSound*)waveSoundAddress;
                    if (!waveSound) {
                        waveSound2 = NULL;
                    } else {
                        new (waveSound) nw::snd::internal::WaveSound(&mWaveSoundInstances);
                        waveSound2 = waveSound;
                    }
                    mWaveSoundInstances.mFreeList.insert(&mWaveSoundInstances.mFreeList.mNode, &waveSound2->mInstanceLink);
                    j++;
                    v14 = j;
                    v15 = waveSoundNum;
                    waveSoundAddress += 0x450;
                } while ((u32)v14 < (u32)v15);
            }
            nextAddress = (void*)waveSoundEnd;
            s32 streamSoundAddress = waveSoundEnd;
            s32 streamSoundSize = soundArchivePlayerInfo.mStreamSoundCount * 0x22F0;
            void* streamSoundEnd = (void*)(waveSoundEnd + streamSoundSize + 3 & ~3);
            if ((s32)(s32)((u8*)streamSoundEnd + -(s32)buffer - size) > 0) return false;
            s32 k = 0;
            s32 streamSoundNum = (u32)(s32)(((s64)((u64)(u32)0x753CE8A5 * (u32)streamSoundSize)) >> 32) >> 0xC;
            s32 v22 = streamSoundNum;
            s32 v23 = 0;
            if ((u32)v22 > (u32)v23) {
                do {
                    nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)streamSoundAddress;
                    if (!streamSound) {
                        streamSound2 = NULL;
                    } else {
                        new (streamSound) nw::snd::internal::StreamSound(&mStreamSoundInstances);
                        streamSound2 = streamSound;
                    }
                    mStreamSoundInstances.mFreeList.insert(&mStreamSoundInstances.mFreeList.mNode, &streamSound2->mInstanceLink);
                    k++;
                    v22 = k;
                    v23 = streamSoundNum;
                    streamSoundAddress += 0x22F0;
                } while ((u32)v22 < (u32)v23);
            }
            s32 sequenceTrackCount = soundArchivePlayerInfo.mSequenceTrackCount;
            nextAddress = streamSoundEnd;
            s32 sequenceTrackEnd = (s32)((u8*)streamSoundEnd + sequenceTrackCount * 204 + 0x3) & ~3;
            if ((s32)(sequenceTrackEnd - (s32)((u8*)buffer + size)) > 0) return false;
            mMmlSequenceTrackAllocator.create(streamSoundEnd, sequenceTrackCount * 0xCC);
            nextAddress = (void*)sequenceTrackEnd;
        }
        mSoundArchive = archive;
        mSetupBuffer = (s32)buffer;
        mSetupBufferSize = size;
        return true;
    }
    return false;
}

nw::snd::SoundArchivePlayer::SoundArchivePlayer()
{
    mSoundArchive = NULL;
    mSequenceCallback.mSoundArchivePlayer = this;
    mWaveSoundCallback.mSoundArchivePlayer = this;
    mSequenceUserProcCallback = 0;
    mSequenceUserProcArg = 0;
    mSoundPlayerCount = 0;
    mSoundPlayers = NULL;
    mSequenceSoundInstances.mPriorityList.mCount = 0;
    mSequenceSoundInstances.mPriorityList.mNode.mNext = &mSequenceSoundInstances.mPriorityList.mNode;
    mSequenceSoundInstances.mFreeList.mCount = 0;
    mSequenceSoundInstances.mPriorityList.mNode.mPrev = &mSequenceSoundInstances.mPriorityList.mNode;
    mSequenceSoundInstances.mFreeList.mNode.mNext = &mSequenceSoundInstances.mFreeList.mNode;
    mWaveSoundInstances.mPriorityList.mCount = 0;
    mSequenceSoundInstances.mFreeList.mNode.mPrev = &mSequenceSoundInstances.mFreeList.mNode;
    mWaveSoundInstances.mPriorityList.mNode.mNext = &mWaveSoundInstances.mPriorityList.mNode;
    mWaveSoundInstances.mFreeList.mCount = 0;
    mWaveSoundInstances.mPriorityList.mNode.mPrev = &mWaveSoundInstances.mPriorityList.mNode;
    mWaveSoundInstances.mFreeList.mNode.mNext = &mWaveSoundInstances.mFreeList.mNode;
    mStreamSoundInstances.mPriorityList.mCount = 0;
    mWaveSoundInstances.mFreeList.mNode.mPrev = &mWaveSoundInstances.mFreeList.mNode;
    mStreamSoundInstances.mPriorityList.mNode.mNext = &mStreamSoundInstances.mPriorityList.mNode;
    mStreamSoundInstances.mFreeList.mCount = 0;
    mStreamSoundInstances.mPriorityList.mNode.mPrev = &mStreamSoundInstances.mPriorityList.mNode;
    mStreamSoundInstances.mFreeList.mNode.mNext = &mStreamSoundInstances.mFreeList.mNode;
    mStreamSoundInstances.mFreeList.mNode.mPrev = &mStreamSoundInstances.mFreeList.mNode;
    mMmlSequenceTrackAllocator.mMmlParser = &mMmlParser;
    mMmlSequenceTrackAllocator.mTrackPool.mNext = NULL;
    mSetupBuffer = 0;
    mSetupBufferSize = 0;
}

void nw::snd::internal::BasicSound::setFrontBypass(bool isFrontBypass)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(6);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0xB;
    field<s32>(command, 0x10) = (s32)getBasicSoundPlayer();
    field<u8>(command, 0x14) = isFrontBypass;
    instance->pushCommand(command);
}

void nw::snd::internal::BasicSound::setPlayerPriority(s32 priority)
{
    mPriority = priority;
    nw::snd::SoundPlayer* soundPlayer = mSoundPlayer;
    if (soundPlayer) soundPlayer->sortPriorityList(this);
    onUpdatePlayerPriority();
}

s32 nw::snd::internal::BasicSound::getAmbientPriority(nw::snd::internal::AmbientInfo* info, u32 soundId)
{
    S_0022ABB8__0* paramUpdateCallback = info->mParamUpdateCallback;
    if (paramUpdateCallback) return vcall<s32>(paramUpdateCallback, 0xC, (s32)info->mArg, soundId, (s32)paramUpdateCallback);
    return 0;
}

void nw::snd::internal::BasicSound::detachGeneralHandle()
{
    mGeneralHandle->detachSound();
}

bool nw::snd::internal::BasicSound::isAttachedGeneralHandle()
{
    s32 generalHandle = (s32)mGeneralHandle;
    if (generalHandle != 0) generalHandle = 1;
    return generalHandle;
}

void nw::snd::internal::StreamSound::setup(nw::snd::internal::driver::StreamBufferPool* bufferPool, s32 allocChannelCount, u32 allocTrackFlags)
{
    mAllocateTrackFlags = allocTrackFlags;
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(8);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x27;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<s32>(command, 0x14) = (s32)bufferPool;
    field<s32>(command, 0x18) = allocChannelCount;
    field<u16>(command, 0x1C) = allocTrackFlags;
    instance->pushCommand(command);
}

void nw::snd::internal::StreamSound::prepare(s32 startOffsetType, s32 startOffset, nw::snd::SoundArchive* archive, s32 fileId)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(0xB);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x28;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<s32>(command, 0x14) = (s32)mFileStreamBuffer;
    field<s32>(command, 0x18) = 0x200;
    field<s32>(command, 0x1C) = (s32)archive;
    field<s32>(command, 0x20) = fileId;
    field<s32>(command, 0x24) = startOffsetType;
    field<s32>(command, 0x28) = startOffset;
    instance->pushCommand(command);
}

void nw::snd::internal::SequenceSound::setChannelPriority(s32 priority)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(6);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 16;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<s32>(command, 0x14) = priority;
    instance->pushCommand(command);
}

void nw::snd::internal::SequenceSound::writeTrackVariable(s32 trackNo, s32 varNo, s32 value)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(8);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x15;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<s32>(command, 0x14) = trackNo;
    field<s32>(command, 0x18) = varNo;
    field<s32>(command, 0x1C) = value;
    instance->pushCommand(command);
}

void nw::snd::internal::SequenceSound::writeGlobalVariable(s32 varNo, s32 value)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(8);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x14;
    field<s32>(command, 0x18) = varNo;
    field<s32>(command, 0x1C) = value;
    instance->pushCommand(command);
}

bool nw::snd::internal::SequenceSound::registerDataLoadTask(nw::snd::internal::SequenceSoundLoadInfo* loadInfo, nw::snd::internal::driver::SequenceSoundStartInfo* startInfo)
{
    nw::snd::internal::PlayerHeap* playerHeap = mPlayerHeap;
    if (!playerHeap) return false;
    mPlayerHeapDataManager.initialize(loadInfo->mSoundArchive);
    mLoadTask.mPlayerHeapDataManager = &mPlayerHeapDataManager;
    mLoadTask.mPlayerHeap = playerHeap;
    mLoadTask.mCallback = (void*)&nw::snd::internal::SequenceSound::onDataLoaded;
    mLoadTask.mCallbackArg = this;
    mLoadTask.mSoundDataManager = loadInfo->mSoundDataManager;
    mLoadTask.mSoundArchive = loadInfo->mSoundArchive;
    mLoadTask.mSequenceData = *loadInfo->mSequenceData;
    mLoadTask.mBanks[0] = *loadInfo->mBanks;
    copy<2>(&mLoadTask.mBanks[1], (u8*)loadInfo->mBanks + 0x8);
    copy<2>(&mLoadTask.mBanks[2], (u8*)loadInfo->mBanks + 0x10);
    copy<2>(&mLoadTask.mBanks[3], (u8*)loadInfo->mBanks + 0x18);
    mStartInfo = *startInfo;
    mIsLoading = true;
    playerHeap->clear();
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(5);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x39;
    field<s32>(command, 0x10) = (s32)&mLoadTask;
    instance->pushCommand(command);
    return true;
}

void nw::snd::internal::SequenceSound::setReleasePriorityFix(bool isFix)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(6);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x11;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<u8>(command, 0x14) = isFix;
    instance->pushCommand(command);
}

void nw::snd::internal::SequenceSound::setUserProcCallback(s32 callback, s32 arg)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(7);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x12;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<s32>(command, 0x14) = callback;
    field<s32>(command, 0x18) = arg;
    instance->pushCommand(command);
}

void nw::snd::internal::SequenceSound::setup(nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator, u32 allocTracks, nw::snd::internal::SequenceNoteOnCallback* callback)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(8);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0xC;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<s32>(command, 0x14) = (s32)trackAllocator;
    field<s32>(command, 0x18) = allocTracks;
    field<s32>(command, 0x1C) = (s32)callback;
    instance->pushCommand(command);
}

void nw::snd::internal::SequenceSound::prepare(void* sequenceData, nw::snd::internal::driver::SequenceSoundStartInfo* startInfo, nw::snd::internal::LoadItemInfo* banks, bool isPrepared)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(0xC);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0xD;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<s32>(command, 0x14) = (s32)sequenceData;
    field<s32>(command, 0x18) = startInfo->mSequenceOffset;
    field<s32>(command, 0x1C) = (s32)banks->mAddress;
    field<s32>(command, 0x20) = field<s32>(banks, 0xC);
    field<s32>(command, 0x24) = field<s32>(banks, 0x14);
    field<s32>(command, 0x28) = field<s32>(banks, 0x1C);
    field<u8>(command, 0x2C) = isPrepared;
    instance->pushCommand(command);
    s32 startOffset = startInfo->mStartOffset;
    if (startOffset <= 0) return;
    u8 startOffsetType = startInfo->mStartOffsetType;
    nw::snd::internal::DriverCommandManager* instance3 = nw::snd::internal::DriverCommandManager::getInstance();
    void* offsetCommand = instance3->allocCommand(7);
    field<s32>(offsetCommand, 0xC) = instance3->mWriteIndex;
    field<u8>(offsetCommand, 0x4) = 0xE;
    field<s32>(offsetCommand, 0x18) = startOffset;
    field<s32>(offsetCommand, 0x14) = startOffsetType;
    field<s32>(offsetCommand, 0x10) = (s32)&mPlayer;
    instance3->pushCommand(offsetCommand);
}

void nw::snd::internal::PlayerHeapDataManager::initialize(nw::snd::SoundArchive* archive)
{
    if (mIsInitialized) return;
    mIsInitialized = true;
    mIsFinalized = false;
    mFiles[0].mFileId = -1;
    s32 v = 0;
    nw::snd::internal::PlayerHeapFile* playerHeapFile = &mFiles[0];
    s32 i = 4;
    mFiles[0].mAddress = NULL;
    do {
        s32 v2 = (s32)((u8*)this + v * 8);
        field<s32>(playerHeapFile, 0x8) = -1;
        field<s32>(v2, 0x21C) = 0;
        field<s32>(playerHeapFile, 0x10) = -1;
        playerHeapFile = (nw::snd::internal::PlayerHeapFile*)((u8*)playerHeapFile + 0x10);
        i--;
        v += 2;
        field<s32>(v2, 0x224) = 0;
    } while (i != 0);
    ((nw::snd::internal::SoundArchiveLoader&)*this).setSoundArchive(archive);
}

bool nw::snd::internal::ExternalSoundPlayer::appendSound(nw::snd::internal::BasicSound* sound)
{
    s32 priority = usat<7>(sound->mPriority + sound->mAmbientPriority);
    if (mPlayableCount != 0) {
        while ((s32)mSoundList.mCount >= mPlayableCount) {
            nw::ut::internal::LinkListNode* next = mSoundList.mNode.mNext;
            s32 lowestPriority = 128;
            s32 lowestPrioritySound = 0;
            for (;;) {
                s32 v6 = next != &mSoundList.mNode ? 0 : 1;
                if ((v6 ^ 1) == 0) break;
                s32 otherPriority = usat<7>(field<u8>(next, -0x54) + field<s32>(next, -0x9C));
                s32 earlierLowest = lowestPriority;
                if (earlierLowest > otherPriority) lowestPrioritySound = (s32)((u8*)next + -0xEC);
                next = next->mNext;
                if (earlierLowest > otherPriority) lowestPriority = otherPriority;
            }
            if (lowestPrioritySound == 0 || priority < usat<7>(field<u8>(lowestPrioritySound, 0x98) + field<s32>(lowestPrioritySound, 0x50))) return false;
            vcall<void>(lowestPrioritySound, 0x10);
        }
        ((nw::ut::internal::LinkListImpl*)this)->insert(&mSoundList.mNode, &sound->mExternalPlayerLink);
        sound->mExternalSoundPlayer = this;
        return true;
    }
    return false;
}

bool nw::snd::internal::ExternalSoundPlayer::canPlaySound(s32 priority)
{
    s32 playableCount = mPlayableCount;
    if (playableCount != 0) {
        if ((s32)mSoundList.mCount >= playableCount) {
            nw::snd::internal::BasicSound* lowestPrioritySound = getLowestPrioritySound();
            if (!lowestPrioritySound || usat<7>(lowestPrioritySound->mAmbientPriority + lowestPrioritySound->mPriority) > priority) return false;
        }
        return true;
    }
    return false;
}

nw::snd::internal::BasicSound* nw::snd::internal::ExternalSoundPlayer::getLowestPrioritySound()
{
    nw::ut::internal::LinkListNode* next = mSoundList.mNode.mNext;
    s32 lowestPriority = 128;
    s32 lowestPrioritySound = 0;
    for (;;) {
        s32 v3 = next != &mSoundList.mNode ? 0 : 1;
        if ((v3 ^ 1) == 0) break;
        s32 priority = usat<7>(field<u8>(next, -0x54) + field<s32>(next, -0x9C));
        s32 earlierLowest = lowestPriority;
        if (earlierLowest > priority) lowestPrioritySound = (s32)((u8*)next + -0xEC);
        next = next->mNext;
        if (earlierLowest > priority) lowestPriority = priority;
    }
    return (nw::snd::internal::BasicSound*)lowestPrioritySound;
}

void nw::snd::internal::ExternalSoundPlayer::finalize(nw::snd::SoundActor* actor)
{
    s32 v5;
    nw::ut::internal::LinkListNode* next = mSoundList.mNode.mNext;
    s32 v = next != &mSoundList.mNode ? 0 : 1;
    if ((v ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* linkListNode = next;
            next = next->mNext;
            ((nw::snd::internal::BasicSound*)((u8*)linkListNode + -0xEC))->detachSoundActor();
            ((nw::ut::internal::LinkListImpl*)this)->erase(linkListNode);
            ((nw::snd::internal::BasicSound*)((u8*)linkListNode + -0xEC))->detachExternalSoundPlayer();
            v5 = next != &mSoundList.mNode ? 0 : 1;
        } while ((v5 ^ 1) != 0);
    }
}

nw::snd::internal::ExternalSoundPlayer::ExternalSoundPlayer()
{
    mSoundList.mCount = 0;
    mSoundList.mNode.mNext = &mSoundList.mNode;
    mSoundList.mNode.mPrev = &mSoundList.mNode;
    mPlayableCount = 1;
}

nw::snd::internal::ExternalSoundPlayer::~ExternalSoundPlayer()
{
    s32 v3;
    nw::ut::internal::LinkListNode* next = mSoundList.mNode.mNext;
    s32 v = next != &mSoundList.mNode ? 0 : 1;
    if ((v ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* linkListNode = next;
            next = next->mNext;
            ((nw::snd::internal::BasicSound*)((u8*)linkListNode + -0xEC))->detachExternalSoundPlayer();
            v3 = next != &mSoundList.mNode ? 0 : 1;
        } while ((v3 ^ 1) != 0);
    }
}

void nw::snd::internal::DriverCommandManager::processCommand()
{
    s32 b10;
    while (((nn::os::BlockingQueue*)this)->tryDequeue_002298DC(&b10)) {
        nw::snd::internal::processDriverCommands((nw::snd::internal::DriverCommand*)b10);
        set_cp15<7, 10, 0, 5>(0);
        mReplyQueue.enqueue_00392930(b10);
    }
}

u32* nw::snd::internal::DriverCommandManager::tryAllocMemory(u32 wordCount)
{
    u32* commandMemory = NULL;
    if (mIsMemoryFull) return NULL;
    u32 writeIndex = mWriteIndex;
    u32 readIndex = mReadIndex;
    if (readIndex <= writeIndex) {
        if (writeIndex + wordCount <= mCommandMemoryWordCount) {
            u32* commandMemory2 = mCommandMemory;
            mWriteIndex = writeIndex + wordCount;
            commandMemory = &commandMemory2[writeIndex];
        } else {
            if (readIndex < wordCount) return commandMemory;
            commandMemory = mCommandMemory;
            mWriteIndex = wordCount;
        }
    } else {
        if (wordCount + writeIndex > readIndex) return commandMemory;
        u32* commandMemory3 = mCommandMemory;
        mWriteIndex = wordCount + writeIndex;
        commandMemory = &commandMemory3[writeIndex];
    }
    if (commandMemory && (s32)mWriteIndex == (s32)readIndex) mIsMemoryFull = true;
    return commandMemory;
}

void nw::snd::internal::DriverCommandManager::construct()
{
    mSendQueue.mNotEmptySemaphore.mCount = 0;
    mSendQueue.mNotEmptySemaphore.mWaitingNum = 0;
    mSendQueue.mNotFullSemaphore.mCount = 0;
    mSendQueue.mNotFullSemaphore.mWaitingNum = 0;
    mSendQueue.mLock.mLock = 0;
    mSendQueue.mLock.mOwner = 0;
    mSendQueue.mLock.mLockCount = -1;
    mSendQueue.mWaitingDequeueNum = 0;
    mSendQueue.mWaitingEnqueueNum = 0;
    mReplyQueue.mNotEmptySemaphore.mCount = 0;
    mReplyQueue.mNotEmptySemaphore.mWaitingNum = 0;
    mReplyQueue.mNotFullSemaphore.mCount = 0;
    mReplyQueue.mNotFullSemaphore.mWaitingNum = 0;
    mReplyQueue.mLock.mLock = 0;
    mReplyQueue.mLock.mOwner = 0;
    mReplyQueue.mLock.mLockCount = -1;
    mReplyQueue.mWaitingDequeueNum = 0;
    mReplyQueue.mWaitingEnqueueNum = 0;
}

// A sequence that begins with a list of the tracks it needs skips that command.
u32 nw::snd::internal::parseAllocateTracks(void* sequenceData, u32 offset, u32* outTracks)
{
    u32 sequenceOffset = offset;
    if (field<u8>(sequenceData, offset) != 0xFE) {
        *outTracks = 1;
    } else {
        sequenceOffset = (s32)sequenceOffset + 3;
        *outTracks = field<u8>(sequenceData, offset + 0x2) | field<u8>(sequenceData, offset + 0x1) << 8;
    }
    return sequenceOffset;
}

void nw::snd::internal::WaveSound::setChannelPriority(s32 priority)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(6);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x25;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<s32>(command, 0x14) = priority;
    instance->pushCommand(command);
}

bool nw::snd::internal::WaveSound::registerDataLoadTask(nw::snd::internal::WaveSoundLoadInfo* loadInfo, nw::snd::internal::driver::WaveSoundStartInfo* startInfo)
{
    nw::snd::internal::PlayerHeap* playerHeap = mPlayerHeap;
    if (!playerHeap) return false;
    mPlayerHeapDataManager.initialize(loadInfo->mSoundArchive);
    mLoadTask.mPlayerHeapDataManager = &mPlayerHeapDataManager;
    mLoadTask.mPlayerHeap = playerHeap;
    mLoadTask.mCallback = (void*)&nw::snd::internal::WaveSound::onDataLoaded;
    mLoadTask.mCallbackArg = this;
    mLoadTask.mSoundDataManager = loadInfo->mSoundDataManager;
    mLoadTask.mSoundArchive = loadInfo->mSoundArchive;
    mLoadTask.mWaveSoundData = *loadInfo->mWaveSoundData;
    mLoadTask.mIndex = startInfo->mIndex;
    mStartInfo = *startInfo;
    mIsLoading = true;
    playerHeap->clear();
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(5);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x3A;
    field<s32>(command, 0x10) = (s32)&mLoadTask;
    instance->pushCommand(command);
    return true;
}

void nw::snd::internal::WaveSound::setReleasePriorityFix(bool isFix)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(6);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x26;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<u8>(command, 0x14) = isFix;
    instance->pushCommand(command);
}

void nw::snd::internal::WaveSound::prepare(void* waveSoundData, nw::snd::internal::driver::WaveSoundStartInfo* startInfo, bool isPrepared)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(0xC);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x24;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<s32>(command, 0x14) = (s32)waveSoundData;
    field<s32>(command, 0x18) = startInfo->mIndex;
    field<s32>(command, 0x1C) = startInfo->mStartOffsetType;
    field<s32>(command, 0x20) = startInfo->mStartOffset;
    field<s32>(command, 0x24) = (s32)startInfo->mCallback;
    field<s32>(command, 0x28) = startInfo->mCallbackArg;
    field<u8>(command, 0x2C) = isPrepared;
    instance->pushCommand(command);
}

s32 nw::snd::internal::SoundArchivePlayerEntry::getHeapSize()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 1);
    if (value != 0) value = b8;
    return value;
}

nw::snd::internal::SoundArchivePlayerEntry* nw::snd::internal::SoundArchiveInfoBlock::getPlayerInfo(u32 playerId)
{
    s32 v;
    if ((s32)(playerId >> 0x18) == 4) {
        s32 playerTableOffset = mPlayerTableOffset;
        if ((u32)field<s32>(this, playerTableOffset) > (playerId & 0xFFFFFF)) {
            v = (s32)((u8*)this + playerTableOffset + field<s32>(this, playerTableOffset + (playerId & 0xFFFFFF) * 8 + 0x8));
            return (nw::snd::internal::SoundArchivePlayerEntry*)v;
        }
    }
    v = 0;
    return (nw::snd::internal::SoundArchivePlayerEntry*)v;
}

nw::snd::internal::SoundArchiveWaveArchiveEntry* nw::snd::internal::SoundArchiveInfoBlock::getWaveArchiveInfo(u32 waveArchiveId)
{
    s32 v;
    if ((s32)(waveArchiveId >> 0x18) == 5) {
        s32 waveArchiveTableOffset = mWaveArchiveTableOffset;
        if ((u32)field<s32>(this, waveArchiveTableOffset) > (waveArchiveId & 0xFFFFFF)) {
            v = (s32)((u8*)this + waveArchiveTableOffset + field<s32>(this, waveArchiveTableOffset + (waveArchiveId & 0xFFFFFF) * 8 + 0x8));
            return (nw::snd::internal::SoundArchiveWaveArchiveEntry*)v;
        }
    }
    v = 0;
    return (nw::snd::internal::SoundArchiveWaveArchiveEntry*)v;
}

nw::snd::SoundArchivePlayerInfo* nw::snd::internal::SoundArchiveInfoBlock::getSoundArchivePlayerInfo()
{
    return (nw::snd::SoundArchivePlayerInfo*)((u8*)this + mArchivePlayerInfoOffset);
}

s32* nw::snd::internal::SoundArchiveInfoBlock::getPlayerTable()
{
    return (s32*)((u8*)this + mPlayerTableOffset);
}

s32* nw::snd::internal::SoundArchiveInfoBlock::getSoundGroupTable()
{
    return (s32*)((u8*)this + mSoundGroupTableOffset);
}

s32 nw::snd::internal::SoundArchiveWaveEntry::getChannelPriority()
{
    u32 b8;
    s32 v;
    if (mOptions.getValue(&b8, 0)) {
        v = (u8)b8;
    } else {
        v = 64;
    }
    return v;
}

bool nw::snd::internal::SoundArchiveWaveEntry::isReleasePriorityFix()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 0);
    if (value != 0) value = b8 << 16 >> 0x18;
    return value;
}

s32 nw::snd::internal::SoundArchiveWaveArchiveEntry::getWaveCount()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 1);
    if (value != 0) value = b8;
    return value;
}

void nw::snd::internal::SoundArchiveSequenceEntry::getBankIds(s32* outBankIds)
{
    u32 bankTableOffset = mBankTableOffset;
    if (field<s32>(this, bankTableOffset) != 0) {
        *outBankIds = field<s32>(this, bankTableOffset + 0x4);
    } else {
        *outBankIds = -1;
    }
    if ((u32)field<s32>(this, bankTableOffset) > 1) {
        outBankIds[1] = field<s32>(this, bankTableOffset + 0x8);
    } else {
        outBankIds[1] = -1;
    }
    if ((u32)field<s32>(this, bankTableOffset) > 2) {
        outBankIds[2] = field<s32>(this, bankTableOffset + 0xC);
    } else {
        outBankIds[2] = -1;
    }
    if ((u32)field<s32>(this, bankTableOffset) > 3) {
        outBankIds[3] = field<s32>(this, bankTableOffset + 0x10);
    } else {
        outBankIds[3] = -1;
    }
}

s32 nw::snd::internal::SoundArchiveSequenceEntry::getStartOffset()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 0);
    if (value != 0) value = b8;
    return value;
}

s32 nw::snd::internal::SoundArchiveSequenceEntry::getChannelPriority()
{
    u32 b8;
    s32 v;
    if (mOptions.getValue(&b8, 1)) {
        v = (u8)b8;
    } else {
        v = 64;
    }
    return v;
}

bool nw::snd::internal::SoundArchiveSequenceEntry::isReleasePriorityFix()
{
    u32 option;
    s32 isFix;
    if (mOptions.getValue(&option, 1)) {
        s32 shiftedOption = option << 16;
        isFix = (u32)shiftedOption >> 0x18;
        if (isFix == 0) return isFix;
    }
    isFix = 1;
    return isFix;
}

nw::snd::internal::SoundArchiveWaveEntry* nw::snd::internal::SoundArchiveSoundEntry::getWaveSoundInfo()
{
    return (nw::snd::internal::SoundArchiveWaveEntry*)((u8*)this + mDetailOffset);
}

s32 nw::snd::internal::SoundArchiveSoundEntry::getPlayerPriority()
{
    u32 b8;
    s32 v;
    if (mOptions.getValue(&b8, 2)) {
        v = (u8)b8;
    } else {
        v = 64;
    }
    return v;
}

nw::snd::StreamSoundInfo* nw::snd::internal::SoundArchiveSoundEntry::getStreamSoundInfo()
{
    return (nw::snd::StreamSoundInfo*)((u8*)this + mDetailOffset);
}

nw::snd::internal::SoundArchiveSequenceEntry* nw::snd::internal::SoundArchiveSoundEntry::getSequenceSoundInfo()
{
    return (nw::snd::internal::SoundArchiveSequenceEntry*)((u8*)this + mDetailOffset);
}

nw::snd::internal::SequenceDataBlock* nw::snd::internal::getSequenceDataBlock(nw::snd::internal::SequenceFileHeader* header)
{
    nw::snd::internal::SequenceFileBlockReference* blockOffset;
    u16 blockCount = header->mBlockCount;
    s32 i = 0;
    nw::snd::internal::SequenceFileBlockReference* sequenceFileBlockReference = &header->mBlocks[0];
    s32 v = i;
    if (blockCount > 0) {
        while (sequenceFileBlockReference[i].mTypeId != 0x5000) {
            i++;
            if (i >= blockCount) goto L11;
        }
        blockOffset = &sequenceFileBlockReference[i];
        goto L12;
    }
L11:;
    blockOffset = (nw::snd::internal::SequenceFileBlockReference*)v;
L12:;
    nw::snd::internal::SequenceFileBlockReference* sequenceFileBlockReference2 = blockOffset;
    s32 v2 = 0;
    if ((u32)(s32)sequenceFileBlockReference2 != (u32)v2) {
        blockOffset = (nw::snd::internal::SequenceFileBlockReference*)blockOffset->mOffset;
        sequenceFileBlockReference2 = blockOffset;
        v2 = 0;
        if ((u32)(s32)sequenceFileBlockReference2 != (u32)v2) goto L16;
    }
    header = (nw::snd::internal::SequenceFileHeader*)v;
L16:;
    if ((u32)(s32)sequenceFileBlockReference2 != (u32)v2) header = (nw::snd::internal::SequenceFileHeader*)((u8*)header + (s32)blockOffset);
    return (nw::snd::internal::SequenceDataBlock*)header;
}

nw::snd::internal::SequenceLabelBlock* nw::snd::internal::getSequenceLabelBlock(nw::snd::internal::SequenceFileHeader* header)
{
    nw::snd::internal::SequenceFileBlockReference* offset;
    u16 blockCount = header->mBlockCount;
    s32 i = 0;
    nw::snd::internal::SequenceFileBlockReference* sequenceFileBlockReference = &header->mBlocks[0];
    s32 v = i;
    if (blockCount > 0) {
        while (sequenceFileBlockReference[i].mTypeId != 0x5001) {
            i++;
            if (i >= blockCount) goto L12;
        }
        offset = &sequenceFileBlockReference[i];
        goto L13;
    }
L12:;
    offset = (nw::snd::internal::SequenceFileBlockReference*)v;
L13:;
    nw::snd::internal::SequenceFileBlockReference* sequenceFileBlockReference2 = offset;
    s32 v2 = 0;
    if ((u32)(s32)sequenceFileBlockReference2 != (u32)v2) {
        offset = (nw::snd::internal::SequenceFileBlockReference*)offset->mOffset;
        sequenceFileBlockReference2 = offset;
        v2 = 0;
        if ((u32)(s32)sequenceFileBlockReference2 != (u32)v2) goto L17;
    }
    header = (nw::snd::internal::SequenceFileHeader*)v;
L17:;
    if ((u32)(s32)sequenceFileBlockReference2 != (u32)v2) header = (nw::snd::internal::SequenceFileHeader*)((u8*)header + (s32)offset);
    return (nw::snd::internal::SequenceLabelBlock*)header;
}

bool nw::snd::internal::SequenceSoundFileReader::getOffsetByLabel(const char* label, u32* outOffset)
{
    s32 labelInfo;
    s32 isFound;
    nw::snd::internal::SequenceLabelTable* sequenceLabelTable = mLabelTable;
    u32 labelLength = strlen(label);
    s32 labelCount = sequenceLabelTable->mLabelCount;
    s32 i = 0;
    if (labelCount > 0) {
        for (;;) {
            s32 v3 = labelCount;
            s32 v4 = i;
            if ((u32)v3 > (u32)v4) {
                labelCount = (s32)((u8*)sequenceLabelTable + i * 8);
            } else {
                labelInfo = 0;
            }
            if ((u32)v3 > (u32)v4) labelInfo = (s32)((u8*)sequenceLabelTable + field<s32>(labelCount, 0x8));
            if (strncmp(label, (const char*)(labelInfo + 0xC), labelLength) == 0) break;
            labelCount = sequenceLabelTable->mLabelCount;
            i++;
            if (labelCount <= i) goto L1F;
        }
        *outOffset = field<s32>(labelInfo, 0x4);
        isFound = 1;
        return isFound;
    }
L1F:;
    isFound = 0;
    return isFound;
}

bool nw::snd::SoundArchive::readSoundInfo(s32 soundId, nw::snd::SoundInfo* outInfo)
{
    s32 soundInfo = (s32)mFileReader->mInfoBlock->getSoundInfo(soundId);
    nw::snd::internal::SoundArchiveSoundEntry* soundArchiveSoundEntry = (nw::snd::internal::SoundArchiveSoundEntry*)soundInfo;
    if (soundArchiveSoundEntry) {
        outInfo->mFileId = soundArchiveSoundEntry->mFileId;
        outInfo->mPlayerId = soundArchiveSoundEntry->mPlayerId;
        outInfo->mVolume = soundArchiveSoundEntry->mVolume;
        outInfo->mPanMode = soundArchiveSoundEntry->getPanMode();
        outInfo->mPanCurve = soundArchiveSoundEntry->getPanCurve();
        outInfo->mPlayerPriority = soundArchiveSoundEntry->getPlayerPriority();
        outInfo->mActorPlayerId = soundArchiveSoundEntry->getActorPlayerId();
        outInfo->mIsFrontBypass = soundArchiveSoundEntry->isFrontBypass();
        soundInfo = 1;
    }
    return soundInfo;
}

s32 nw::snd::SoundArchive::getPlayerCount()
{
    s32* playerTable = mFileReader->mInfoBlock->getPlayerTable();
    return *playerTable;
}

bool nw::snd::SoundArchive::readPlayerInfo(u32 playerId, nw::snd::PlayerInfo* outInfo)
{
    s32 playerInfo = (s32)mFileReader->mInfoBlock->getPlayerInfo(playerId);
    if (playerInfo != 0) {
        outInfo->mPlayableSoundCount = field<s32>(playerInfo, 0x0);
        outInfo->mHeapSize = ((nw::snd::internal::SoundArchivePlayerEntry*)playerInfo)->getHeapSize();
        playerInfo = 1;
    }
    return playerInfo;
}

bool nw::snd::SoundArchive::readWaveSoundInfo(u32 soundId, nw::snd::WaveSoundInfo* outInfo)
{
    nw::snd::internal::SoundArchiveSoundEntry* soundArchiveSoundEntry = mFileReader->mInfoBlock->getSoundInfo(soundId);
    if (!soundArchiveSoundEntry || soundArchiveSoundEntry->getSoundType() != cSoundType_Wave) return false;
    nw::snd::internal::SoundArchiveWaveEntry* waveSoundInfo = soundArchiveSoundEntry->getWaveSoundInfo();
    outInfo->mIndex = waveSoundInfo->mIndex;
    outInfo->mAllocateTrackCount = waveSoundInfo->mAllocateTrackCount;
    outInfo->mChannelPriority = waveSoundInfo->getChannelPriority();
    bool v = waveSoundInfo->isReleasePriorityFix();
    if (v) v = true;
    outInfo->mIsReleasePriorityFix = v;
    return true;
}

bool nw::snd::SoundArchive::readSoundGroupInfo(u32 soundGroupId, nw::snd::SoundGroupInfo* outInfo)
{
    s32 soundGroupInfo = (s32)mFileReader->mInfoBlock->getSoundGroupInfo(soundGroupId);
    if (soundGroupInfo != 0) {
        outInfo->mStartId = field<s32>(soundGroupInfo, 0x0);
        outInfo->mEndId = field<s32>(soundGroupInfo, 0x4);
        outInfo->mFileIdTable = soundGroupInfo + field<s32>(soundGroupInfo, 0xC);
        soundGroupInfo = 1;
    }
    return soundGroupInfo;
}

bool nw::snd::SoundArchive::readStreamSoundInfo(u32 soundId, nw::snd::StreamSoundInfo* outInfo)
{
    nw::snd::internal::SoundArchiveSoundEntry* soundArchiveSoundEntry = mFileReader->mInfoBlock->getSoundInfo(soundId);
    if (!soundArchiveSoundEntry || soundArchiveSoundEntry->getSoundType() != cSoundType_Stream) return false;
    nw::snd::StreamSoundInfo* streamSoundInfo = soundArchiveSoundEntry->getStreamSoundInfo();
    outInfo->mAllocateTrackFlags = streamSoundInfo->mAllocateTrackFlags;
    outInfo->mAllocateChannelCount = streamSoundInfo->mAllocateChannelCount;
    return true;
}

bool nw::snd::SoundArchive::readWaveArchiveInfo(u32 waveArchiveId, nw::snd::WaveArchiveInfo* outInfo)
{
    s32 waveArchiveInfo = (s32)mFileReader->mInfoBlock->getWaveArchiveInfo(waveArchiveId);
    nw::snd::internal::SoundArchiveWaveArchiveEntry* soundArchiveWaveArchiveEntry = (nw::snd::internal::SoundArchiveWaveArchiveEntry*)waveArchiveInfo;
    if (soundArchiveWaveArchiveEntry) {
        outInfo->mFileId = soundArchiveWaveArchiveEntry->mFileId;
        outInfo->mWaveCount = soundArchiveWaveArchiveEntry->getWaveCount();
        outInfo->mIsLoadIndividual = soundArchiveWaveArchiveEntry->mIsLoadIndividual;
        waveArchiveInfo = 1;
    }
    return waveArchiveInfo;
}

s32* nw::snd::SoundArchive::getWaveArchiveTable(u32 itemId)
{
    nw::snd::internal::SoundArchiveBankEntry* detail;
    u32 waveArchiveTableOffset;
    nw::snd::internal::SoundArchiveSoundGroupEntry* soundGroupInfo;
    nw::snd::internal::SoundArchiveFileReader* soundArchiveFileReader = mFileReader;
    if ((s32)(itemId >> 0x18) != 1) {
        if ((s32)(itemId >> 0x18) == 2) {
            nw::snd::internal::SoundArchiveSoundGroupEntry* soundGroupInfo3 = soundArchiveFileReader->mInfoBlock->getSoundGroupInfo(itemId);
            detail = soundGroupInfo3->mDetailType == 0x2205 ? (nw::snd::internal::SoundArchiveBankEntry*)((u8*)soundGroupInfo3 + soundGroupInfo3->mDetailOffset) : NULL;
            waveArchiveTableOffset = field<s32>(detail, 0x4);
        } else {
            if ((s32)(itemId >> 0x18) != 3) return NULL;
            detail = soundArchiveFileReader->mInfoBlock->getBankInfo(itemId);
            waveArchiveTableOffset = detail->mWaveArchiveTableOffset;
        }
        return (s32*)((u8*)detail + waveArchiveTableOffset);
    }
    SoundType soundType = soundArchiveFileReader->mInfoBlock->getSoundInfo(itemId)->getSoundType();
    if (soundType == cSoundType_Wave) {
        s32 i = 0;
        s32* soundGroupTable = soundArchiveFileReader->mInfoBlock->getSoundGroupTable();
        if (*soundGroupTable != 0) {
            for (;;) {
                soundGroupInfo = soundArchiveFileReader->mInfoBlock->getSoundGroupInfo(i | 0x2000000);
                if (soundGroupInfo->mStartId <= itemId && soundGroupInfo->mEndId >= itemId) break;
                i++;
                s32* soundGroupTable3 = soundArchiveFileReader->mInfoBlock->getSoundGroupTable();
                if ((u32)*soundGroupTable3 <= (u32)i) return NULL;
            }
            s32 waveSoundDetail = (s32)(soundGroupInfo->mDetailType == 0x2205 ? (u8*)soundGroupInfo + soundGroupInfo->mDetailOffset : NULL);
            return (s32*)(waveSoundDetail + field<s32>(waveSoundDetail, 0x4));
        }
    }
    return NULL;
}

bool nw::snd::SoundArchive::readSequenceSoundInfo(u32 soundId, nw::snd::SequenceSoundInfo* outInfo)
{
    nw::snd::internal::SoundArchiveSoundEntry* soundArchiveSoundEntry = mFileReader->mInfoBlock->getSoundInfo(soundId);
    if (!soundArchiveSoundEntry || soundArchiveSoundEntry->getSoundType() != cSoundType_Sequence) return false;
    nw::snd::internal::SoundArchiveSequenceEntry* sequenceSoundInfo = soundArchiveSoundEntry->getSequenceSoundInfo();
    outInfo->mStartOffset = sequenceSoundInfo->getStartOffset();
    outInfo->mAllocateTrackFlags = sequenceSoundInfo->mAllocateTrackFlags;
    outInfo->mChannelPriority = sequenceSoundInfo->getChannelPriority();
    outInfo->mIsReleasePriorityFix = sequenceSoundInfo->isReleasePriorityFix();
    sequenceSoundInfo->getBankIds(&outInfo->mBankIds[0]);
    return true;
}

bool nw::snd::SoundArchive::readSoundArchivePlayerInfo(nw::snd::SoundArchivePlayerInfo* outInfo)
{
    s32 soundArchivePlayerInfo = (s32)mFileReader->mInfoBlock->getSoundArchivePlayerInfo();
    if (soundArchivePlayerInfo != 0) {
        outInfo->mSequenceSoundCount = field<u16>(soundArchivePlayerInfo, 0x0);
        outInfo->mSequenceTrackCount = field<u16>(soundArchivePlayerInfo, 0x2);
        outInfo->mStreamSoundCount = field<u16>(soundArchivePlayerInfo, 0x4);
        outInfo->mStreamTrackCount = field<u16>(soundArchivePlayerInfo, 0x6);
        outInfo->mStreamChannelCount = field<u16>(soundArchivePlayerInfo, 0x8);
        outInfo->mWaveSoundCount = field<u16>(soundArchivePlayerInfo, 0xA);
        outInfo->mWaveTrackCount = field<u16>(soundArchivePlayerInfo, 0xC);
        soundArchivePlayerInfo = 1;
    }
    return soundArchivePlayerInfo;
}
