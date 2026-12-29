#include "Library/Nn/SndVoiceManager.hpp"

#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nn/SndVoiceImpl.hpp"
#include "Library/Nn/SndWaveBufferStatus.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nn::snd::VoiceManager::updateStatus(s32 index, nn::snd::DspVoiceStatus* status)
{
    nn::snd::WaveBuffer* doneBuffers[5];
    s32 lock[1];
    nn::snd::VoiceImpl* voiceImpl = mVoices[index]->mImpl;
    if (status->mSyncCount == voiceImpl->mSyncCount) {
        voiceImpl->mPlayPosition = ror(status->mPlayPosition, 16);
        if ((status->mFlags & 0xFF00) != 0) {
            u16 currentBufferId = status->mCurrentBufferId;
            u16 lastBufferId = status->mLastBufferId;
            new (lock) nn::os::BarrierScopedLock(&voiceImpl->mLock);
            nn::snd::WaveBuffer* firstBuffer = voiceImpl->mFirstBuffer;
            if (firstBuffer) {
                s32 i = 0;
                if (voiceImpl->mQueuedNum != 0) {
                    while (firstBuffer->mId != currentBufferId) {
                        voiceImpl->mQueuedNum--;
                        doneBuffers[i] = firstBuffer;
                        i++;
                        s32 isLastDone = currentBufferId == 0 && (firstBuffer->mId == lastBufferId || lastBufferId == 0) ? 1 : 0;
                        firstBuffer = firstBuffer->mNext;
                        if (isLastDone != 0 || voiceImpl->mQueuedNum == 0) goto L3C;
                    }
                    firstBuffer->mStatus = cSndWaveBufferStatus_Play;
                }
            L3C:;
                if (currentBufferId == 0) voiceImpl->mQueuedNum = 0;
                set_cp15<7, 10, 0, 5>(0);
                s32 j = 0;
                if (i > 0) {
                    do {
                        s32 doneBuffer = (s32)doneBuffers[j];
                        j++;
                        field<u8>(doneBuffer, 0x11) = 3;
                    } while (j < i);
                }
                voiceImpl->mFirstBuffer = firstBuffer;
                (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
            } else {
                (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
            }
        }
    }
    s32 isPlaying = (u8)status->mFlags;
    if (isPlaying != 1) isPlaying = 0;
    voiceImpl->mIsPlaying = isPlaying;
}

void nn::snd::Voice::setAdpcmCoefs(s16* coefs)
{
    sDspInterface.setVoiceAdpcmCoefs((u8)mImpl->mId, coefs, &sDspInterface);
}

void nn::snd::Voice::enableLowPassFilter(bool isEnabled)
{
    u8 filterFlags = mFilterFlags;
    mFilterFlags = !isEnabled ? filterFlags & ~1 : filterFlags | 1;
    mImpl->setFilterFlags(mFilterFlags);
}

void nn::snd::Voice::setSampleRate(s32 rate)
{
    mSampleRate = rate < 0 ? 0 : rate;
    nn::snd::VoiceImpl* impl = mImpl;
    if (rate < 0) rate = 0;
    impl->mSampleRate = rate;
    impl->mDirtyFlags |= 2;
}

void nn::snd::VoiceImpl::sendWaveBuffers()
{
    s32 lock[1];
    new (lock) nn::os::BarrierScopedLock(&mLock);
    if (mIsBufferCanceled) {
        sDspInterface.clearVoiceQueue((u8)mId);
        nn::snd::WaveBuffer* firstBuffer = mFirstBuffer;
        if (firstBuffer && firstBuffer->mStatus == cSndWaveBufferStatus_Cancel) {
            mQueuedNum = 0;
        } else if (mQueuedNum > 0) {
            sDspInterface.updateVoiceBuffer((u8)mId, firstBuffer);
            mQueuedNum = 1;
        }
        mQueueIndex = 0;
        nn::snd::WaveBuffer* firstBuffer2 = mFirstBuffer;
        while (firstBuffer2 && firstBuffer2->mStatus == cSndWaveBufferStatus_Cancel) {
            nn::snd::WaveBuffer* next3 = firstBuffer2->mNext;
            nn::snd::WaveBuffer* waveBuffer = firstBuffer2;
            set_cp15<7, 10, 0, 5>(0);
            firstBuffer2 = next3;
            waveBuffer->mStatus = cSndWaveBufferStatus_Done;
        }
        mFirstBuffer = firstBuffer2;
        while (firstBuffer2) {
            nn::snd::WaveBuffer* next = firstBuffer2->mNext;
            if (!next || next->mStatus != cSndWaveBufferStatus_Cancel) {
                firstBuffer2 = next;
            } else {
                nn::snd::WaveBuffer* next2 = next->mNext;
                set_cp15<7, 10, 0, 5>(0);
                firstBuffer2->mNext = next2;
                next->mStatus = cSndWaveBufferStatus_Done;
            }
        }
        mIsBufferCanceled = false;
    }
    s32 queuedNum = mQueuedNum;
    nn::snd::WaveBuffer* firstBuffer3 = mFirstBuffer;
    s32 bufferNum = queuedNum;
    while (queuedNum != 0 && firstBuffer3) {
        firstBuffer3 = firstBuffer3->mNext;
        queuedNum--;
    }
    while (bufferNum < 5) {
        if (firstBuffer3) {
            if (mQueuedNum != 0) {
                sDspInterface.queueVoiceBuffer((u8)mId, firstBuffer3, mQueueIndex);
                s32 nextIndex = mQueueIndex + 1;
                mQueueIndex = nextIndex;
                if (nextIndex >= 4) mQueueIndex = 0;
            } else {
                mQueueIndex = 0;
                sDspInterface.clearVoiceQueue((u8)mId);
                firstBuffer3->mStatus = cSndWaveBufferStatus_Play;
                u16 format = mFormat;
                if (2 == (s32)((u32)(format << 0x1C) >> 0x1E) && (mUsesAdpcmContext || firstBuffer3->mAdpcmContext)) mUsesAdpcmContext = true;
                sDspInterface.setVoiceBuffer((u8)mId, firstBuffer3, firstBuffer3->mSampleNum, format, firstBuffer3->mId);
            }
            firstBuffer3 = firstBuffer3->mNext;
            mQueuedNum++;
        }
        bufferNum++;
    }
    (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
}

void nn::snd::Voice::setChannelNum(s32 num)
{
    nn::snd::VoiceImpl* impl = mImpl;
    impl->mFormat = num & 3 | impl->mFormat & ~3;
}

void nn::snd::Voice::setSampleFormat(s32 format)
{
    nn::snd::VoiceImpl* impl = mImpl;
    impl->mFormat = 0xC & format << 2 | impl->mFormat & ~0xC;
}

void nn::snd::Voice::appendWaveBuffer(nn::snd::WaveBuffer* buffer, s32 unused1, s32 unused2)
{
    s32 lock[1];
    nn::snd::VoiceImpl* impl = mImpl;
    field<s32>(lock, 0x0) = unused2;
    buffer->mNext = NULL;
    buffer->mStatus = cSndWaveBufferStatus_Wait;
    new (lock) nn::os::BarrierScopedLock(&impl->mLock);
    nn::snd::WaveBuffer* firstBuffer = impl->mFirstBuffer;
    if (!firstBuffer) {
        impl->mFirstBuffer = buffer;
    } else {
        nn::snd::WaveBuffer* next = firstBuffer->mNext;
        while (next) {
            firstBuffer = next;
            next = next->mNext;
        }
        firstBuffer->mNext = buffer;
    }
    if (impl->mNextBufferId == 0) impl->mNextBufferId = 1;
    buffer->mId = impl->mNextBufferId;
    impl->mNextBufferId++;
    (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
}

void nn::snd::VoiceImpl::clearWaveBuffers()
{
    s32 lock[1];
    new (lock) nn::os::BarrierScopedLock(&mLock);
    nn::snd::WaveBuffer* firstBuffer = mFirstBuffer;
    while (firstBuffer) {
        firstBuffer->mStatus = cSndWaveBufferStatus_Done;
        firstBuffer = firstBuffer->mNext;
    }
    mFirstBuffer = NULL;
    mQueuedNum = 0;
    mQueueIndex = 0;
    (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
    mSyncCount = (u16)mSyncCount + 1;
    mDirtyFlags |= 0x8000;
}

void nn::snd::Voice::setFrontBypass(bool isBypassed)
{
    nn::snd::VoiceImpl* impl = mImpl;
    impl->mFormat = impl->mFormat & ~16 | isBypassed << 4;
}

void nn::snd::Voice::setInterpolationType(u8 type)
{
    mInterpolationType = type;
    nn::snd::VoiceImpl* impl = mImpl;
    impl->mInterpolationType = type;
    impl->mDirtyFlags |= 32;
}
