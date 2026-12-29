#include "Library/Nw/StreamSoundPlayerParts.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/StreamChannel.hpp"
#include "Library/Nw/StreamDataLoadTask.hpp"
#include "Library/Nw/StreamSoundPlayer.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Nw/StreamSoundPlayer_40.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "Library/Sead/AudioInitializer.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::StreamSoundPlayer::pause(bool isPaused)
{
    mIsPaused = isPaused;
    if (isPaused) mIsLoadWaiting = true;
    updatePauseStatus();
}

void nw::snd::internal::driver::StreamSoundPlayer::updatePauseStatus()
{
    s32 isPause = 0;
    bool isLoadWaiting = mIsLoadWaiting;
    if (mIsPaused) isPause = 1;
    bool isVoicePaused = mIsVoicePaused;
    if (isLoadWaiting) isPause = 1;
    if (isVoicePaused != isPause) {
        for (s32 i = 0; mChannelCount > i; i++) {
            nw::snd::internal::driver::MultiVoice* voice = mChannels[i].mVoice;
            if (voice) voice->pause(isPause);
        }
        mIsVoicePaused = isPause;
    }
}

void nw::snd::internal::driver::StreamBufferPool::free(void* block)
{
    s32 blockIndex = (u32)(s32)((u8*)block + -(s32)mBuffer) / mBlockSize;
    s32 allocByte = (s32)((u8*)this + ((u32)blockIndex >> 3));
    field<u8>(allocByte, 0x14) = field<u8>(allocByte, 0x14) & ~lsl(1, blockIndex & 7);
    mAllocCount--;
}

s32 nw::snd::internal::driver::getSampleFormat(s32 streamFormat)
{
    if (streamFormat != 0 && streamFormat != 1) streamFormat = 3;
    return streamFormat;
}

void nw::snd::internal::TaskManager::cancelTask(u32 id)
{
    s32 lock[1];
    new (lock) nn::os::ScopedLock(&mLock);
    for (s32 i = 0; (u32)i < 3; i++) {
        nw::ut::internal::LinkListImpl* taskList = &mLists[(u8)i];
        nw::ut::internal::LinkListNode* next = taskList->mNode.mNext;
        for (;;) {
            s32 isEnd = next != &taskList->mNode ? 0 : 1;
            nw::ut::internal::LinkListNode* taskLink = next;
            if ((isEnd ^ 1) == 0) break;
            next = taskLink->mNext;
            if (field<s32>(taskLink, 0x10) == (s32)id) {
                taskList->eraseNode(taskLink);
                field<u8>(taskLink, 0xC) = 4;
                ((nn::os::LightEvent*)((u8*)taskLink + 0x8))->signal();
            }
        }
    }
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
}

u32 nw::snd::internal::getSampleByByte(u32 byteNum, s32 format)
{
    s32 sampleNum = 0;
    if (format == 0) return byteNum;
    if (format == 1) return byteNum >> 1;
    if (format == 3) {
        sampleNum = (byteNum >> 3) * 7 << 1;
        if ((s32)(byteNum & 7) != 0) sampleNum = (s32)(sampleNum + ((byteNum & 7) << 1)) - 2;
    }
    return sampleNum;
}

void* nw::snd::internal::driver::StreamBufferPool::alloc()
{
    s32 flag;
    s32 bitIndex;
    s32 blockCount = mBlockCount;
    if (mAllocCount < blockCount) {
        s32 alignedCount = blockCount + 7 & ~7;
        s32 byteIndex = 0;
        s32 flagByteNum = (s32)(alignedCount + ((u32)(alignedCount >> 0x1F) >> 0x1D)) >> 3;
        if (flagByteNum > 0) {
            for (;;) {
                u8 allocFlags = mAllocFlags[byteIndex];
                if (allocFlags != 0xFF) {
                    flag = 1;
                    bitIndex = 0;
                    while ((allocFlags & flag) != 0) {
                        bitIndex++;
                        flag = (u32)(flag << 0x19) >> 0x18;
                        if (bitIndex >= 8) goto L27;
                    }
                    mAllocFlags[byteIndex] = flag | mAllocFlags[byteIndex];
                    mAllocCount++;
                    return (u8*)mBuffer + mBlockSize * (bitIndex + (byteIndex << 3));
                }
            L27:;
                byteIndex++;
                if (byteIndex >= flagByteNum) return NULL;
            }
            mAllocFlags[byteIndex] = flag | mAllocFlags[byteIndex];
            mAllocCount++;
            return (u8*)mBuffer + mBlockSize * (bitIndex + (byteIndex << 3));
        }
    }
    return NULL;
}

