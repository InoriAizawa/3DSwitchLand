#include "Library/Nn/SndDspInterfaceVoice.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/DspConfig.hpp"
#include "Library/Nn/DspVoiceConfig.hpp"
#include "Library/Nn/FndExpHeap.hpp"
#include "Library/Nn/SndWaitForDspSync.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool nn::snd::DspInterface::clearVoiceQueue(s32 voice)
{
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        s32 configIndex = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
        voiceConfigs->mDirtyFlags |= 16;
        isAvailable = true;
    }
    return isAvailable;
}

bool nn::snd::DspInterface::queueVoiceBuffer(s32 voice, nn::snd::WaveBuffer* buffer, s32 slot)
{
    if (nn::dsp::isComponentLoaded()) {
        s32 data = buffer->mData;
        s32 sampleNum = buffer->mSampleNum;
        u16 id = buffer->mId;
        if ((u32)(data + (s32)(s32)0xEC000000) < 0x8000000) {
            s32 configIndex = mFrameId & 1;
            nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
            s32 dataEnd = data;
            s32 format = (u16)field<s32>(voiceConfigs, 0xB4);
            if ((format & 0xC) == 0) {
                if ((format & 3) == 1) dataEnd += sampleNum;
                if ((format & 3) == 2) dataEnd = dataEnd + (sampleNum << 1);
            }
            if (1 == (s32)((u32)(format << 0x1C) >> 0x1E)) {
                if ((format & 3) == 1) dataEnd = dataEnd + (sampleNum << 1);
                if ((format & 3) == 2) dataEnd = dataEnd + (sampleNum << 2);
            }
            if (2 == (s32)((u32)(format << 0x1C) >> 0x1E) && (format & 3) == 1) {
                s32 v4 = (s32)((join(0, sampleNum + 0xD) + (s64)(s32)(s32)0x92492493 * (sampleNum + 0xD)) >> 32);
                dataEnd = dataEnd + ((v4 >> 3) - (v4 >> 0x1F)) * 8;
            }
            if ((u32)dataEnd > 0x14000000 && (u32)dataEnd <= 0x1C000000) {
                f32* p = &voiceConfigs->mMix.mMainBus[slot * 5];
                field<u16>(p, 0x58) = id;
                p[18] = flt(ror(data + 0xC000000, 16));
                p[19] = flt(ror(sampleNum, 16));
                nn::snd::AdpcmContext* adpcmContext = buffer->mAdpcmContext;
                if (!adpcmContext) {
                    field<u16>(p, 0x56) &= ~0xFF;
                } else {
                    ((nn::snd::AdpcmContext*)&p[20])->copy(*adpcmContext);
                    field<u8>(p, 0x56) = 1;
                }
                voiceConfigs->mQueueDirtyFlags |= lsl(1, slot);
                field<u8>(p, 0x57) = buffer->mIsLoop;
                voiceConfigs->mDirtyFlags |= 0x80000;
                return true;
            }
        }
    }
    return false;
}

bool nn::snd::DspInterface::setVoiceFilterFlags(s32 voice, u16 flags)
{
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        s32 configIndex = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
        voiceConfigs->mFilterFlags = flags;
        voiceConfigs->mDirtyFlags |= 0x400000;
        isAvailable = true;
    }
    return isAvailable;
}

bool nn::snd::DspInterface::updateVoiceBuffer(s32 voice, nn::snd::WaveBuffer* buffer)
{
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        u16 id = buffer->mId;
        u16 readSide = mReadSide;
        s32 configIndex = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
        if (mVoiceStatuses[readSide][voice]->mCurrentBufferId == id) {
            voiceConfigs->mBufferId = id;
            voiceConfigs->mBufferFlags = voiceConfigs->mBufferFlags & ~2 | 2 & buffer->mIsLoop << 1;
            voiceConfigs->mSampleNum = ror(buffer->mSampleNum, 16);
            voiceConfigs->mDirtyFlags |= 8;
        }
        isAvailable = true;
    }
    return isAvailable;
}

bool nn::snd::DspInterface::setVoiceLowPass(s32 voice, s16 b0, s16 a1)
{
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        s32 configIndex = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
        voiceConfigs->mLowPassCoefs[0] = b0;
        voiceConfigs->mLowPassCoefs[1] = a1;
        voiceConfigs->mDirtyFlags |= 0x800000;
        isAvailable = true;
    }
    return isAvailable;
}

bool nn::snd::DspInterface::setVoiceBiquad(s32 voice, s16 b0, s16 b1, s16 b2, s16 a1, s16 a2)
{
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        s32 configIndex = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
        voiceConfigs->mBiquadCoefs[0] = a2;
        voiceConfigs->mBiquadCoefs[1] = a1;
        voiceConfigs->mBiquadCoefs[2] = b2;
        voiceConfigs->mBiquadCoefs[3] = b1;
        voiceConfigs->mBiquadCoefs[4] = b0;
        voiceConfigs->mDirtyFlags |= 0x1000000;
        isAvailable = true;
    }
    return isAvailable;
}

bool nn::snd::DspInterface::setSpeakerPosition(u16 position)
{
    if (!nn::dsp::isComponentLoaded() || (position != 0 && position != 1)) return false;
    nn::snd::DspConfig* configs = mConfigs[mWriteSide];
    configs->mSpeakerPosition = position;
    configs->mDirtyFlags |= 0x40000000;
    return true;
}

bool nn::snd::DspInterface::resetVoice(s32 voice)
{
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        s32 configIndex = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
        voiceConfigs->mDirtyFlags |= 0x20000000;
        isAvailable = true;
    }
    return isAvailable;
}

void nn::snd::DspInterface::finalize(bool isSleep)
{
    s32 b28[3];
    s32 v13;
    s32 v17;
    s32 v21;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 v26;
    s32 v = 1;
    if (isSleep) {
        field<u16>(b28, 0x8) = 3;
    } else {
        field<u16>(b28, 0x8) = v;
    }
    nn::dsp::writePipe(2, (s32)b28 + 8, 4);
    for (;;) {
        field<s32>(b28, 0x0) = 0;
        nn::dsp::isRecvDataReady(0, (bool*)((s32)b28 + 4));
        if (field<u8>(b28, 0x4) != 0) nn::dsp::recvData(0, (u16*)b28);
        if (field<u16>(b28, 0x0) == 1) break;
        nn::os::sleep((s32)((s64)((u64)(u32)0x3E8 * (u32)0x1318)), (s16)0x3E8 * (s16)0 + (s32)(((s64)((u64)(u32)0x3E8 * (u32)0x1318)) >> 32));
    }
    if (isSleep) memcpy(&mSavedStatus, mStatuses[0], 0x1080);
    if (tls() != mLock.mOwner) {
        do {
            s32 v12 = ldrex((s32)&mLock);
            if (v12 <= 0) {
                clrex();
                v = 0;
                break;
            }
            v13 = strex(-v12, (s32)&mLock);
        } while (v13 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (v != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImpl();
        }
    }
    mLock.mLockCount++;
    mIsInitialized = false;
    s32 interruptEvent = mInterruptEvent;
    if (interruptEvent != 0) {
        s32 v16 = ::svc<0x23, 0x1>(v17, interruptEvent);
        mInterruptEvent = 0;
    }
    nn::dsp::registerInterruptEvent(mInterruptEvent, 2, 2);
    s32 v20 = ::svc<0x23, 0x1>(v21, mSemaphoreEvent);
    mSemaphoreEvent = 0;
    s32 v22 = mLock.mLockCount - 1;
    mLock.mLockCount = v22;
    if (v22 == 0) {
        mLock.mOwner = 0;
        do {
            v23 = ldrex((s32)&mLock);
            v24 = strex(-v23, (s32)&mLock);
        } while (v24 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (-v23 > 1) v25 = ::svc<0x22, 0x3f>(v26, sAddressArbiter, (s32)&mLock, 0, 1, (s32)&mLock, (s32)this);
    }
    mLock.mLockCount = -1;
}

bool nn::snd::DspInterface::waitForSync(s32 unused, s32 timeoutLow, s32 timeoutHigh)
{
    nn::Handle handle;
    s32 signaledIndex;
    s32 v3;
    s32 v12;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 v2 = ldrex((s32)&mLock);
            if (v2 <= 0) {
                clrex();
                v = 0;
                break;
            }
            v3 = strex(-v2, (s32)&mLock);
        } while (v3 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (v != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImpl();
        }
    }
    mLock.mLockCount++;
    handle.mValue = mInterruptEvent;
    s32 result = nn::svc::WaitSynchronizationN(&signaledIndex, &handle, 1, false, timeoutLow, timeoutHigh);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailedResult(result);
    s32 isSignaled = (s32)(s32)0xFF800000 == result << 0x16 ? 0 : 1;
    if (isSignaled != 0) {
        s32 clearResult = ::svc<0x19, 0x1>(v12, mInterruptEvent);
        if ((s32)((u32)clearResult >> 0x1F) != 0) nn::err::handleFailedResult(clearResult);
    }
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            v16 = ldrex((s32)&mLock);
            v17 = strex(-v16, (s32)&mLock);
        } while (v17 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (-v16 > 1) v18 = ::svc<0x22, 0x3f>(v19, sAddressArbiter, (s32)&mLock, 0, 1, isSignaled, (s32)this);
    }
    return isSignaled;
}