void nw::snd::internal::driver::StreamSoundPlayer::initialize()
{
    nw::snd::internal::driver::BasicSoundPlayer::initialize();
    mIsSetup = false;
    mFilePosition = 0;
    mStream = NULL;
    mIsPrepared = false;
    mIsLoadFinished = false;
    mIsVoicePaused = false;
    mIsLoadWaiting = false;
    unk8A = 0;
    mIsPlayingLastBlock = false;
    unk8B = 0;
    unk8C = 0;
    mLoopCount = 0;
    mLoadTaskCount = 0;
    s32 trackIndex = 0;
    do {
        nw::snd::internal::driver::StreamTrack* track = &mTracks[trackIndex];
        trackIndex++;
        track->mIsActive = false;
        track->mUserVolume = 1.0f;
        track->mUserPan = 0.0f;
        track->mUserSurroundPan = 0.0f;
    } while ((u32)trackIndex < 4);
    s32 channelIndex = 0;
    do {
        s32 channelOffset = channelIndex * 0x11;
        channelIndex++;
        s32 channelBase = (s32)((u8*)this + channelOffset * 32);
        field<s32>(channelBase, 0xE28) = 0;
        field<s32>(channelBase, 0xE58) = 0;
    } while ((u32)channelIndex < 8);
}

bool nw::snd::internal::driver::StreamSoundPlayer::calcStartOffset(s32* blockIndex, s32* offsetInBlock, s32* loopCount)
{
    if (mDataInfo.mBlockSampleCount != 0) {
        u8 startOffsetType = mStartOffsetType;
        s32 startOffset = 0;
        s32 loopNum = startOffset;
        if (startOffsetType == 0) {
            startOffset = mStartOffset;
        } else if (startOffsetType == 1) {
            s32 startOffset2 = mStartOffset;
            s32 sampleRate = mDataInfo.mSampleRate;
            startOffset = (s32)(join((s32)((s64)((u64)(u32)startOffset2 * (u32)sampleRate)), startOffset2 * loopNum + ((startOffset2 >> 0x1F) * sampleRate + (s32)(((s64)((u64)(u32)startOffset2 * (u32)sampleRate)) >> 32))) / join(0x3E8, 0));
        }
        *loopCount = loopNum;
        s32 loopEnd = mDataInfo.mLoopEnd;
        if ((u32)loopEnd <= (u32)startOffset) {
            if (!mDataInfo.mIsLoop) return false;
            s32 loopStart = mDataInfo.mLoopStart;
            s32 passedLoopNum = (startOffset - loopEnd) / (loopEnd - loopStart) + 1;
            startOffset = (startOffset - loopEnd) % (loopEnd - loopStart) + loopStart;
            *loopCount = passedLoopNum;
        }
        *blockIndex = (u32)startOffset / (u32)mDataInfo.mBlockSampleCount;
        *offsetInBlock = (u32)startOffset % (u32)mDataInfo.mBlockSampleCount;
        return true;
    }
    return false;
}

void nw::snd::internal::driver::StreamSoundPlayer::stop()
{
    for (s32 i = 0; mChannelCount > i; i++) {
        nw::snd::internal::driver::MultiVoice* voice = mChannels[i].mVoice;
        if (voice) voice->stop();
    }
    if (mIsStarted) {
        nw::snd::internal::driver::SoundThread::getInstance()->unregisterPlayerCallback((nw::snd::internal::driver::PlayerCallback*)&((nw::snd::internal::driver::StreamSoundPlayer_40&)*this));
        mIsStarted = false;
    }
    mIsPrepared = false;
}

s32 nw::snd::internal::driver::StreamSoundPlayer::setup(nw::snd::internal::driver::StreamBufferPool* bufferPool, s32 channelCount, u32 trackFlags)
{
    s32 isTrackUsed;
    s32 allocatedNum;
    void* block;
    s32 freeIndex;
    s32 noBlock;
    s32 channelBase;
    s32 channelOffset;
    s32 channelCount2;
    s32 k;
L0_0:;
    if ((u32)channelCount > 8) goto L3_1;
    goto L4;
L3_1:;
    channelCount = 8;
L4:;
    s32 trackNum = 0;
    mChannelCount = channelCount;
    if ((s32)trackFlags == 0) goto L15;
L9:;
    if ((s32)(trackFlags & 1) == 0) goto L10;
LB:;
    if ((u32)trackNum >= 4) goto L13;
LD:;
    mTracks[trackNum].mIsActive = true;
L10:;
    isTrackUsed = trackFlags & 1;
    trackFlags >>= 1;
    trackNum++;
    if ((s32)trackFlags != 0) goto L9_100;
    goto L13;
L9_100:;
    if ((s32)(trackFlags & 1) == 0) goto L10;
    goto LB;
L13:;
    if ((u32)trackNum > 4) goto L14_1;
    goto L15;
L14_1:;
    trackNum = 4;
L15:;
    mTrackCount = trackNum;
    if (trackNum != 0) goto L1A;
    goto L18;
L1A:;
    mBufferPool = bufferPool;
    allocatedNum = 0;
    if (mChannelCount <= 0) goto L3D;
L1F:;
    block = mBufferPool->alloc();
    if (block) goto L36;
    goto L24;
L36:;
    channelOffset = allocatedNum * 0x11;
    allocatedNum++;
    field<s32>(this, channelOffset * 32 + 0xE28) = (s32)block;
    if (mChannelCount > allocatedNum) goto L1F;
L3D:;
    channelCount2 = mChannelCount;
    k = 0;
    if (channelCount2 <= 0) goto L44;
L41:;
    k++;
    if (channelCount2 > k) goto L41;
L44:;
    mIsSetup = true;
    return 0;
L24:;
    freeIndex = 0;
    noBlock = freeIndex;
    if (allocatedNum <= 0) goto L31;
L28:;
    channelBase = (s32)((u8*)this + freeIndex * 544);
    mBufferPool->free((void*)field<s32>(channelBase, 0xE28));
    freeIndex++;
    field<s32>(channelBase, 0xE28) = noBlock;
    if (freeIndex < allocatedNum) goto L28;
L31:;
    nw::snd::internal::driver::BasicSoundPlayer::finalize();
    unkC = 1;
    return 1;
L18:;
    return 2;
}

void nw::snd::internal::driver::StreamSoundPlayer::start()
{
    nw::snd::internal::WaveInfo waveInfo;
    s32 loopNum;
    s32 offsetInBlock;
    s32 blockIndex;
    nw::snd::internal::driver::StreamChannel* streamChannel;
    if (mIsPrepared && !mIsStarted) {
        blockIndex = 0;
        offsetInBlock = 0;
        loopNum = 0;
        if (calcStartOffset(&blockIndex, &offsetInBlock, &loopNum)) {
            mLoopCount += loopNum;
            s32 bufferedSize = mBufferBlockSize * mPlayBufferBlockCount;
            nw::snd::internal::getSampleByByte(bufferedSize, nw::snd::internal::driver::getSampleFormat(mDataInfo.mFormat));
            for (s32 i = 0; mTrackCount > i; i++) {
                nw::snd::internal::driver::StreamTrack* track = &mTracks[i];
                if (track->mIsActive) {
                    waveInfo.mSampleFormat = nw::snd::internal::driver::getSampleFormat(mDataInfo.mFormat);
                    waveInfo.mChannelCount = track->mInfo.mChannelCount;
                    waveInfo.mSampleRate = mDataInfo.mSampleRate;
                    for (s32 j = 0; track->mInfo.mChannelCount > j; j++) {
                        if ((u32)j < 2) {
                            u8 channelIndices = track->mInfo.mChannelIndices[j];
                            if (channelIndices < 8) {
                                streamChannel = &mChannels[channelIndices];
                                goto L3F;
                            }
                        }
                        streamChannel = NULL;
                    L3F:;
                        if (streamChannel) {
                            nw::snd::internal::driver::MultiVoice* voice = streamChannel->mVoice;
                            if (voice) {
                                voice->setup(waveInfo);
                                streamChannel->mVoice->start();
                            }
                        }
                    }
                }
            }
            updatePauseStatus();
            nw::snd::internal::driver::SoundThread::getInstance()->registerPlayerCallback((nw::snd::internal::driver::PlayerCallback*)&((nw::snd::internal::driver::StreamSoundPlayer_40&)*this));
            mIsStarted = true;
        }
    }
}