bool nn::snd::DspInterface::setVoiceBuffer(s32 voice, nn::snd::WaveBuffer* buffer, s32 sampleNum, u16 format, u16 bufferId)
{
    s32 bufferFlags;
    nn::snd::WaveBuffer* waveBuffer = buffer;
    s32 v = nn::dsp::isComponentLoaded();
    s32 v2 = 0;
    if (v != v2) {
        buffer = (nn::snd::WaveBuffer*)waveBuffer->mData;
        v = (s32)((u8*)buffer + -0x14000000);
        v2 = 0x8000000;
    }
    if ((u32)v < (u32)v2) {
        nn::snd::WaveBuffer* waveBuffer2 = buffer;
        if (((u16)format & 0xC) == 0) {
            s32 channelNum = (u16)format & 3;
            if (channelNum == 1) waveBuffer2 = (nn::snd::WaveBuffer*)((u8*)waveBuffer2 + sampleNum);
            if (channelNum == 2) waveBuffer2 = (nn::snd::WaveBuffer*)((u8*)waveBuffer2 + sampleNum * 2);
        }
        s32 v4 = (u16)format << 0x1C;
        if (1 == (s32)((u32)v4 >> 0x1E)) {
            s32 pcm16ChannelNum = (u16)format & 3;
            if (pcm16ChannelNum == 1) waveBuffer2 = (nn::snd::WaveBuffer*)((u8*)waveBuffer2 + sampleNum * 2);
            if (pcm16ChannelNum == 2) waveBuffer2 = (nn::snd::WaveBuffer*)((u8*)waveBuffer2 + sampleNum * 4);
        }
        s32 v6 = 2;
        s32 v7 = (u32)v4 >> 0x1E;
        if (v6 == v7) {
            v6 = (u16)format & 3;
            v7 = 1;
        }
        if (v6 == v7) {
            s32 v8 = (s32)((join(0, sampleNum + 0xD) + (s64)(s32)(s32)0x92492493 * (sampleNum + 0xD)) >> 32);
            waveBuffer2 = (nn::snd::WaveBuffer*)((u8*)waveBuffer2 + (v8 >> 3) * 8 - (v8 >> 0x1F) * 8);
        }
        if ((u32)(s32)waveBuffer2 > (u32)0x14000000 && (u32)(s32)waveBuffer2 <= (u32)0x1C000000) {
            s32 configIndex = mFrameId & 1;
            nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
            voiceConfigs->mBufferId = bufferId;
            voiceConfigs->mSampleNum = ror(sampleNum, 16);
            voiceConfigs->mAddress = ror((s32)((u8*)buffer + 0xC000000), 16);
            voiceConfigs->mFormat = format;
            voiceConfigs->mBufferFlags = 2 & waveBuffer->mIsLoop << 1 | voiceConfigs->mBufferFlags & ~2;
            if (2 == (s32)((u32)(format << 0x1C) >> 0x1E)) {
                nn::snd::AdpcmContext* adpcmContext = waveBuffer->mAdpcmContext;
                if (adpcmContext) {
                    voiceConfigs->mAdpcmContext.copy(*adpcmContext);
                    if (waveBuffer->mAdpcmContext) {
                        bufferFlags = voiceConfigs->mBufferFlags | 1;
                        goto L57;
                    }
                }
                bufferFlags = voiceConfigs->mBufferFlags & ~1;
            L57:;
                voiceConfigs->mBufferFlags = bufferFlags;
            }
            voiceConfigs->mPlayPosition = 0;
            voiceConfigs->mDirtyFlags |= 0x40200000;
            return true;
        }
    }
    return false;
}

nn::snd::DspInterface::~DspInterface()
{
    s32 v4;
    s32 v2;
    s32 semaphoreEvent = mSemaphoreEvent;
    if (semaphoreEvent != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, semaphoreEvent);
        mSemaphoreEvent = 0;
    }
    s32 interruptEvent = mInterruptEvent;
    if (interruptEvent != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, interruptEvent);
        mInterruptEvent = 0;
    }
}

void nn::snd::wakeUp()
{
    if ((sIsSndInitialized & sIsSndSleeping) == 0) return;
    sDspInterface.initialize(true);
    if ((nn::dsp::getHeadphoneStatus(&sIsSndHeadphoneConnected) & (s32)0x80000000) < 0) sIsSndHeadphoneConnected = false;
    sMasterSettings.setHeadphoneConnected(sIsSndHeadphoneConnected);
    sIsSndSleeping = false;
    sIsSndSleepRequested = false;
    set_cp15<7, 10, 0, 4>(0);
    sSndWakeUpEvent.signal();
}