void nw::snd::internal::driver::StreamSoundPlayer::finalize()
{
    s32 isEnd;
    if (!mIsSetup) return;
    nw::snd::internal::TaskManager::getInstance()->cancelTask((s32)this);
    mHeaderLoadTask.mFinishedEvent.wait();
    nw::ut::internal::LinkListNode* next = mLoadTasks.mNode.mNext;
    s32 isListEnd = next != &mLoadTasks.mNode ? 0 : 1;
    if ((isListEnd ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* taskLink = next;
            next = next->mNext;
            ((nn::os::LightEvent*)((u8*)taskLink + -0x54))->wait();
            mLoadTasks.erase(taskLink);
            if ((s32)((u8*)taskLink + -0x60) != 0) {
                vcall<void>(((u8*)taskLink + -0x60), 0x0);
                mLoadTaskPool.free((u8*)taskLink + -0x60);
            }
            isEnd = next != &mLoadTasks.mNode ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
    s32 channelCount = mChannelCount;
    s32 i = 0;
    s32 zero_ = i;
    if (channelCount > 0) {
        do {
            s32 bufferChannel = (s32)((u8*)this + i * 544);
            void* buffer = (void*)field<s32>(bufferChannel, 0xE28);
            if (buffer) {
                mBufferPool->free(buffer);
                field<s32>(bufferChannel, 0xE28) = zero_;
            }
            channelCount = mChannelCount;
            i++;
        } while (channelCount > i);
    }
    s32 j = 0;
    if (channelCount > 0) {
        do {
            s32 voiceChannel = (s32)((u8*)this + j * 544);
            nw::snd::internal::driver::MultiVoice* multiVoice = (nw::snd::internal::driver::MultiVoice*)field<s32>(voiceChannel, 0xE58);
            if (multiVoice) {
                multiVoice->free();
                field<s32>(voiceChannel, 0xE58) = zero_;
            }
            j++;
        } while (mChannelCount > j);
    }
    S_C_003D8F88_1C* stream = mStream;
    if (stream) {
        vcall<void>(stream, 0x38);
        mStream = (S_C_003D8F88_1C*)zero_;
    }
    mBufferPool = (nw::snd::internal::driver::StreamBufferPool*)zero_;
    mIsActive = zero_;
    mIsSetup = zero_;
    nw::snd::internal::driver::BasicSoundPlayer::finalize();
}

nw::snd::internal::driver::StreamSoundPlayer::StreamSoundPlayer()
{
    unk44 = 0;
    unk48 = 0;
    mHeaderLoadTask.mPlayer = NULL;
    mHeaderLoadTask.mStream = NULL;
    mHeaderLoadTask.mStartOffset = 0;
    mLoadTasks.mCount = 0;
    mLoadTasks.mNode.mNext = &mLoadTasks.mNode;
    mLoadTasks.mNode.mPrev = &mLoadTasks.mNode;
    mLoadTaskPool.mNext = NULL;
    mLoadTaskPool.create((s32)mLoadTaskBuffer, 0xD00, 0x68);
}
